#include "main_window.h"
#include "playlist_handler_window.h"
#include "./ui_main_window.h"
#include "track_editor_window.h"
#include "add_tracks_window.h"
#include "add_playlist_window.h"
#include "preferences_window.h"
#include "playlist_select_window.h"
#include "database_handler.hpp"
#include "statistics_handler.hpp"
#include "statistics_window.h"
#include "playlist.hpp"
#include "track.hpp"
#include "backup_handler.h"
#include <thread>
#include <chrono>
#include <vector>
#include <QDebug>
#include <QFileDialog>
#include <QSortFilterProxyModel>
#include "vlc_handler.hpp"
#include <QMessageBox>
#include <QRandomGenerator>
#include <QSettings>
#include <QStandardPaths>
#include <QCloseEvent>
#include "network_handler.hpp"
#include <QDesktopServices>
#include "help_window.h"
#include "versions.h"
#include "missing_tracks_window.h"
// TODO: add updater and discord rich presence

vlc_player *vlc_p;

constexpr static int MAX_UI_WIDTH = 1150, MAX_UI_HEIGHT = 320, MIN_UI_WIDTH = 770, MIN_UI_HEIGHT = 320;
constexpr static int TITLE_DISPLAY_CHARL = 46;

static bool is_playlist_hidden = false;
static bool is_updating_status_text = false;
static bool editing_playlists = false;
static bool editing_tracks = false;
static bool adding_tracks = false;
static bool creating_playlist = false;
static bool added_play_for_playlist = false;

static int TITLE_UPDATE_SPEED = 250; // in miliseconds

static saved_settings settings;
QStandardItem* active_bold_item = nullptr;

QSortFilterProxyModel *sidebar_proxy;

void MainWindow::start_title_updating()
{
    if (!vlc_p->current_track) return;

    stop_title_updating();

    QString raw_title;
    {
        std::lock_guard<std::mutex> lock(title_mutex);
        raw_title = QString::fromStdString(vlc_p->current_track->get_track_data().title).trimmed();
    }
    if (raw_title.isEmpty()) return;

    const QString spacer = "    ";
    const QString full_text = spacer + raw_title + spacer;
    const int len = static_cast<int>(full_text.length());
    const int visible_len = std::max(1, TITLE_DISPLAY_CHARL);

    is_updating_title.store(true);

    title_thread = std::thread([this, full_text, len, visible_len]() {
        int offset = 0;

        while (is_updating_title.load()) {
            QString window;
            window.reserve(visible_len);
            for (int i = 0; i < visible_len; ++i) {
                window += full_text[(offset + i) % len];
            }
            offset = (offset + 1) % len;

            set_title_text_by_thread.store(true);
            QMetaObject::invokeMethod(
                this,
                [this, window]() {
                    if (!ui || !is_updating_title.load()) return;
                    ui->title_box->setText(window);
                },
                Qt::QueuedConnection
                );
            if (vlc_p) vlc_p->ui_title = window.toStdString();
            std::this_thread::sleep_for(std::chrono::milliseconds(TITLE_UPDATE_SPEED));
        }
    });
}

void MainWindow::stop_title_updating()
{
    is_updating_title.store(false);
    if (title_thread.joinable()) {
        title_thread.join();
    }
}

void MainWindow::increment_play()
{
    if (!vlc_p) return;

    if (vlc_p->opened_outside_playlist) {
        ui->media_plays->setText("- plays");
        return;
    }
    if (vlc_p->incremented_current) return;

    const increment_return found = vlc_p->increment_play();

    if (found.res) {
        ui->media_plays->setText(QString::number(found._track.get_track_data().track_plays) + " plays");
        vlc_p->incremented_current = true;
        if (vlc_p->stat_handler)
            vlc_p->stat_handler->increment_total_listened_tracks();
        return;
    }

    if (!vlc_p->incremented_current && vlc_p->current_track != nullptr) {
        QMessageBox::warning(
            this,
            "Couldn't increment track plays!",
            "Could not increment track plays for: " + QString::fromStdString(found._track.get_track_data().title)
            );
    }
}

void MainWindow::update_selected_sidebar_list_item(int index, bool all_off)
{
    QFont dosFont("Modern DOS 8x16");

    for (int i = 0; i < sidebar_model->rowCount(); i++)
    {
        QStandardItem* item = sidebar_model->item(i, 0);
        if (!item) continue;

        const bool isActive = (!all_off && i == index);
        item->setFont(dosFont);

        if (isActive)
        {
            item->setForeground(QBrush(QColor(255, 255, 255)));
            item->setBackground(QBrush(QColor(42, 75, 124)));
        }
        else
        {
            item->setForeground(QBrush(QColor(192, 192, 192)));
            item->setBackground(QBrush(Qt::transparent));
        }
    }
}

void MainWindow::load_playlist(std::unique_ptr<playlist> playlist_to_load)
{
    bool r = on_clear_opened_mbtn_triggered();
    if (!r) return;
    vlc_p->loaded_playlist = std::move(playlist_to_load);
    if (!vlc_p->loaded_playlist)
        return;

    std::vector<track> playlist_tracks = vlc_p->loaded_playlist->get_tracks();
    vlc_p->loaded_tracks.clear();
    added_play_for_playlist = false;
    vlc_p->opened_outside_playlist = false;

    std::vector<track> tracks = std::move(get_tracks());
    std::unordered_set<std::string> library_paths;
    library_paths.reserve(tracks.size());
    for (const track& main_track : tracks)
        library_paths.insert(main_track.get_track_data().song_path);

    auto track_exists = [&library_paths](const track& _track)
    {
        const track_data& data = _track.get_track_data();
        std::error_code ec;
        const bool on_disk = std::filesystem::is_regular_file(data.song_path, ec);
        const bool in_library = (library_paths.find(data.song_path) != library_paths.end());

        return on_disk && in_library;
    };

    std::vector<std::string> missing_tracks;
    for (const track& _track : playlist_tracks)
    {
        const track_data& data = _track.get_track_data();
        if (!track_exists(_track))
        {
            std::string missing_text = data.title + " - " + data.song_path;
            missing_tracks.emplace_back(missing_text);
            continue;
        }
        vlc_p->loaded_tracks.emplace_back(_track);
        QStandardItem* item = new QStandardItem(QString::fromStdString(data.title));
        item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        sidebar_model->appendRow(item);
    }

    if (!missing_tracks.empty())
    {
        auto *mtw = new missing_tracks_window(nullptr, vlc_p->loaded_playlist->p_name(), std::move(missing_tracks));
        mtw->setAttribute(Qt::WA_DeleteOnClose);
        mtw->setAttribute(Qt::WA_StyledBackground, true);
        mtw->setAutoFillBackground(true);
        mtw->setWindowModality(Qt::ApplicationModal);
        mtw->show();
        mtw->raise();
        mtw->activateWindow();
    }

    if (!vlc_p->loaded_tracks.empty())
        ui->start_compact_mode_mbtn->setEnabled(true);
}

void MainWindow::set_track_info(const track& track)
{
    const track_data& data = track.get_track_data();
    ui->title_box->setText(QString::fromStdString(data.title));
    ui->artist_box->setText(QString::fromStdString(data.artist));
    ui->media_plays->setText(QString::number(data.track_plays) + " plays");
    if (vlc_p)
    {
        vlc_p->ui_title = data.title;
        vlc_p->ui_artist = data.artist;
        vlc_p->ui_album = data.album;
    }
}

void MainWindow::set_status(QString new_status)
{
    ui->player_status_display->setText(new_status);
    this->setWindowTitle("cplayer | " + new_status);
    if (vlc_p)
        vlc_p->current_state = new_status.toStdString();
}

void MainWindow::start_seekbar_updating()
{
    if (is_updating_seekbar) return;
    is_updating_seekbar = true;

    seekbar_thread = std::thread([this]()
    {
        while (is_updating_seekbar)
        {
            double current_time = vlc_p->get_current_positon();
            int64_t total_time = vlc_p->get_music_length();

            if (ui->total_track_length->text() == "99:59" && total_time > 0)
            {
                const int64_t current_sec_total = (current_time > 0) ? (current_time / 1000) : 0;
                const int current_minutes = static_cast<int>(current_sec_total / 60);
                const int current_seconds = static_cast<int>(current_sec_total % 60);

                const int64_t total_sec_total = (total_time > 0) ? (total_time / 1000) : 0;
                const int total_minutes = static_cast<int>(total_sec_total / 60);
                const int total_seconds = static_cast<int>(total_sec_total % 60);

                QMetaObject::invokeMethod(this, [this, total_minutes, total_seconds]()
                {
                    QString text = QString::number(total_minutes);
                    if (total_minutes < 10) text = '0' + text;
                    text += ':';
                    text = text + (total_seconds < 10 ? ('0' + QString::number(total_seconds)) : QString::number(total_seconds));

                    ui->total_track_length->setText(text);
                });
                qDebug() << total_minutes << ':' << total_seconds;
            }

            current_time = vlc_p->get_current_positon();
            QMetaObject::invokeMethod(this, [this, current_time, total_time]()
            {
                if (!ui->seek_slider->isSliderDown() && current_time >= 0.0 && total_time > 0)
                {
                    double ratio = current_time;
                    if (ratio < 0.0) ratio = 0.0;
                    else if (ratio > 1.0) ratio = 1.0;

                    const int min_val = ui->seek_slider->minimum();
                    const int max_val = ui->seek_slider->maximum();
                    int seek_bar_value = min_val + static_cast<int>(ratio * (max_val - min_val));

                    ui->seek_slider->setValue(seek_bar_value);
                }

                double clamped = current_time;
                if (clamped < 0.0) clamped = 0.0;
                else if (clamped > 1.0) clamped = 1.0;

                const int64_t elapsed_ms = static_cast<int64_t>(clamped * static_cast<double>(total_time));
                const int total_seconds = static_cast<int>(elapsed_ms / 1000);
                const int minutes = total_seconds / 60;
                const int seconds = total_seconds % 60;

                QString text = QString::number(minutes) + ':';
                if (minutes < 10) text = '0' + text;
                if (seconds < 10) text += '0' + QString::number(seconds);
                else text += QString::number(seconds);

                ui->current_track_pos->setText(text);
            });

            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    });
}

void MainWindow::stop_seekbar_updating()
{
    if (!is_updating_seekbar || !seekbar_thread.joinable()) return;
    is_updating_seekbar = false;
    seekbar_thread.join();
}

std::string db_get_path(QWidget* mw)
{
    QSettings q_settings;
    const QString key = QStringLiteral("db/path");

    if (q_settings.contains(key))
    {
        const QString saved_path = q_settings.value(key).toString().trimmed();
        if (!saved_path.isEmpty())
        {
            const QFileInfo info(saved_path);
            const QFileInfo parentInfo(info.absolutePath());
            const bool parentOk = parentInfo.exists() && parentInfo.isDir()
                                  && parentInfo.isReadable() && parentInfo.isWritable();
            const bool dbExistsAndWritable = info.exists() && info.isFile() && info.isWritable();

            if (parentOk && dbExistsAndWritable)
                return QDir::cleanPath(saved_path).toStdString();
        }
    }

    const QString defaultDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    const QString defaultFile = QDir(defaultDir).filePath(QStringLiteral("media.db"));

    const QFileInfo defaultInfo(defaultFile);
    if (defaultInfo.exists() && defaultInfo.isFile() && defaultInfo.isWritable()) {
        q_settings.setValue(key, defaultFile);
        q_settings.sync();
        return QDir::cleanPath(defaultFile).toStdString();
    }

    const QString chosenPath = QFileDialog::getSaveFileName(
        mw,
        QObject::tr("Select Database Location"),
        defaultFile,
        QObject::tr("SQLite Database (*.sqlite *.db);;All Files (*)")
        );

    if (chosenPath.isEmpty())
        return {};

    const QFileInfo chosenInfo(chosenPath);
    QDir().mkpath(chosenInfo.absolutePath());
    q_settings.setValue(key, chosenPath);
    q_settings.sync();
    return QDir::cleanPath(chosenPath).toStdString();
}

void MainWindow::refresh_settings()
{
    if (!std::filesystem::exists(settings.backup_dir_path))
    {
        QFileDialog dialog(this, "Select a valid directory to save your backups to...");
        dialog.setFileMode(QFileDialog::Directory);
        dialog.setOption(QFileDialog::ShowDirsOnly, true);
        dialog.setAcceptMode(QFileDialog::AcceptOpen);

        if (dialog.exec() != QDialog::Accepted || dialog.selectedFiles().isEmpty())
        {
            QMessageBox ebox(this);
            ebox.setText("No backup folder selected!");
            ebox.setInformativeText("Without a backup folder selected, no backups can be made! The backup folder path can be changed in preferences");
            ebox.setIcon(QMessageBox::Warning);
            ebox.setStandardButtons(QMessageBox::Ok);
            ebox.setDefaultButton(QMessageBox::Ok);
            ebox.exec();
        }
        else
        {
            settings.backup_dir_path = dialog.selectedFiles().at(0).toStdString();
            bool success = save_settings(settings);
            if (!success)
                QMessageBox::warning(this, "Failed to set backup folder path!", "Could not save the selected backup folder path because of a database error!");
        }
    }

    if (settings.sidebar_minimized) on_playlist_display_btn_clicked(true);
    vlc_p = new vlc_player(this);
    connect(vlc_p, &vlc_player::track_ended, this, &MainWindow::on_track_ended);
    update_selected_sidebar_list_item(-1, true);
    vlc_p->set_volume(vlc_p->selected_volume);
    ui->view_statistics->setEnabled(settings.track_statistics);
    if (settings.track_statistics)
    {
        vlc_p->stat_handler = new statistics_handler(get_statistics());
        if (vlc_p->stat_handler) vlc_p->stat_handler->begin_tracking();
    }

    if (settings.check_for_updates_on_startup)
    {
        get_latest_version_nr(this, [this](std::string new_ver) {
            if (new_ver == CPLAYER_VERSION || new_ver == "?.?.?") return;
            QMessageBox box(this);
            box.setText("Version " + QString::fromStdString(new_ver));
            box.setInformativeText("Found a new cplayer version: " + QString::fromStdString(new_ver) + "\n(you can disable this notification from settings)");
            NEWEST_CPLAYER_VERSION = std::move(new_ver);
            box.setIcon(QMessageBox::Information);
            box.exec();
        });
    }

    if (settings.auto_remove_old_backups)
    {
        bool success = clean_old_backups(settings.backup_dir_path, settings.backup_remove_time);
        if (!success)
            QMessageBox::warning(this, "Failed to auto delete backups!", "Atleast 1 backup deletion has failed!");
    }
}

bool MainWindow::isDarkThemeActive() const
{
    return palette().color(QPalette::Window).lightness() < 128;
}

void MainWindow::updateMuteIcon()
{
    if (!ui || !ui->mute_unmute_btn) {
        return;
    }

    const bool muted = vlc_p ? vlc_p->is_muted() : false;
    const bool dark = isDarkThemeActive();

    QString path;
    path = muted ? QStringLiteral(":/icons/Icons/speaker.png")
                 : QStringLiteral(":/icons/Icons/speaker_crossed.png");

    ui->mute_unmute_btn->setIcon(QIcon(path));
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowFlag(Qt::CustomizeWindowHint, true);
    setWindowFlag(Qt::WindowMaximizeButtonHint, false);


    /*QSettings q_settings;
    q_settings.remove(QStringLiteral("db/path"));
    q_settings.sync();*/


    std::string db_path = db_get_path(this);
    if (db_path.empty()) {
        const QString fallback = QDir(
                                     QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                                     ).filePath(QStringLiteral("media.db"));
        QDir().mkpath(QFileInfo(fallback).absolutePath());
        db_path = QDir::cleanPath(fallback).toStdString();
    }

    set_db_name(db_path);
    initialise();

    sidebar_proxy = new QSortFilterProxyModel(this);
    sidebar_proxy->setSourceModel(sidebar_model);
    sidebar_proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    ui->sidebar_list->setModel(sidebar_proxy);
    settings = get_settings();
    refresh_settings();

    ui->loop_status_display->setVisible(true);
    ui->loop_status_display2->setVisible(true);
    ui->shuffle_status_display->setVisible(false);
    ui->open_bkp_folder_mbtn->setEnabled((std::filesystem::exists(settings.backup_dir_path) && std::filesystem::is_directory(settings.backup_dir_path)));
}

bool MainWindow::save_all()
{
    bool failed = false;
    if (vlc_p->stat_handler)
    {
        vlc_p->stat_handler->stop_tracking_listening_time();
        vlc_p->stat_handler->stop_tracking();
    }

    if (!save_settings(settings))
    {
        QMessageBox box(this);
        box.setInformativeText("Couldn't save settings, backup may contain outdated information!");
        box.setText("Failed to save settings!");
        failed = true;
    }

    if (!vlc_p->loaded_tracks.empty()) failed = !update_tracks(vlc_p->loaded_tracks);
    if (vlc_p->loaded_playlist) failed = !update_playlist(vlc_p->loaded_playlist->p_name(), *vlc_p->loaded_playlist);

    return !failed;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (vlc_p->stat_handler) vlc_p->stat_handler->stop_tracking_listening_time();

    stop_seekbar_updating();
    stop_title_updating();

    if (!save_settings(settings))
    {
        QMessageBox box(this);
        box.setInformativeText("Couldn't save settings, are you sure you want to quit?");
        box.setText("Failed to save settings!");
        box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        box.setDefaultButton(QMessageBox::Cancel);
        if (box.exec() != QMessageBox::Ok) {
            event->ignore();
            return;
        }
    }

    if (vlc_p->stat_handler) {
        vlc_p->stat_handler->stop_tracking();
    }

    if (!vlc_p->opened_outside_playlist && !vlc_p->loaded_tracks.empty()) update_tracks(vlc_p->loaded_tracks);
    if (!vlc_p->opened_outside_playlist && vlc_p->loaded_playlist) update_playlist(vlc_p->loaded_playlist->p_name(), *vlc_p->loaded_playlist);
    if (vlc_p) vlc_p->stop();

    event->accept();
}

MainWindow::~MainWindow()
{
    delete vlc_p;
    delete ui;
}

void MainWindow::on_playlist_display_btn_clicked(bool checked)
{
    if (!is_playlist_hidden)
    {
        this->resize(MIN_UI_WIDTH, MAX_UI_HEIGHT);
        ui->playlist_display_btn->move(750, 200);
        ui->playlist_display_btn->setText("▶");
    }
    else
    {
        this->resize(MAX_UI_WIDTH, MAX_UI_HEIGHT);
        ui->playlist_display_btn->move(776, 200);
        ui->playlist_display_btn->setText("◀");
    }

    is_playlist_hidden = !is_playlist_hidden;
}

void MainWindow::on_import_backup_mbtn_triggered()
{
    QString open_p = (std::filesystem::is_directory(settings.backup_dir_path) ? QString::fromStdString(settings.backup_dir_path) : QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));

    std::string path = QFileDialog::getOpenFileName(this,
                                                "Choose a valid backup file...",
                                                open_p,
                                                    tr("COMPLETE BACKUP FILE (*.cpb);;PLAYLIST BACKUP FILE (*.cpbp);;STATISTICS BACKUP FILE (*.cpbs);;SETTINGS BACKUP FILE (*.cpbss);;TRACKS BACKUP FILE (*.cpbt);;AUTOMATIC BACKUP FILE (*.acpb);;All files (*.*)")).toStdString();
    if (path.empty()) return;
    if (!std::filesystem::exists(path))
    {
        QMessageBox::warning(this, "Backup file not found!", "Path: " + QString::fromStdString(path) + " does not exist!");
        return;
    }
    auto is_valid_extension = [](const std::string& extension)
    {
        return (
            extension == FULL_BACKUP_FILE_EXTENSION || extension == PLAYLIST_BACKUP_FILE_EXTENSION ||
            extension == SETTINGS_BACKUP_FILE_EXTENSION || extension == STATISTICS_BACKUP_FILE_EXTENSION ||
            extension == TRACKS_BACKUP_FILE_EXTENSION || extension == AUTOMATIC_BACKUP_FILE_EXTENSION);
    };

    std::filesystem::path p(path);
    if (!is_valid_extension(p.extension().generic_string()))
    {
        QMessageBox::warning(this, "Not a backup file", "Path: " + QString::fromStdString(path) + " is not a valid backup file!");
        return;
    }


    QMessageBox box(this);
    box.setInformativeText("IF you continue, data will be set to the equivalent data that is contained in the backup");
    box.setText("Importing backup...");
    box.setIcon(QMessageBox::Warning);
    box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    if (box.exec() != QMessageBox::Ok) return;

    bool made_b = create_full_backup(settings.backup_dir_path);
    if (!made_b)
    {
        QMessageBox box(this);
        box.setInformativeText("!!! Failed to create a backup of the current state, if you continue and the backup is corrupt or something goes wrong, data loss may occur! Continue?");
        box.setText("Failed to create backup");
        box.setIcon(QMessageBox::Warning);
        box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        if (box.exec() != QMessageBox::Ok) return;
    }

    backup gotten = get_backup(path);
    if (gotten.empty)
    {
        QMessageBox::warning(this, "Empty backup", "Backup was empty! Aborted!");
        return;
    }

    if (gotten.type == SETTINGS || gotten.type == FULL)
    {
        if (!gotten.has_settings)
        {
            qDebug() << "failed to save imported settings!";
        }

        if (!gotten.settings.backup_dir_path.empty() && gotten.has_settings)
        {
            if (save_settings(gotten.settings))
                settings = gotten.settings;
            else
                qDebug() << "failed to save imported settings!";
        }
    }
    if (gotten.type == STATISTICS || gotten.type == FULL)
    {
        if (!save_statistics(gotten.stats) || !gotten.has_statistics)
            qDebug() << "failed to save imported statistics!";
    }
    if (gotten.type == TRACKS || gotten.type == FULL)
    {
        if (!gotten.tracks.empty())
        {
            if (!save_tracks(gotten.tracks, true))
                qDebug() << "Failed to save imported tracks!";
        }
    }
    if (gotten.type == PLAYLISTS || gotten.type == FULL)
    {
        if (gotten.playlists.empty())
        {
            qDebug() << "Empty playlists, skipping.";
        }
        else
        {
            delete_playlists();
            bool saved = true;
            for (const playlist& p : gotten.playlists)
                saved = save_playlist(p) && saved;
            if (!saved)
                qDebug() << "Failed to save atleast 1 imported playlist!";
        }
    }
    refresh_settings();
    QMessageBox b(this);
    b.setInformativeText("Backup applied. App restart recommended!");
    b.setText("Succssfully applied backup!");
    b.setIcon(QMessageBox::Information);
    b.exec();
}

void MainWindow::on_create_backup_mbtn_triggered()
{
    QMessageBox box(this);
    box.setInformativeText("Are you sure you want to create a FULL backup in: " + QString::fromStdString(settings.backup_dir_path) + "?");
    box.setText("Creating FULL backup...");
    box.setIcon(QMessageBox::Question);
    box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    if (box.exec() != QMessageBox::Ok) return;

    bool saved = save_all();
    if (!saved)
    {
        QMessageBox box(this);
        box.setInformativeText("Failed to save current states! Continuing can cause outdated data to be saved into the backup file! Continue?");
        box.setText("Failed to save current data!");
        box.setIcon(QMessageBox::Critical);
        box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        if (box.exec() != QMessageBox::Ok) return;
    }

    bool success = create_full_backup(settings.backup_dir_path);
    if (!success)
        QMessageBox::warning(this, "Failed to create FULL backup!", "Could not make FULL backup due to backup handler error!");
    else
    {
        QMessageBox b(this);
        b.setInformativeText("Successfully created a FULL backup of the current database in: " + QString::fromStdString(settings.backup_dir_path) + "!");
        b.setText("Successfully created FULL backup!");
        b.setIcon(QMessageBox::Information);
        b.setStandardButtons(QMessageBox::Ok);
        b.setDefaultButton(QMessageBox::Ok);
        b.exec();
    }
}

void MainWindow::on_create_track_backup_mbtn_triggered()
{
    QMessageBox box(this);
    box.setInformativeText("Are you sure you want to create a TRACKS backup in: " + QString::fromStdString(settings.backup_dir_path) + "?");
    box.setText("Creating TRACKS backup...");
    box.setIcon(QMessageBox::Question);
    box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    if (box.exec() != QMessageBox::Ok) return;

    bool saved = save_all();
    if (!saved)
    {
        QMessageBox box(this);
        box.setInformativeText("Failed to save current states! Continuing can cause outdated data to be saved into the backup file! Continue?");
        box.setText("Failed to save current data!");
        box.setIcon(QMessageBox::Critical);
        box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        if (box.exec() != QMessageBox::Ok) return;
    }

    bool success = create_tracks_backup(settings.backup_dir_path);
    if (!success)
        QMessageBox::warning(this, "Failed to create TRACKS backup!", "Could not make TRACKS backup due to backup handler error!");
    else
    {
        QMessageBox b(this);
        b.setInformativeText("Successfully created a TRACKS backup of the current database in: " + QString::fromStdString(settings.backup_dir_path) + "!");
        b.setText("Successfully created TRACKS backup!");
        b.setIcon(QMessageBox::Information);
        b.setStandardButtons(QMessageBox::Ok);
        b.setDefaultButton(QMessageBox::Ok);
        b.exec();
    }
}

void MainWindow::on_create_playlist_backup_mbtn_triggered()
{
    QMessageBox box(this);
    box.setInformativeText("Are you sure you want to create a PLAYLISTS backup in: " + QString::fromStdString(settings.backup_dir_path) + "?");
    box.setText("Creating TRACKS backup...");
    box.setIcon(QMessageBox::Question);
    box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    if (box.exec() != QMessageBox::Ok) return;

    bool saved = save_all();
    if (!saved)
    {
        QMessageBox box(this);
        box.setInformativeText("Failed to save current states! Continuing can cause outdated data to be saved into the backup file! Continue?");
        box.setText("Failed to save current data!");
        box.setIcon(QMessageBox::Critical);
        box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        if (box.exec() != QMessageBox::Ok) return;
    }

    bool success = create_playlists_backup(settings.backup_dir_path);
    if (!success)
        QMessageBox::warning(this, "Failed to create PLAYLISTS backup!", "Could not make PLAYLISTS backup due to backup handler error!");
    else
    {
        QMessageBox b(this);
        b.setInformativeText("Successfully created a PLAYLISTS backup of the current database in: " + QString::fromStdString(settings.backup_dir_path) + "!");
        b.setText("Successfully created PLAYLISTS backup!");
        b.setIcon(QMessageBox::Information);
        b.setStandardButtons(QMessageBox::Ok);
        b.setDefaultButton(QMessageBox::Ok);
        b.exec();
    }
}

void MainWindow::on_create_statistics_backup_mbtn_triggered()
{
    QMessageBox box(this);
    box.setInformativeText("Are you sure you want to create a STATISTICS backup in: " + QString::fromStdString(settings.backup_dir_path) + "?");
    box.setText("Creating STATISTICS backup...");
    box.setIcon(QMessageBox::Question);
    box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    if (box.exec() != QMessageBox::Ok) return;

    bool saved = save_all();
    if (!saved)
    {
        QMessageBox box(this);
        box.setInformativeText("Failed to save current states! Continuing can cause outdated data to be saved into the backup file! Continue?");
        box.setText("Failed to save current data!");
        box.setIcon(QMessageBox::Critical);
        box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        if (box.exec() != QMessageBox::Ok) return;
    }

    bool success = create_statistics_backup(settings.backup_dir_path);
    if (!success)
        QMessageBox::warning(this, "Failed to create STATISTICS backup!", "Could not make STATISTICS backup due to backup handler error!");
    else
    {
        QMessageBox b(this);
        b.setInformativeText("Successfully created a STATISTICS backup of the current database in: " + QString::fromStdString(settings.backup_dir_path) + "!");
        b.setText("Successfully created STATISTICS backup!");
        b.setIcon(QMessageBox::Information);
        b.setStandardButtons(QMessageBox::Ok);
        b.setDefaultButton(QMessageBox::Ok);
        b.exec();
    }
}

void MainWindow::on_create_settings_backup_mbtn_triggered()
{
    QMessageBox box(this);
    box.setInformativeText("Are you sure you want to create a SETTINGS backup in: " + QString::fromStdString(settings.backup_dir_path) + "?");
    box.setText("Creating SETTINGS backup...");
    box.setIcon(QMessageBox::Question);
    box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    if (box.exec() != QMessageBox::Ok) return;

    bool saved = save_all();
    if (!saved)
    {
        QMessageBox box(this);
        box.setInformativeText("Failed to save current states! Continuing can cause outdated data to be saved into the backup file! Continue?");
        box.setText("Failed to save current data!");
        box.setIcon(QMessageBox::Critical);
        box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        if (box.exec() != QMessageBox::Ok) return;
    }

    bool success = create_settings_backup(settings.backup_dir_path);
    if (!success)
        QMessageBox::warning(this, "Failed to create SETTINGS backup!", "Could not make SETTINGS backup due to backup handler error!");
    else
    {
        QMessageBox b(this);
        b.setInformativeText("Successfully created a SETTINGS backup of the current database in: " + QString::fromStdString(settings.backup_dir_path) + "!");
        b.setText("Successfully created SETTINGS backup!");
        b.setIcon(QMessageBox::Information);
        b.setStandardButtons(QMessageBox::Ok);
        b.setDefaultButton(QMessageBox::Ok);
        b.exec();
    }
}

void MainWindow::on_new_playlist_triggered()
{
    if (!creating_playlist)
    {
        add_playlist_window *plw = new add_playlist_window();
        plw->setAttribute(Qt::WA_DeleteOnClose);
        plw->setWindowModality(Qt::ApplicationModal);
        creating_playlist = true;
        connect(plw, &QObject::destroyed, this, [this]()
        {
            creating_playlist = false;
        });
        plw->show();
    }
}

void MainWindow::on_view_statistics_triggered()
{
    statistics_window *plw = new statistics_window(this, vlc_p->stat_handler);
    plw->setAttribute(Qt::WA_DeleteOnClose);
    plw->setWindowModality(Qt::ApplicationModal);
    plw->setAttribute(Qt::WA_StyledBackground, true);
    plw->setStyleSheet("background-color: #18181b;");
    plw->show();
}

void MainWindow::on_edit_preferences_triggered()
{
    preferences_window *phw = new preferences_window(this);
    phw->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
    phw->setAttribute(Qt::WA_DeleteOnClose);
    phw->setAttribute(Qt::WA_StyledBackground, true);
    phw->setAutoFillBackground(true);
    phw->setWindowModality(Qt::ApplicationModal);
    save_settings(settings);
    std::string current_db_path = get_db_path();
    connect(phw, &QObject::destroyed, this, [this, current_db_path]()
    {
        bool old_s_setting = settings.sidebar_minimized;
        settings = get_settings();
        if (settings.sidebar_minimized != old_s_setting) on_playlist_display_btn_clicked(true);
        ui->view_statistics->setEnabled(settings.track_statistics);

        if (settings.track_statistics)
        {
            if (vlc_p->stat_handler == nullptr) vlc_p->stat_handler = new statistics_handler(get_statistics());
            vlc_p->stat_handler->begin_tracking();
            if (vlc_p && !vlc_p->is_paused()) vlc_p->stat_handler->begin_tracking_listening_time();
        }
        else
        {
            if (vlc_p->stat_handler)
            {
                vlc_p->stat_handler->stop_tracking_listening_time();
                vlc_p->stat_handler->stop_tracking();
            }
            delete vlc_p->stat_handler;
            vlc_p->stat_handler = nullptr;
        }
        std::string new_db_path = get_db_path();
        if (current_db_path != new_db_path) reset_for_db_change();
    });
    phw->show();
}

void MainWindow::on_view_playlists_mbtn_triggered()
{
    playlist_select_window dialog(this);
    if (!dialog.playlist_exists())
    {
        QMessageBox::warning(
            this,
            "No playlists!",
            "No playlists found! Please create a playlist first before attempting to view them!"
            );
        return;
    }

    if (dialog.exec() == QDialog::Accepted)
    {
        load_playlist(std::make_unique<playlist>(std::move(dialog.selected_playlist)));
    }
}

void MainWindow::on_volume_dial_valueChanged(int value)
{
    ui->volume_bar->setValue(value);
    vlc_p->selected_volume = value;
    if (vlc_p && !vlc_p->is_muted()) {
        vlc_p->set_volume(value);
        set_status("[ PLAYING AT: " + QString::number(value) + "% ]");
    }
}

void MainWindow::on_edit_playlists_triggered()
{
    if (!editing_playlists)
    {
        PlaylistHandlerWindow *phw = new PlaylistHandlerWindow();
        phw->setAttribute(Qt::WA_DeleteOnClose);
        phw->setWindowModality(Qt::ApplicationModal);
        editing_playlists = true;

        connect(phw, &QObject::destroyed, this, [this]()
        {
            editing_playlists = false;
        });
        phw->show();
    }
}

void MainWindow::on_add_tracks_triggered()
{
    if (!adding_tracks)
    {
        add_tracks_window *phw = new add_tracks_window();
        phw->setAttribute(Qt::WA_DeleteOnClose);
        phw->setWindowModality(Qt::ApplicationModal);
        adding_tracks = true;

        connect(phw, &QObject::destroyed, this, [this]()
                {
                    adding_tracks = false;
                });
        phw->show();
    }
}

void MainWindow::on_edit_tracks_triggered()
{
    if (!editing_tracks)
    {
        TrackEditor *phw = new TrackEditor();
        phw->setAttribute(Qt::WA_DeleteOnClose);
        phw->setWindowModality(Qt::ApplicationModal);
        editing_tracks = true;

        connect(phw, &QObject::destroyed, this, [this]()
                {
                    editing_tracks = false;
                });
        phw->show();
    }
}

void MainWindow::on_open_folder_triggered()
{
    QFileDialog dialog(this);
    dialog.setFileMode(QFileDialog::Directory);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setOption(QFileDialog::ShowDirsOnly, true);

    if (!dialog.exec()) return;
    if (!on_clear_opened_mbtn_triggered())
        return;

    QStringList selectedDirs = dialog.selectedFiles();

    if (selectedDirs.isEmpty()) return;
    sidebar_model->clear();

    QString dirPath = selectedDirs.first();
    QDir dir(dirPath);

    QFileInfoList fileList = dir.entryInfoList(QDir::Files | QDir::NoDotAndDotDot);
    int index = 0;
    vlc_p->loaded_tracks.clear();
    vlc_p->incremented_current = false;
    vlc_p->opened_outside_playlist = true;
    vlc_p->current_track = nullptr;
    ui->media_plays->setText("0 plays");
    for (const QFileInfo &fileInfo : fileList) {
        QString filePath = fileInfo.absoluteFilePath();
        QString fileName = fileInfo.fileName();

        QStandardItem* item = new QStandardItem(fileName);
        item->setData(filePath, Qt::UserRole);

        sidebar_model->appendRow(item);
        track_data new_data;
        new_data.id = index;
        new_data.album = "unknown";
        new_data.artist = "unknown";
        new_data.song_path = filePath.toStdString();
        new_data.title = fileName.toStdString();
        track file_track(new_data);
        vlc_p->loaded_tracks.push_back(file_track);

        index++;
    }
    if (!vlc_p->loaded_tracks.empty())
        ui->start_compact_mode_mbtn->setEnabled(true);
    update_selected_sidebar_list_item(-1, true);
}

void MainWindow::on_open_files_triggered()
{
    QFileDialog dialog(this);
    dialog.setFileMode(QFileDialog::ExistingFiles);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    if (!dialog.exec()) return;
    if (!on_clear_opened_mbtn_triggered())
        return;

    QStringList selected_files = dialog.selectedFiles();
    if (selected_files.empty()) return;
    sidebar_model->clear();
    vlc_p->loaded_tracks.clear();
    vlc_p->current_track = nullptr;
    vlc_p->opened_outside_playlist = true;
    ui->media_plays->setText("0 plays");
    vlc_p->incremented_current = false;
    int index = 0;
    for (const QString &filePath : selected_files) {
        QFileInfo fileInfo(filePath);
        QString fileName = fileInfo.fileName();

        QStandardItem *item = new QStandardItem(fileName);
        item->setData(fileInfo.absoluteFilePath(), Qt::UserRole);

        sidebar_model->appendRow(item);

        track_data new_data;
        new_data.id = index;
        new_data.album = "unknown";
        new_data.artist = "unknown";
        new_data.song_path = filePath.toStdString();
        new_data.title = fileName.toStdString();
        track file_track(new_data);
        vlc_p->loaded_tracks.push_back(file_track);

        index++;
    }
    update_selected_sidebar_list_item(-1, true);
    if (!vlc_p->loaded_tracks.empty())
        ui->start_compact_mode_mbtn->setEnabled(true);
}

void MainWindow::on_quit_mbtn_triggered()
{
    QMessageBox box(this);
    box.setInformativeText("Are you sure you wish to quit cplayer?");
    box.setText("Quitting cplayer...");
    box.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    if (box.exec() != QMessageBox::Yes) return;
    vlc_p->current_track = nullptr;
    if (vlc_p->stat_handler)
    {
        vlc_p->stat_handler->stop_tracking_listening_time();
        vlc_p->stat_handler->stop_tracking();
    }
    this->close();
}

bool MainWindow::on_clear_opened_mbtn_triggered()
{
    if (vlc_p->loaded_playlist)
    {
        const bool suc = update_playlist(vlc_p->loaded_playlist->p_name(), *vlc_p->loaded_playlist);
        if (!suc)
        {
            QMessageBox box(this);
            box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
            box.setInformativeText("Could not save the current playlist! If you continue, playlist play count will not be saved! Continue?");
            box.setText("Failed to save playlist!");
            box.setIcon(QMessageBox::Critical);
            if (box.exec() != QMessageBox::Ok) return false;
        }
        if (!vlc_p->loaded_tracks.empty())
        {
            const bool suc2 = update_tracks(vlc_p->loaded_tracks);
            if (!suc2)
            {
                QMessageBox box(this);
                box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
                box.setIcon(QMessageBox::Critical);
                box.setInformativeText("Could not save tracks! If you continue, tracks play count will not be saved! Continue?");
                box.setText("Could not save tracks!");
                if (box.exec() != QMessageBox::Ok) return false;
            }
        }

        vlc_p->loaded_playlist.reset();
    }

    stop_seekbar_updating();
    stop_title_updating();
    if (vlc_p)
    {
        vlc_p->stop();
        vlc_p->ui_title.clear();
        vlc_p->ui_artist.clear();
        vlc_p->ui_album.clear();
        vlc_p->current_state.clear();
        vlc_p->current_track_plays = 0;
    }

    sidebar_model->clear();
    vlc_p->loaded_tracks.clear();
    vlc_p->original_loaded_tracks.clear();
    active_bold_item = nullptr;
    vlc_p->current_track = nullptr;
    vlc_p->incremented_current = false;

    ui->sidebar_list->clearSelection();
    ui->title_box->clear();
    ui->artist_box->clear();
    ui->media_plays->setText("0 plays");
    ui->current_track_pos->setText("00:00");
    ui->total_track_length->setText("99:59");
    ui->start_compact_mode_mbtn->setEnabled(false);
    return true;
}

void MainWindow::reset_for_db_change()
{
    vlc_p->loaded_playlist.reset();

    on_clear_opened_mbtn_triggered();
    stop_seekbar_updating();
    stop_title_updating();
    if (vlc_p)
    {
        vlc_p->stop();
        vlc_p->ui_title.clear();
        vlc_p->ui_artist.clear();
        vlc_p->ui_album.clear();
        vlc_p->current_state.clear();
        vlc_p->current_track_plays = 0;
    }

    sidebar_model->clear();
    vlc_p->loaded_tracks.clear();
    vlc_p->original_loaded_tracks.clear();
    active_bold_item = nullptr;
    vlc_p->current_track = nullptr;
    added_play_for_playlist = false;
    vlc_p->incremented_current = false;
    vlc_p->opened_outside_playlist = false;

    ui->sidebar_list->clearSelection();
    ui->title_box->clear();
    ui->artist_box->clear();
    ui->media_plays->setText("0 plays");
    ui->current_track_pos->setText("00:00");
    ui->total_track_length->setText("99:59");
}

void MainWindow::on_playback_speed_combo_currentIndexChanged(int index)
{
    vlc_p->selected_playback_speed = std::stof(ui->playback_speed_combo->currentText().mid(0, 4).toStdString());
    vlc_p->set_playback_speed(vlc_p->selected_playback_speed);
}


void MainWindow::on_pause_play_btn_clicked()
{
    if (vlc_p->current_track == nullptr)
    {
        if (vlc_p->loaded_tracks.empty() || !sidebar_proxy || sidebar_proxy->rowCount() == 0)
            return;

        vlc_p->user_wants_paused = false;
        on_sidebar_list_clicked(sidebar_proxy->index(0, 0));
        if (!is_compact_mode) start_seekbar_updating();
        set_status("[ PLAYING AT : " + QString::number(vlc_p->selected_volume) + " % ]");
        return;
    }

    vlc_p->user_wants_paused = !vlc_p->user_wants_paused;
    vlc_p->toggle_pause();

    if (!vlc_p->user_wants_paused)
    {
        if (!vlc_p->incremented_current) increment_play();
        if (!is_compact_mode) start_seekbar_updating();
        set_status("[ PLAYING AT : " + QString::number(vlc_p->selected_volume) + " % ]");
        if (vlc_p->stat_handler)
            vlc_p->stat_handler->begin_tracking_listening_time();
    }
    else
    {
        stop_seekbar_updating();
        set_status("[ P A U S E D ]");
        if (vlc_p->stat_handler)
            vlc_p->stat_handler->stop_tracking_listening_time();
    }
}


void MainWindow::on_stop_btn_clicked()
{
    vlc_p->user_wants_paused = true;
    vlc_p->stop();
    if (vlc_p->stat_handler)
        vlc_p->stat_handler->stop_tracking_listening_time();
    stop_seekbar_updating();
            set_status("[ S T O P P E D ]");
    ui->total_track_length->setText("99:59");
}


void MainWindow::on_prev_btn_clicked()
{
    if (!vlc_p) return;

    skip_prev_item it = vlc_p->prev();
    if (it.id == -1) return;

    ui->total_track_length->setText("99:59");
    if (vlc_p->stat_handler) vlc_p->stat_handler->stop_tracking_listening_time();
    set_track_info(it._track);
    update_selected_sidebar_list_item(it.id);
    if (!vlc_p->user_wants_paused) {
        if (vlc_p->stat_handler) vlc_p->stat_handler->begin_tracking_listening_time();
    }
}

void MainWindow::on_shuffle_btn_clicked()
{
    vlc_p->is_shuffled = !vlc_p->is_shuffled;
    ui->shuffle_status_display->setVisible(vlc_p->is_shuffled);

    std::string active_path;
    std::string active_title;

    if (vlc_p->current_track != nullptr)
    {
        const track_data& active_data = vlc_p->current_track->get_track_data();
        active_path = active_data.song_path;
        active_title = active_data.title;
    }

    if (vlc_p->is_shuffled)
    {
        if (vlc_p->loaded_tracks.size() <= 1) return;

        vlc_p->original_loaded_tracks = vlc_p->loaded_tracks;
        for (qsizetype i = vlc_p->loaded_tracks.size() - 1; i > 0; --i)
        {
            const qsizetype j = QRandomGenerator::global()->bounded(static_cast<int>(i + 1));
            std::swap(vlc_p->loaded_tracks[i], vlc_p->loaded_tracks[j]);
        }
    }
    else
    {
        if (!vlc_p->original_loaded_tracks.empty())
        {
            vlc_p->loaded_tracks = vlc_p->original_loaded_tracks;
            vlc_p->original_loaded_tracks.clear();
        }
    }

    sidebar_model->clear();
    active_bold_item = nullptr;
    vlc_p->current_track = nullptr;

    int active_row = -1;
    for (int row = 0; row < static_cast<int>(vlc_p->loaded_tracks.size()); ++row)
    {
        track& _track = vlc_p->loaded_tracks[row];
        const track_data& data = _track.get_track_data();
        QStandardItem* item = new QStandardItem(QString::fromStdString(data.title));
        item->setData(QString::fromStdString(data.song_path), Qt::UserRole);

        if (!active_path.empty() && data.song_path == active_path && data.title == active_title)
        {
            active_bold_item = item;
            vlc_p->current_track = &_track;
            active_row = row;
        }

        sidebar_model->appendRow(item);
    }

    update_selected_sidebar_list_item(active_row, false);
}


void MainWindow::on_repeat_btn_clicked()
{
    if (!vlc_p) return;
    if (!vlc_p->is_repeating_all && vlc_p->is_repeating_1)
    {
        vlc_p->is_repeating_1 = false;
        vlc_p->is_repeating_all = true;

        ui->loop_status_display->setVisible(true);
        ui->loop_status_display2->setVisible(true);
    }
    else if (vlc_p->is_repeating_all)
    {
        vlc_p->is_repeating_1 = false;
        vlc_p->is_repeating_all = false;

        ui->loop_status_display->setVisible(false);
        ui->loop_status_display2->setVisible(false);
    }
    else if (!vlc_p->is_repeating_1)
    {
        vlc_p->is_repeating_1 = true;
        vlc_p->is_repeating_all = false;

        ui->loop_status_display->setVisible(true);
        ui->loop_status_display2->setVisible(false);
    }
}

void MainWindow::on_skip_btn_clicked()
{
    if (!vlc_p || vlc_p->loaded_tracks.empty()) return;

    skip_prev_item it = vlc_p->skip();
    if (it.id == -1) return;

    const track& next_track = it._track;
    ui->total_track_length->setText("99:59");
    set_track_info(next_track);
    update_selected_sidebar_list_item(it.id);

    if (vlc_p->stat_handler) vlc_p->stat_handler->stop_tracking_listening_time();
    if (!vlc_p->user_wants_paused) {
        if (vlc_p->stat_handler) vlc_p->stat_handler->begin_tracking_listening_time();
    }
}


void MainWindow::on_track_ended()
{
    if (!vlc_p->is_repeating_1) on_skip_btn_clicked();
    else
    {
        vlc_p->stop();
        if (vlc_p->stat_handler)
        {
            vlc_p->stat_handler->stop_tracking_listening_time();
            vlc_p->stat_handler->begin_tracking_listening_time();
        }
        vlc_p->load(vlc_p->current_track->get_track_data().song_path);
        vlc_p->incremented_current = false;
        vlc_p->play();
        increment_play();
    }
}

void MainWindow::on_search_btn_clicked()
{
    sidebar_proxy->setFilterFixedString(ui->search_line_edit->text());
    ui->search_result_status->setVisible(true);
    int found_count = sidebar_proxy->rowCount();
    if (!ui->search_line_edit->text().isEmpty())
    {
        if (!vlc_p->is_paused())
            ui->search_result_status->setText("Found " + QString::fromStdString(std::to_string(found_count)) + (found_count == 0 ? " results!" : (found_count > 1 ? " results!" : " result!")));
    }
    else if (ui->search_line_edit->text().isEmpty())
        ui->search_result_status->setText("");
}

void MainWindow::on_search_line_edit_returnPressed()
{
    on_search_btn_clicked();
}

void MainWindow::on_search_line_edit_textChanged(const QString &arg1)
{
    if (ui->search_line_edit->text().isEmpty())
    {
        sidebar_proxy->setFilterFixedString("");
        ui->search_result_status->setText("");
    }
}

void MainWindow::on_sidebar_list_clicked(const QModelIndex &index)
{
    if (!index.isValid() || index.model() != sidebar_proxy) {
        return;
    }

    const QModelIndex sourceIndex = sidebar_proxy->mapToSource(index);
    if (!sourceIndex.isValid()) {
        return;
    }

    const int sourceRow = sourceIndex.row();
    QStandardItem* item = sidebar_model->item(sourceRow);

    if (!item) return;

    std::string track_title = item->text().toStdString();
    std::string track_path = item->data(Qt::UserRole).toString().toStdString();
    ui->seek_slider->setValue(0);
    ui->current_track_pos->setText("00:00");
    ui->total_track_length->setText("99:59");
    int _index = 0;
    for (track& _track : vlc_p->loaded_tracks)
    {
        const track_data& data = _track.get_track_data();

        if (data.title == track_title && data.song_path == track_path)
        {
            if (active_bold_item != nullptr && active_bold_item != item)
            {
                active_bold_item->setForeground(QBrush(QColor(192, 192, 192)));
                active_bold_item->setBackground(QBrush(Qt::transparent));
            }

            item->setForeground(QBrush(QColor(255, 255, 255)));
            item->setBackground(QBrush(QColor(42, 75, 124)));
            active_bold_item = item;

            vlc_p->current_track = &_track;
            vlc_p->incremented_current = false;
            set_track_info(_track);
            vlc_p->load(data.song_path);
            if (!vlc_p->user_wants_paused)
            {
                vlc_p->play();
                increment_play();
                if (!is_compact_mode) start_seekbar_updating();
                set_status("[   PLAYING AT : " + QString::number(vlc_p->selected_volume) + " %");
                if (vlc_p->stat_handler)
                    vlc_p->stat_handler->begin_tracking_listening_time();
            }
            else
            {
                if (vlc_p->stat_handler)
                    vlc_p->stat_handler->stop_tracking_listening_time();
            }
            ui->sidebar_list->clearSelection();
            update_selected_sidebar_list_item(_index);
            return;
        }
        _index++;
    }

}

void MainWindow::on_title_box_textChanged(const QString &arg1)
{
    if (set_title_text_by_thread.exchange(false)) {
        return;
    }

    if (arg1.length() >= TITLE_DISPLAY_CHARL) {
        {
            ui->title_box->setAlignment(Qt::AlignLeft);
            start_title_updating();
        }
    } else {
        ui->title_box->setAlignment(Qt::AlignCenter);
        stop_title_updating();
    }
}

void MainWindow::on_actionPlay_Pause_triggered()
{
    on_pause_play_btn_clicked();
}

void MainWindow::on_actionStop_triggered()
{
    on_stop_btn_clicked();
}

void MainWindow::on_actionNext_track_triggered()
{
    on_skip_btn_clicked();
}

void MainWindow::on_actionPrevious_Track_triggered()
{
    on_prev_btn_clicked();
}

void MainWindow::on_actionShuffle_triggered()
{
    on_shuffle_btn_clicked();
}

void MainWindow::on_actionall_triggerd()
{
    qDebug() << "actioned all";
    vlc_p->is_repeating_1 = false;
    vlc_p->is_repeating_all = true;
    ui->loop_status_display->setVisible(true);
    ui->loop_status_display2->setVisible(true);
}

void MainWindow::on_actioncurrent_triggered()
{
    vlc_p->is_repeating_1 = true;
    vlc_p->is_repeating_all = false;
    ui->loop_status_display->setVisible(true);
    ui->loop_status_display2->setVisible(false);
}

void MainWindow::on_actionNone_triggered()
{
    vlc_p->is_repeating_1 = false;
    vlc_p->is_repeating_all = false;
    ui->loop_status_display->setVisible(false);
    ui->loop_status_display2->setVisible(false);
}

void MainWindow::on_seek_slider_sliderPressed()
{
    stop_seekbar_updating();
}


void MainWindow::on_seek_slider_sliderReleased()
{
    double value_scaled = (static_cast<double>(ui->seek_slider->value()) / ui ->seek_slider->maximum());
    value_scaled = std::clamp(value_scaled, 0.0, 1.0);
    vlc_p->set_new_position(value_scaled);
    if (!vlc_p->user_wants_paused)
    {
        vlc_p->play();
        if (!is_compact_mode) start_seekbar_updating();
    }
}


void MainWindow::on_mute_unmute_btn_clicked()
{
    if (!vlc_p) return;

    const bool nextMuted = !vlc_p->is_muted();
    vlc_p->set_mute(nextMuted);

    updateMuteIcon();
    ui->volume_bar->setEnabled(!nextMuted);

    if (nextMuted) {
        set_status("[ MUTED ]");
    } else {
        set_status("[ PLAYING AT " + QString::number(ui->volume_bar->value()) + "% ]");
        vlc_p->set_volume(ui->volume_bar->value());
    }
}

void MainWindow::on_help_mbtn_triggered()
{
    help_window *hwd = new help_window();
    hwd->setAttribute(Qt::WA_DeleteOnClose);
    hwd->setWindowModality(Qt::ApplicationModal);
    hwd->show();
    hwd->raise();
    hwd->activateWindow();
}

void MainWindow::on_open_bkp_folder_mbtn_triggered()
{
    if (!std::filesystem::exists(settings.backup_dir_path) || !std::filesystem::is_directory(settings.backup_dir_path))
    {
        ui->open_bkp_folder_mbtn->setEnabled(false);
        return;
    }

    QDesktopServices::openUrl(QUrl::fromLocalFile(QString::fromStdString(settings.backup_dir_path)));
}

void MainWindow::sync_ui_from_player()
{
    if (!vlc_p) return;
    qDebug() << "MAIN: " << vlc_p->selected_volume;
    if (vlc_p->current_track != nullptr) {
        const track_data& data = vlc_p->current_track->get_track_data();
        set_track_info(*vlc_p->current_track);
        ui->media_plays->setText(QString::number(data.track_plays) + " plays");
    } else {
        ui->title_box->setText(QString::fromStdString(vlc_p->ui_title));
        ui->artist_box->setText(QString::fromStdString(vlc_p->ui_artist));
        ui->media_plays->setText(QString::number(vlc_p->current_track_plays) + " plays");
    }

    int active_row = -1;
    active_bold_item = nullptr;
    if (vlc_p->current_track != nullptr) {
        const track_data& cur = vlc_p->current_track->get_track_data();
        for (int row = 0; row < sidebar_model->rowCount(); ++row) {
            QStandardItem* item = sidebar_model->item(row, 0);
            if (!item) continue;
            const bool match =
                item->text().toStdString() == cur.title &&
                item->data(Qt::UserRole).toString().toStdString() == cur.song_path;
            if (match && active_row == -1) {
                active_row = row;
                active_bold_item = item;
            }
        }
    }
    update_selected_sidebar_list_item(active_row, active_row < 0);

    ui->shuffle_status_display->setVisible(vlc_p->is_shuffled);
    if (!vlc_p->is_repeating_all && vlc_p->is_repeating_1) {
        ui->loop_status_display->setVisible(true);
        ui->loop_status_display2->setVisible(false);
    } else if (vlc_p->is_repeating_all) {
        ui->loop_status_display->setVisible(true);
        ui->loop_status_display2->setVisible(true);
    } else {
        ui->loop_status_display->setVisible(false);
        ui->loop_status_display2->setVisible(false);
    }

    ui->volume_dial->setValue(vlc_p->selected_volume);
    updateMuteIcon();

    ui->total_track_length->setText("99:59");
    if (vlc_p->current_state.empty())
    {
        if (!vlc_p->is_paused()) set_status("[ PLAYING AT: " + QString::number(vlc_p->selected_volume) + '%');
        else if (vlc_p->is_paused()) set_status("[ PAUSED ]");
        else if (vlc_p->is_muted()) set_status("[ MUTED ]");
        else set_status("[ NO STATUS ]");
    }
    else set_status(QString::fromStdString(vlc_p->current_state));
    start_title_updating();

    {
        QSignalBlocker speedBlocker(ui->playback_speed_combo);
        const double targetSpeed = static_cast<double>(vlc_p->selected_playback_speed);
        int bestIndex = -1;
        double bestDiff = 1e9;

        for (int i = 0; i < ui->playback_speed_combo->count(); ++i) {
            QString itemText = ui->playback_speed_combo->itemText(i);
            itemText.remove(QLatin1Char('x'), Qt::CaseInsensitive);
            itemText = itemText.trimmed();

            bool ok = false;
            double itemSpeed = itemText.toDouble(&ok);
            if (!ok) {
                QString normalized = itemText;
                normalized.replace(',', '.');
                itemSpeed = normalized.toDouble(&ok);
            }
            if (!ok) continue;

            const double diff = std::abs(itemSpeed - targetSpeed);
            if (diff < bestDiff) {
                bestDiff = diff;
                bestIndex = i;
            }
        }

        if (bestIndex >= 0 && bestDiff < 0.05) {
            ui->playback_speed_combo->setCurrentIndex(bestIndex);
        } else {
            const QString fallback = QString::number(targetSpeed, 'f', 2) + QLatin1Char('x');
            const int exact = ui->playback_speed_combo->findText(fallback, Qt::MatchFixedString);
            if (exact >= 0) ui->playback_speed_combo->setCurrentIndex(exact);
            else ui->playback_speed_combo->setCurrentText(fallback);
        }
    }
}

void MainWindow::set_compact_mode(bool enable)
{
    const bool has_media = vlc_p && (vlc_p->loaded_playlist || !vlc_p->loaded_tracks.empty());
    if (ui && ui->start_compact_mode_mbtn) {
        ui->start_compact_mode_mbtn->setEnabled(has_media || is_compact_mode);
    }

    if (enable && !has_media)
    {
        QMessageBox box(this);
        box.setText("No playlist/files loaded!");
        box.setInformativeText("To use compact mode, please load a playlist or open files first!");
        box.setIcon(QMessageBox::Warning);
        box.setStandardButtons(QMessageBox::Ok);
        box.exec();
        return;
    }

    if (enable == is_compact_mode) {
        if (enable && compact_win) {
            compact_win->setWindowFlag(Qt::WindowStaysOnTopHint, compact_always_on_top);
            compact_win->show();
            compact_win->raise();
            compact_win->activateWindow();
        }
        return;
    }

    if (!enable) {
        is_compact_mode = false;
        compact_window *win = compact_win;
        compact_win = nullptr;
        if (win) {
            disconnect(win, nullptr, this, nullptr);
            win->close();
        }
        sync_ui_from_player();
        if (isHidden()) show();
        if (vlc_p && !vlc_p->is_paused()) start_seekbar_updating();
        return;
    }

    is_compact_mode = true;
    stop_seekbar_updating();
    stop_title_updating();

    compact_win = new compact_window(nullptr, vlc_p, compact_always_on_top);
    compact_win->setAttribute(Qt::WA_DeleteOnClose);
    compact_win->show();

    connect(compact_win, &QObject::destroyed, this, [this]() {
        compact_win = nullptr;
        if (is_compact_mode) {
            is_compact_mode = false;
            sync_ui_from_player();
            if (isHidden()) show();
            if (vlc_p && !vlc_p->is_paused()) start_seekbar_updating();
        }
    });
    this->hide();
}

void MainWindow::on_start_compact_mode_mbtn_triggered()
{
    set_compact_mode(true);
}