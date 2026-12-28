#include "add_tracks_window.h"
#include "database_handler.hpp"
#include "ui_add_tracks_window.h"
#include <string>
#include <QFileDialog>
#include "main_window.h"
#include <QStandardItemModel>
#include <QMessageBox>
#include <QFileInfo>
#include <QDir>
#include <QDebug>
#include <vlc/vlc.h>
#include "track.hpp"
#include <vector>
#include <QTimer>
#include <QPointer>
#include <atomic>
#include "backup_handler.h"

add_tracks_window::add_tracks_window(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::add_tracks_window)
{
    ui->setupUi(this);
    setWindowFlag(Qt::CustomizeWindowHint, true);
    setWindowFlag(Qt::WindowMaximizeButtonHint, false);
    opened_files_model = new QStandardItemModel(this);
    added_tracks_model = new QStandardItemModel(this);
    ui->files_display->setModel(opened_files_model);
    ui->tracks_display->setModel(added_tracks_model);
    current_tracks = std::move(get_tracks());
    for (const track& t : current_tracks)
    {
        const track_data& data = t.get_track_data();
        QStandardItem* item = new QStandardItem(QString::fromStdString(data.title));
        item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        added_tracks_model->appendRow(item);
    }
    ui->added_tracks_display->setText("Added tracks (" + QString::fromStdString(std::to_string(current_tracks.size())) + "): ");
}

add_tracks_window::~add_tracks_window()
{
    delete ui;
}

void add_tracks_window::display_message(const QString& warn_text)
{
    if (displaying_message.exchange(true))
        return;

    ui->error_display->setText(warn_text);

    QPointer<add_tracks_window> self(this);
    QTimer::singleShot(3000, this, [self]() {
        if (!self || !self->ui)
            return;
        self->ui->error_display->clear();
        self->displaying_message.store(false);
    });
}

void add_tracks_window::on_open_file_clicked()
{
    QFileDialog dialog(this, "Choose file(s)...");
    dialog.setFileMode(QFileDialog::ExistingFiles);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setViewMode(QFileDialog::Detail);

    if (dialog.exec())
    {
        opened_files_model->clear();
        QStringList filePaths = dialog.selectedFiles();

        for (const QString &filePath : filePaths) {
            QFileInfo fileInfo(filePath);
            QString fileName = fileInfo.fileName();

            QList<QStandardItem*> existingItems = opened_files_model->findItems(fileName, Qt::MatchExactly);

            if (existingItems.isEmpty()) {
                QStandardItem *item = new QStandardItem(fileName);

                item->setData(filePath, Qt::UserRole);
                opened_files_model->appendRow(item);
            }
        }
    }
    std::string text = "Opened files: (" + std::to_string(opened_files_model->rowCount()) + ')';
    QString labelText = QString::fromStdString(text);

    ui->files_count_display->setText(labelText);
}
void add_tracks_window::on_open_directory_clicked()
{
    QFileDialog dialog(this);
    dialog.setFileMode(QFileDialog::Directory);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setOption(QFileDialog::ShowDirsOnly, true);

    if (dialog.exec())
    {
        opened_files_model->clear();
        QStringList selectedDirs = dialog.selectedFiles();
        if (!selectedDirs.isEmpty()) {
            QString dirPath = selectedDirs.first();
            QDir dir(dirPath);

            QFileInfoList fileList = dir.entryInfoList(QDir::Files | QDir::NoDotAndDotDot);

            for (const QFileInfo &fileInfo : fileList) {
                QString filePath = fileInfo.absoluteFilePath();
                QString fileName = fileInfo.fileName();

                QList<QStandardItem*> existingItems = opened_files_model->findItems(fileName, Qt::MatchExactly);

                if (existingItems.isEmpty()) {
                    QStandardItem *item = new QStandardItem(fileName);
                    item->setData(filePath, Qt::UserRole);
                    opened_files_model->appendRow(item);
                }
                else display_message(fileName + " is already in the list!");
            }
        }
    }
    std::string text = "Opened files: (" + std::to_string(opened_files_model->rowCount()) + ')';
    QString labelText = QString::fromStdString(text);

    ui->files_count_display->setText(labelText);
} 

void add_tracks_window::on_files_display_clicked(const QModelIndex &index)
{
    QStandardItem* clicked_item = opened_files_model->itemFromIndex(index);
    ui->title_edit->setText(clicked_item->text());
    ui->file_path_edit->setText(clicked_item->data(Qt::UserRole).toString());
    selected_item = index;
}

void add_tracks_window::on_add_track_clicked()
{
    if (!selected_item.isValid()) {
        qDebug() << "No track selected!";
        return;
    }

    QStandardItem* selected = opened_files_model->itemFromIndex(selected_item);
    if (!selected) {
        qDebug() << "Selected item is null!";
        return;
    }

    QString filePath = selected->data(Qt::UserRole).toString();
    QFile file(filePath);

    if (!file.exists())
    {
        display_message(filePath + " is not a valid file!");
        return;
    }
    if (!ui->image_edit->text().isEmpty())
    {
        QFile imageF(ui->image_edit->text());
        if (!imageF.exists())
        {
            display_message(ui->image_edit->text() + " image file does not exist!");
            return;
        }
    }

    QFileInfo info(filePath);

    QString fileName = info.fileName();

    QList<QStandardItem*> existingItems = added_tracks_model->findItems(fileName, Qt::MatchExactly);
    if (!existingItems.isEmpty())
    {
        display_message(fileName + " is already in the list!");
        return;
    }

    track_data data;
    data.album = ui->album_edit->text().toStdString();
    data.art_path = (ui->image_edit->text().toStdString().empty() ? "none" : ui->image_edit->text().toStdString());
    data.song_path = ui->file_path_edit->text().toStdString();
    data.artist = ui->artist_edit->text().toStdString();
    data.title = ui->title_edit->text().toStdString();

    for (const track& _track : current_tracks)
    {
        if (track_data_equal(_track.get_track_data(), data))
        {
            display_message(QString::fromStdString(data.song_path + " is already a saved track."));
            return;
        }
    }
    QStandardItem *item = new QStandardItem(fileName);
    item->setData(filePath, Qt::UserRole);
    new_tracks.push_back(data);
    added_tracks_model->appendRow(item);

    std::string text = "Tracks: (" + std::to_string(new_tracks.size()) + ')';
    QString labelText = QString::fromStdString(text);

    ui->added_tracks_display->setText(labelText);
}


void add_tracks_window::on_pushButton_clicked()
{
    QFileDialog dialog(this, "Choose file(s)...");
    dialog.setFileMode(QFileDialog::ExistingFile);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setViewMode(QFileDialog::Detail);

    if (dialog.exec())
    {
        QStringList selected_file = dialog.selectedFiles();
        if (selected_file.isEmpty())
        {
            display_message("Please select a file!");
            return;
        }

        ui->image_edit->setText(selected_file[0]);
    }
}


void add_tracks_window::on_save_and_exit_clicked()
{
    if (new_tracks.empty())
    {
        display_message("No tracks to save!");
        return;
    }
    const auto& settings = get_settings();
    if (settings.auto_create_backup)
        create_automatic_backup(settings.backup_dir_path);
    bool success = save_tracks(new_tracks);
    if (!success)
    {
        display_message("Failed to save tracks! (DATABASE ERROR)");
        return;
    }
    else this->close();
}


void add_tracks_window::on_remove_selected_files_clicked()
{
    if (!selected_item.isValid()) return;
    opened_files_model->removeRow(selected_item.row());
    std::string text = "Opened files: (" + std::to_string(opened_files_model->rowCount()) + ')';
    QString labelText = QString::fromStdString(text);

    ui->files_count_display->setText(labelText);
}

void add_tracks_window::on_remove_selected_tracks_clicked()
{
    if (!selected_track_item.isValid()) {
        qDebug() << "No track selected for removal!";
        return;
    }

    const int index = selected_track_item.row();

    if (index >= 0 && index < static_cast<int>(new_tracks.size())) {
        added_tracks_model->removeRow(index);
        new_tracks.erase(new_tracks.begin() + index);

        selected_track_item = QModelIndex();
    }
    std::string text = "Added tracks: (" + std::to_string(new_tracks.size()) + ')';
    QString labelText = QString::fromStdString(text);

    ui->added_tracks_display->setText(labelText);
}


void add_tracks_window::on_tracks_display_clicked(const QModelIndex &index)
{
    selected_track_item = index;
}


void add_tracks_window::on_add_all_tracks_clicked()
{
    QMessageBox box(this);
    box.setInformativeText("Adding ALL tracks...");
    box.setText("Are you sure you want to add all tracks?");
    box.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
    box.setDefaultButton(QMessageBox::Yes);
    const int ret = box.exec();
    if (ret != QMessageBox::Yes)
        return;

    current_tracks = get_tracks();
    new_tracks.clear();
    added_tracks_model->clear();

    for (const track& t : current_tracks)
    {
        const track_data& existing_data = t.get_track_data();
        auto* existing_item = new QStandardItem(QString::fromStdString(existing_data.title));
        existing_item->setData(QString::fromStdString(existing_data.song_path), Qt::UserRole);
        added_tracks_model->appendRow(existing_item);
    }

    const QString shared_album = ui->album_edit->text().trimmed();
    const QString shared_artist = ui->artist_edit->text().trimmed();
    const QString shared_art = ui->image_edit->text().trimmed();

    for (int i = 0; i < opened_files_model->rowCount(); ++i)
    {
        const QStandardItem* opened_item = opened_files_model->item(i, 0);
        if (!opened_item)
            continue;

        const QString title_q = opened_item->text();
        const QString path_q = opened_item->data(Qt::UserRole).toString();
        const std::string title = title_q.toStdString();
        const std::string file_path = path_q.toStdString();

        bool already_exists = false;

        for (const track& t : current_tracks)
        {
            if (t.get_track_data().song_path == file_path)
            {
                already_exists = true;
                break;
            }
        }

        if (!already_exists)
        {
            for (int j = 0; j < added_tracks_model->rowCount(); ++j)
            {
                const QStandardItem* added_item = added_tracks_model->item(j, 0);
                if (!added_item)
                    continue;

                if (added_item->data(Qt::UserRole).toString() == path_q)
                {
                    already_exists = true;
                    break;
                }
            }
        }

        if (already_exists)
            continue;

        auto* item = new QStandardItem(title_q);
        item->setData(path_q, Qt::UserRole);
        added_tracks_model->appendRow(item);

        track_data data;
        data.title = title;
        data.song_path = file_path;
        data.album = shared_album.isEmpty() ? "unknown" : shared_album.toStdString();
        data.artist = shared_artist.isEmpty() ? "unknown" : shared_artist.toStdString();
        data.art_path = shared_art.isEmpty() ? "none" : shared_art.toStdString();
        new_tracks.emplace_back(data);
    }

    ui->added_tracks_display->setText(
        "Added tracks (" + QString::number(new_tracks.size()) + " new / " +
        QString::number(added_tracks_model->rowCount()) + " total): "
        );
}

void add_tracks_window::on_remove_all_clicked()
{
    opened_files_model->clear();
    selected_item = QModelIndex();

    if (ui->files_display->selectionModel()) {
        ui->files_display->selectionModel()->clearSelection();
    }

    ui->files_count_display->setText("Opened files: (0)");
}

