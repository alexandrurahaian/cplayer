#include "playlist_handler_window.h"
#include "ui_playlist_handler_window.h"
#include <vector>
#include "track.hpp"
#include "playlist.hpp"
#include "database_handler.hpp"
#include <QStandardItem>
#include <QSortFilterProxyModel>
#include <QMessageBox>
#include <QDir>
#include <QFileInfo>
#include <QFileDialog>
#include <QDebug>
#include "backup_handler.h"

namespace {

struct index_track
{
    track _track;
    int original_index;
};

std::string normalize_path(const std::string& raw_path)
{
    const QString qpath = QString::fromStdString(raw_path);
    const QString canonical = QFileInfo(qpath).canonicalFilePath();
    if (!canonical.isEmpty())
        return QDir::fromNativeSeparators(canonical).toStdString();
    return QDir::fromNativeSeparators(qpath).toStdString();
}

}

std::vector<playlist> playlists;
std::vector<track> all_tracks, new_playlist_tracks, playlist_tracks;
QSortFilterProxyModel *playlist_proxy_model, *all_tracks_proxy_model, *playlist_tracks_proxy;

std::vector<index_track> avail_tracks, already_selected_tracks;

playlist loaded_playlist;
bool is_playlist_loaded = false;

PlaylistHandlerWindow::PlaylistHandlerWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::PlaylistHandlerWindow)
{
    ui->setupUi(this);

    if (!playlists_model)
        playlists_model = new QStandardItemModel(this);
    if (!tracks_model)
        tracks_model = new QStandardItemModel(this);
    if (!playlist_tracks_model)
        playlist_tracks_model = new QStandardItemModel(this);

    playlist_proxy_model = new QSortFilterProxyModel(this);
    playlist_proxy_model->setFilterCaseSensitivity(Qt::CaseInsensitive);
    playlist_proxy_model->setSourceModel(playlists_model);

    all_tracks_proxy_model = new QSortFilterProxyModel(this);
    all_tracks_proxy_model->setFilterCaseSensitivity(Qt::CaseInsensitive);
    all_tracks_proxy_model->setSourceModel(tracks_model);

    playlist_tracks_proxy = new QSortFilterProxyModel(this);
    playlist_tracks_proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    playlist_tracks_proxy->setSourceModel(playlist_tracks_model);

    ui->playlist_image_cover_widget->setVisible(false);
    ui->playlist_list->setModel(playlist_proxy_model);
    ui->tracks_list->setModel(all_tracks_proxy_model);
    ui->playlist_tracks_list->setModel(playlist_tracks_proxy);

    playlists = std::move(get_playlists());
    all_tracks = std::move(get_tracks());

    const int _psize = static_cast<int>(playlists.size());
    const QString am = QString::number(_psize);
    ui->playlists_count_display->setText(
        _psize == 0 ? "no playlists!" : (_psize == 1 ? "1 playlist" : am + " playlists"));

    for (const playlist& p : playlists)
    {
        QStandardItem* item = new QStandardItem(QString::fromStdString(p.p_name()));
        playlists_model->appendRow(item);
    }

    for (int i = 0; i < static_cast<int>(all_tracks.size()); i++)
    {
        const track_data& data = all_tracks[i].get_track_data();
        avail_tracks.push_back({all_tracks[i], i});

        QStandardItem* item = new QStandardItem(QString::fromStdString(data.title));
        item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        tracks_model->appendRow(item);
    }
}

PlaylistHandlerWindow::~PlaylistHandlerWindow()
{
    delete ui;
}

void PlaylistHandlerWindow::on_load_playlist_btn_clicked()
{
    if (!playlists_model || !tracks_model || !playlist_tracks_model)
        return;
    if (!ui->playlist_list->selectionModel())
        return;

    const auto *proxy_model = qobject_cast<const QAbstractProxyModel*>(ui->playlist_list->model());
    if (!proxy_model)
        return;

    const QModelIndexList selected = ui->playlist_list->selectionModel()->selectedIndexes();
    if (proxy_model->rowCount() == 0 || selected.empty())
        return;

    const QModelIndex source_index = proxy_model->mapToSource(selected.first());
    if (!source_index.isValid())
        return;

    const QStandardItem *selected_playlist_item = playlists_model->itemFromIndex(source_index);
    if (!selected_playlist_item)
    {
        qDebug() << "selected_playlist_item is null";
        return;
    }

    const std::string playlist_name = selected_playlist_item->text().toStdString();
    bool found_playlist = false;

    for (const auto& p : playlists)
    {
        if (p.p_name() == playlist_name)
        {
            loaded_playlist = p;
            found_playlist = true;
            break;
        }
    }

    if (!found_playlist)
    {
        QMessageBox ebox(this);
        ebox.setInformativeText("Failed to load data for playlist with name: " + selected_playlist_item->text());
        ebox.setText("Failed to fetch playlist data.");
        ebox.setStandardButtons(QMessageBox::Ok);
        ebox.setDefaultButton(QMessageBox::Ok);
        ebox.setIcon(QMessageBox::Critical);
        ebox.exec();
        return;
    }

    is_playlist_loaded = true;
    avail_tracks.clear();
    tracks_model->clear();
    ui->playlist_name_box->setText(QString::fromStdString(loaded_playlist.p_name()));

    const std::string& cover_art = loaded_playlist.cover_art();
    if (!cover_art.empty())
    {
        ui->add_playlist_cover_check->setCheckState(Qt::Checked);
        ui->cover_image_path->setText(QString::fromStdString(cover_art));
    } else
    {
        ui->add_playlist_cover_check->setCheckState(Qt::Unchecked);
        ui->cover_image_path->setText("");
    }

    for (int i = 0; i < static_cast<int>(all_tracks.size()); i++)
    {
        const track_data& td = all_tracks[i].get_track_data();
        avail_tracks.push_back({all_tracks[i], i});

        QStandardItem* src_item = new QStandardItem(QString::fromStdString(td.title));
        src_item->setData(QString::fromStdString(td.song_path), Qt::UserRole);
        tracks_model->appendRow(src_item);
    }

    playlist_tracks_model->clear();
    playlist_tracks.clear();

    for (const auto& t : loaded_playlist.get_tracks())
    {
        playlist_tracks.push_back(t);
        const track_data& data = t.get_track_data();
        const std::string target_path = normalize_path(data.song_path);

        QStandardItem *item = new QStandardItem(QString::fromStdString(data.title));
        item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        playlist_tracks_model->appendRow(item);

        for (int i = static_cast<int>(avail_tracks.size()) - 1; i >= 0; i--)
        {
            const track_data& og_data = avail_tracks[i]._track.get_track_data();
            if (normalize_path(og_data.song_path) == target_path)
            {
                avail_tracks.erase(avail_tracks.begin() + i);
            }
        }

        for (int row = tracks_model->rowCount() - 1; row >= 0; row--)
        {
            QStandardItem *src_item = tracks_model->item(row, 0);
            if (!src_item)
                continue;

            const std::string item_path = normalize_path(src_item->data(Qt::UserRole).toString().toStdString());
            if (item_path == target_path)
            {
                tracks_model->removeRow(row);
            }
        }
    }

    ui->load_playlist_btn->setEnabled(false);
    ui->delete_playlist_btn->setEnabled(true);
    ui->pushButton_2->setEnabled(true);
    ui->unload_playlist_btn->setEnabled(true);
}

void PlaylistHandlerWindow::on_add_selected_btn_clicked()
{
    const auto* proxy_model = qobject_cast<const QAbstractProxyModel*>(ui->tracks_list->model());
    if (!proxy_model || !ui->tracks_list->selectionModel())
        return;

    const QModelIndexList selected = ui->tracks_list->selectionModel()->selectedRows(0);
    if (selected.isEmpty())
        return;

    std::vector<QModelIndex> source_indices;
    source_indices.reserve(selected.size());
    for (const QModelIndex& proxy_idx : selected)
    {
        const QModelIndex src_idx = proxy_model->mapToSource(proxy_idx);
        if (src_idx.isValid())
            source_indices.push_back(src_idx);
    }

    std::sort(source_indices.begin(), source_indices.end(),
              [](const QModelIndex& a, const QModelIndex& b) {
                  return a.row() > b.row();
              });

    QStringList missing_tracks;

    for (const QModelIndex& src_idx : source_indices)
    {
        QStandardItem* item = tracks_model->itemFromIndex(src_idx);
        if (!item)
            continue;

        const std::string target_path = item->data(Qt::UserRole).toString().toStdString();
        auto it = std::find_if(all_tracks.begin(), all_tracks.end(),
                               [&target_path](const track& t) {
                                   return t.get_track_data().song_path == target_path;
                               });

        if (it == all_tracks.end())
        {
            missing_tracks.append(item->text());
            continue;
        }

        const track_data& data = it->get_track_data();
        new_playlist_tracks.push_back(*it);

        auto* new_item = new QStandardItem(QString::fromStdString(data.title));
        new_item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        playlist_tracks_model->appendRow(new_item);

        tracks_model->removeRow(src_idx.row(), src_idx.parent());
    }

    if (!missing_tracks.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Failed to get track!",
            QString("Failed to fetch track equivalent for:\n%1").arg(missing_tracks.join("\n"))
            );
    }
}

void PlaylistHandlerWindow::on_delete_selected_btn_clicked()
{
    const auto* proxy_model = qobject_cast<const QAbstractProxyModel*>(ui->playlist_tracks_list->model());
    if (!proxy_model || !ui->playlist_tracks_list->selectionModel())
        return;

    const QModelIndexList selected = ui->playlist_tracks_list->selectionModel()->selectedRows(0);
    if (selected.isEmpty())
        return;

    std::vector<QModelIndex> source_indices;
    source_indices.reserve(selected.size());
    for (const QModelIndex& proxy_idx : selected)
    {
        const QModelIndex src_idx = proxy_model->mapToSource(proxy_idx);
        if (src_idx.isValid())
            source_indices.push_back(src_idx);
    }

    std::sort(source_indices.begin(), source_indices.end(),
              [](const QModelIndex& a, const QModelIndex& b) {
                  return a.row() > b.row();
              });

    QStringList missing_tracks;

    for (const QModelIndex& src_idx : source_indices)
    {
        QStandardItem* item = playlist_tracks_model->itemFromIndex(src_idx);
        if (!item)
            continue;

        const std::string target_path = item->data(Qt::UserRole).toString().toStdString();

        auto it_existing = std::find_if(playlist_tracks.begin(), playlist_tracks.end(),
                                        [&target_path](const track& t) {
                                            return t.get_track_data().song_path == target_path;
                                        });

        auto it_new = std::find_if(new_playlist_tracks.begin(), new_playlist_tracks.end(),
                                   [&target_path](const track& t) {
                                       return t.get_track_data().song_path == target_path;
                                   });

        if (it_existing == playlist_tracks.end() && it_new == new_playlist_tracks.end())
        {
            missing_tracks.append(item->text());
            continue;
        }

        track removed_track = (it_existing != playlist_tracks.end()) ? *it_existing : *it_new;

        if (it_existing != playlist_tracks.end())
            playlist_tracks.erase(it_existing);
        if (it_new != new_playlist_tracks.end())
            new_playlist_tracks.erase(it_new);

        const track_data& data = removed_track.get_track_data();

        auto* new_item = new QStandardItem(QString::fromStdString(data.title));
        new_item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        tracks_model->appendRow(new_item);

        playlist_tracks_model->removeRow(src_idx.row(), src_idx.parent());
    }

    if (!missing_tracks.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Failed to get track!",
            QString("Failed to fetch track equivalent for:\n%1").arg(missing_tracks.join("\n"))
            );
    }
}

void PlaylistHandlerWindow::on_pushButton_2_clicked()
{
    std::vector<track> tracks;
    int plays = loaded_playlist.get_plays();
    std::string name = (loaded_playlist.p_name() == ui->playlist_name_box->text().toStdString() ? loaded_playlist.p_name() : ui->playlist_name_box->text().toStdString());

    for (const playlist& _playlist : playlists)
    {
        if (_playlist.p_name() == name && name != loaded_playlist.p_name())
        {
            QMessageBox box(this);
            box.setInformativeText("Failed to update playlist!\nA playlist already has the name" + QString::fromStdString(name));
            box.setText("Name already exists!");
            box.setStandardButtons(QMessageBox::Ok);
            box.setDefaultButton(QMessageBox::Ok);
            box.setIcon(QMessageBox::Warning);
            box.exec();
            return;
        }
    }


    std::string cover_art_path = (loaded_playlist.cover_art() == ui->cover_image_path->text().toStdString() ? loaded_playlist.cover_art() : ui->cover_image_path->text().toStdString());

    for (const track& og_track : playlist_tracks)
        tracks.push_back(og_track);

    for (const track& new_track : new_playlist_tracks)
        tracks.push_back(new_track);

    const auto& settings = get_settings();
    if (settings.auto_create_backup)
        create_automatic_backup(settings.backup_dir_path);

    bool success = update_playlist(loaded_playlist.p_name(), {name, plays, tracks, cover_art_path});
    if (!success)
    {
        QMessageBox box(this);
        box.setInformativeText("Failed to update playlist with original name of: " + QString::fromStdString(loaded_playlist.p_name()));
        box.setText("Failed to update playlist!");
        box.setStandardButtons(QMessageBox::Ok);
        box.setDefaultButton(QMessageBox::Ok);
        box.setIcon(QMessageBox::Critical);
        box.exec();
    }
    else
    {
        playlist_tracks_model->clear();
        playlists_model->clear();

        playlist_tracks.clear();
        new_playlist_tracks.clear();

        is_playlist_loaded = false;
        loaded_playlist = {};

        ui->add_playlist_cover_check->setCheckState(Qt::Unchecked);
        ui->cover_image_path->setText("");
        ui->playlist_name_box->setText("");

        playlists = std::move(get_playlists());
        const int _psize = static_cast<int>(playlists.size());
        const QString am = QString::number(_psize);
        ui->playlists_count_display->setText(
            _psize == 0 ? "no playlists!" : (_psize == 1 ? "1 playlist" : am + " playlists"));

        for (const playlist& p : playlists)
        {
            QStandardItem* item = new QStandardItem(QString::fromStdString(p.p_name()));
            playlists_model->appendRow(item);
        }

        ui->pushButton_2->setEnabled(false);
        ui->unload_playlist_btn->setEnabled(false);
        ui->delete_playlist_btn->setEnabled(false);
        ui->load_playlist_btn->setEnabled(true);

        QMessageBox box(this);
        box.setInformativeText("Successfully updated playlist with original name: " + QString::fromStdString(loaded_playlist.p_name()));
        box.setText("Updated playlist!");
        box.setStandardButtons(QMessageBox::Ok);
        box.setDefaultButton(QMessageBox::Ok);
        box.setIcon(QMessageBox::Information);
        box.exec();
    }
}

void PlaylistHandlerWindow::on_add_playlist_cover_check_checkStateChanged(const Qt::CheckState &arg1)
{
    ui->playlist_image_cover_widget->setVisible((arg1 == Qt::Checked));
}


void PlaylistHandlerWindow::on_unload_playlist_btn_clicked()
{
    if (!is_playlist_loaded)
    {
        QMessageBox ebox(this);
        ebox.setInformativeText("Please load a playlist first!");
        ebox.setText("No playlist to unload!");
        ebox.setStandardButtons(QMessageBox::Ok);
        ebox.setDefaultButton(QMessageBox::Ok);
        ebox.exec();
        return;
    }

    QMessageBox box(this);
    box.setInformativeText("Are you sure you wish to unload " + QString::fromStdString(loaded_playlist.p_name()) + "?\nAll changes will be lost!");
    box.setText("Unloading playlist...");
    box.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    box.setDefaultButton(QMessageBox::Cancel);
    if (box.exec() != QMessageBox::Yes) return;

    is_playlist_loaded = false;
    playlist_tracks_model->clear();
    tracks_model->clear();

    for (const track& t : all_tracks)
    {
        const track_data& data = t.get_track_data();
        QStandardItem *item = new QStandardItem(QString::fromStdString(data.title));
        item->setData(QString::fromStdString(data.song_path));
        tracks_model->appendRow(item);
    }
    ui->load_playlist_btn->setEnabled(true);
    ui->unload_playlist_btn->setEnabled(false);
    ui->pushButton_2->setEnabled(false);
    ui->delete_playlist_btn->setEnabled(false);
    ui->playlist_name_box->setText("");
    ui->add_playlist_cover_check->setCheckState(Qt::Unchecked);
    ui->cover_image_path->setText("");
}


void PlaylistHandlerWindow::on_playlist_items_search_box_returnPressed()
{
    playlist_tracks_proxy->setFilterFixedString(ui->playlist_search_box->text());
}


void PlaylistHandlerWindow::on_tracks_search_box_returnPressed()
{
    all_tracks_proxy_model->setFilterFixedString(ui->tracks_search_box->text());
}


void PlaylistHandlerWindow::on_tracks_search_box_textChanged(const QString &arg1)
{
    if (ui->tracks_search_box->text().isEmpty()) all_tracks_proxy_model->setFilterFixedString("");
}


void PlaylistHandlerWindow::on_playlist_items_search_box_textChanged(const QString &arg1)
{
     if (ui->playlist_items_search_box->text().isEmpty()) playlist_tracks_proxy->setFilterFixedString("");
}


void PlaylistHandlerWindow::on_playlist_search_box_returnPressed()
{
    playlist_proxy_model->setFilterFixedString(ui->playlist_search_box->text());
}


void PlaylistHandlerWindow::on_search_btn_clicked()
{
    playlist_proxy_model->setFilterFixedString(ui->playlist_search_box->text());
}


void PlaylistHandlerWindow::on_playlist_search_box_textChanged(const QString &arg1)
{
    if (ui->playlist_search_box->text().isEmpty()) playlist_proxy_model->setFilterFixedString("");
}

void PlaylistHandlerWindow::on_cover_image_file_btn_clicked()
{
    QFileDialog dialog(this);
    dialog.setFileMode(QFileDialog::ExistingFile);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setNameFilter("Images (*.png *.jpg *.jpeg *.PNG *.JPG *.JPEG");
    if (dialog.exec())
        ui->cover_image_path->setText(dialog.selectedFiles().at(0));
}

void PlaylistHandlerWindow::on_delete_playlist_btn_clicked()
{
    if (!is_playlist_loaded)
    {
        QMessageBox::warning(
            this,
            "No playlist loaded!",
            "Please load a playlist first before attempting to delete!",
            QMessageBox::Ok,
            QMessageBox::Ok);
        return;
    }

    QMessageBox box(this);
    box.setInformativeText("Are you sure you wish to delete the following playlist: " + QString::fromStdString(loaded_playlist.p_name()));
    box.setText("Deleting playlist...");
    box.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    box.setDefaultButton(QMessageBox::Cancel);
    box.setIcon(QMessageBox::Information);

    if (box.exec() != QMessageBox::Yes) return;

    bool success = delete_playlist(loaded_playlist.p_name());
    if (!success)
    {
        QMessageBox ebox(this);
        ebox.setInformativeText("Failed to delete playlist (internal error)!");
        ebox.setText("Failed to delete playlist!");
        ebox.setStandardButtons(QMessageBox::Ok);
        ebox.setDefaultButton(QMessageBox::Ok);
        ebox.setIcon(QMessageBox::Critical);
        ebox.exec();
    }
    else
    {
        playlist_tracks_model->clear();
        playlists_model->clear();

        playlist_tracks.clear();
        new_playlist_tracks.clear();

        is_playlist_loaded = false;
        loaded_playlist = {};

        ui->add_playlist_cover_check->setCheckState(Qt::Unchecked);
        ui->cover_image_path->setText("");
        ui->playlist_name_box->setText("");

        playlists = std::move(get_playlists());
        const int _psize = static_cast<int>(playlists.size());
        const QString am = QString::number(_psize);
        ui->playlists_count_display->setText(
            _psize == 0 ? "no playlists!" : (_psize == 1 ? "1 playlist" : am + " playlists"));

        for (const playlist& p : playlists)
        {
            QStandardItem* item = new QStandardItem(QString::fromStdString(p.p_name()));
            playlists_model->appendRow(item);
        }

        ui->pushButton_2->setEnabled(false);
        ui->unload_playlist_btn->setEnabled(false);
        ui->delete_playlist_btn->setEnabled(false);
        ui->load_playlist_btn->setEnabled(true);

        QMessageBox ebox(this);
        ebox.setInformativeText("Successfully deleted playlist: " + QString::fromStdString(loaded_playlist.p_name()));
        ebox.setText("Successfully deleted playlist");
        ebox.setStandardButtons(QMessageBox::Ok);
        ebox.setDefaultButton(QMessageBox::Ok);
        ebox.setIcon(QMessageBox::Information);
        ebox.exec();
    }
}