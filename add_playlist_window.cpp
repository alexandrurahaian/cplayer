#include "add_playlist_window.h"
#include "ui_add_playlist_window.h"

#include "playlist.hpp"
#include "track.hpp"
#include "database_handler.hpp"
#include <string>
#include <vector>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QFileDialog>
#include <QMessageBox>
#include <QSortFilterProxyModel>
#include <algorithm>
#include "backup_handler.h"
#include <filesystem>

struct indexed_track {
    track item;
    int original_index;
};

std::vector<indexed_track> available_tracks;
std::vector<indexed_track> selected_tracks;

std::vector<track> tracks, added_tracks;

QSortFilterProxyModel *tracks_proxy_model, *added_tracks_proxy_model;
QWidget *mw;

add_playlist_window::add_playlist_window(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::add_playlist_window)
{
    ui->setupUi(this);
    mw = parent;
    tracks_proxy_model = new QSortFilterProxyModel(this);
    tracks_proxy_model->setSourceModel(tracks_model);
    tracks_proxy_model->setFilterCaseSensitivity(Qt::CaseInsensitive);

    added_tracks_proxy_model = new QSortFilterProxyModel(this);
    added_tracks_proxy_model->setSourceModel(added_tracks_model);
    added_tracks_proxy_model->setFilterCaseSensitivity(Qt::CaseInsensitive);

    ui->tracks_list->setModel(tracks_proxy_model);
    ui->added_tracks_list->setModel(added_tracks_proxy_model);
    ui->art_cover_widget->setVisible(false);

    tracks = std::move(get_tracks());
    available_tracks.clear();
    selected_tracks.clear();
    tracks_model->clear();
    added_tracks_model->clear();

    for (int i = 0; i < static_cast<int>(tracks.size()); ++i) {
        const track_data& data = tracks[i].get_track_data();
        available_tracks.push_back({tracks[i], i});

        QStandardItem* item = new QStandardItem(QString::fromStdString(data.title));
        item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        tracks_model->appendRow(item);
    }
}

add_playlist_window::~add_playlist_window()
{
    delete ui;
}

void add_playlist_window::on_save_playlist_btn_clicked()
{
    QMessageBox box(this);
    box.setInformativeText("Are you sure you want to save this playlist?");
    box.setText("Saving playlist...");
    box.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
    box.setDefaultButton(QMessageBox::Yes);
    int ret = box.exec();
    if (ret != QMessageBox::Yes)
        return;

    const auto& settings = get_settings();
    if (settings.auto_create_backup)
        create_automatic_backup(settings.backup_dir_path);

    if (ui->add_playlist_art_cover_check->isChecked() && !std::filesystem::exists(ui->playlist_art_cover_image_edit->text().toStdString()))
    {
        QMessageBox ebox(this);
        ebox.setInformativeText("Invalid art cover image file path: " + ui->playlist_art_cover_image_edit->text() + "! Would you like to continue?");
        ebox.setText("Invalid file path");
        ebox.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        ebox.setDefaultButton(QMessageBox::No);
        int ret = ebox.exec();
        if (ret != QMessageBox::Yes)
            return;
    }

    std::string playlist_name = ui->playlist_name_box->text().toStdString();

    if (does_playlist_already_exist(playlist_name))
    {
        QMessageBox ebox(this);
        ebox.setInformativeText("Playlist with name: " + ui->playlist_name_box->text() + " already exists! Please chose a different name!");
        ebox.setText("Playlist already exists!");
        ebox.setStandardButtons(QMessageBox::Ok);
        ebox.setDefaultButton(QMessageBox::Ok);
        ebox.exec();
        return;
    }

    int plays = 0;

    playlist p(playlist_name, plays, added_tracks, (ui->add_playlist_art_cover_check->isChecked() ? ui->playlist_art_cover_image_edit->text().toStdString() : "none"));
    bool success = save_playlist(p);
    if (!success)
    {
        QMessageBox ebox(this);
        ebox.setInformativeText("Failed to save playlist! Playlist hasn't been added!");
        ebox.setText("Playlist saving failed.");
        ebox.setStandardButtons(QMessageBox::Ok);
        ebox.setDefaultButton(QMessageBox::Ok);
        ebox.exec();
        return;
    }
    this->close();
}

void add_playlist_window::on_add_selected_btn_clicked()
{
    if (!ui->tracks_list->selectionModel()) {
        return;
    }

    ui->save_playlist_btn->setEnabled(!ui->playlist_name_box->text().trimmed().isEmpty());

    QModelIndexList selected = ui->tracks_list->selectionModel()->selectedRows(0);
    std::vector<int> rows;
    rows.reserve(static_cast<size_t>(selected.size()));

    for (const QModelIndex& proxy_idx : selected) {
        if (!proxy_idx.isValid()) {
            continue;
        }

        const QModelIndex source_idx = tracks_proxy_model->mapToSource(proxy_idx);
        const int row = source_idx.row();

        if (source_idx.isValid() &&
            row >= 0 &&
            row < static_cast<int>(available_tracks.size()) &&
            row < static_cast<int>(tracks.size())) {
            rows.push_back(row);
        }
    }

    std::sort(rows.begin(), rows.end());
    rows.erase(std::unique(rows.begin(), rows.end()), rows.end());

    for (int row : rows) {
        QStandardItem* item = tracks_model->item(row, 0);
        if (!item) {
            continue;
        }

        QStandardItem* new_item = new QStandardItem(item->text());
        new_item->setData(item->data(Qt::UserRole), Qt::UserRole);
        added_tracks_model->appendRow(new_item);

        selected_tracks.push_back(available_tracks[row]);
        added_tracks.push_back(tracks[row]);
    }

    std::sort(rows.begin(), rows.end(), std::greater<int>());
    for (int row : rows) {
        tracks_model->removeRow(row);
        available_tracks.erase(available_tracks.begin() + row);
        tracks.erase(tracks.begin() + row);
    }
}

void add_playlist_window::on_remove_selected_btn_clicked()
{
    if (!ui->added_tracks_list->selectionModel()) {
        return;
    }

    QModelIndexList selected = ui->added_tracks_list->selectionModel()->selectedRows(0);
    std::vector<int> rows;
    rows.reserve(static_cast<size_t>(selected.size()));

    for (const QModelIndex& proxy_idx : selected) {
        if (!proxy_idx.isValid()) {
            continue;
        }

        const QModelIndex source_idx = added_tracks_proxy_model->mapToSource(proxy_idx);
        const int row = source_idx.row();

        if (source_idx.isValid() &&
            row >= 0 &&
            row < static_cast<int>(selected_tracks.size()) &&
            row < static_cast<int>(added_tracks.size())) {
            rows.push_back(row);
        }
    }

    std::sort(rows.begin(), rows.end());
    rows.erase(std::unique(rows.begin(), rows.end()), rows.end());

    for (int row : rows) {
        const indexed_track& entry = selected_tracks[row];
        const track_data& data = entry.item.get_track_data();

        int target_idx = std::clamp(entry.original_index, 0, static_cast<int>(available_tracks.size()));

        QStandardItem* restored_item = new QStandardItem(QString::fromStdString(data.title));
        restored_item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        tracks_model->insertRow(target_idx, restored_item);

        available_tracks.insert(available_tracks.begin() + target_idx, entry);

        if (row < static_cast<int>(added_tracks.size())) {
            int tracks_target = std::clamp(target_idx, 0, static_cast<int>(tracks.size()));
            tracks.insert(tracks.begin() + tracks_target, added_tracks[row]);
        }
    }

    std::sort(rows.begin(), rows.end(), std::greater<int>());
    for (int row : rows) {
        added_tracks_model->removeRow(row);
        selected_tracks.erase(selected_tracks.begin() + row);
        added_tracks.erase(added_tracks.begin() + row);
    }

    ui->save_playlist_btn->setEnabled(added_tracks_model->rowCount() > 0);
}

void add_playlist_window::on_add_playlist_art_cover_check_checkStateChanged(const Qt::CheckState &arg1)
{
    ui->art_cover_widget->setVisible(arg1 == Qt::Checked);
}

void add_playlist_window::on_playlist_name_box_textChanged(const QString &arg1)
{
    const bool has_name = !ui->playlist_name_box->text().trimmed().isEmpty();
    const bool has_tracks = !selected_tracks.empty();
    ui->save_playlist_btn->setEnabled(has_name && has_tracks);
}

void add_playlist_window::on_open_file_btn_clicked()
{
    QFileDialog dialog(this);
    dialog.setFileMode(QFileDialog::ExistingFile);
    dialog.setNameFilter(tr("Images (*.png *.jpg *.jpeg *.PNG *.JPG *.JPEG"));
    if (dialog.exec())
        ui->playlist_art_cover_image_edit->setText(dialog.selectedFiles().at(0));
}


void add_playlist_window::on_tracks_search_edit_returnPressed()
{
    tracks_proxy_model->setFilterFixedString(ui->tracks_search_edit->text());
}

void add_playlist_window::on_added_tracks_search_edit_returnPressed()
{
    added_tracks_proxy_model->setFilterFixedString(ui->added_tracks_search_edit->text());
}

void add_playlist_window::on_tracks_search_edit_textChanged(const QString &arg1)
{
    if (ui->tracks_search_edit->text().isEmpty())
        tracks_proxy_model->setFilterFixedString("");
}

void add_playlist_window::on_added_tracks_search_edit_textChanged(const QString &arg1)
{
    if (ui->added_tracks_search_edit->text().isEmpty())
        added_tracks_proxy_model->setFilterFixedString("");
}

