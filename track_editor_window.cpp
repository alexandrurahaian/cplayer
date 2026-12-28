#include "track_editor_window.h"
#include "ui_track_editor_window.h"
#include "album_art_display.h"
#include "database_handler.hpp"
#include "track.hpp"
#include <QStandardItemModel>
#include <vector>
#include <unordered_map>
#include "backup_handler.h"

static bool viewing_art = false;
static std::vector<track> current_tracks;
static std::unordered_map<int, track> edited_tracks;
static QModelIndex selected;
track selected_track;

struct deleted_track {
    int row;
    track item;
};

static std::vector<std::vector<deleted_track>> deleted_batches;

TrackEditor::TrackEditor(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::TrackEditor)
{
    ui->setupUi(this);
    model = new QStandardItemModel(this);
    ui->tracks_view->setModel(model);
    current_tracks = std::move(get_tracks());

    for (const track& _track : current_tracks)
    {
        const track_data& data = _track.get_track_data();
        QStandardItem *item = new QStandardItem(QString::fromStdString(data.title));
        item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        model->appendRow(item);
    }
    ui->total_tracks_display->setText(QString::fromStdString("Total tracks: " + std::to_string(current_tracks.size())));
    ui->tracks_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tracks_view->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->undo_changes_btn->setEnabled(false);
}

TrackEditor::~TrackEditor()
{
    delete ui;
}

void TrackEditor::on_delete_selected_btn_clicked()
{
    QItemSelectionModel *selModel = ui->tracks_view->selectionModel();
    if (!selModel)
        return;

    QModelIndexList rows = selModel->selectedRows();
    if (rows.isEmpty())
    {
        qDebug() << "No tracks selected!";
        return;
    }

    std::sort(rows.begin(), rows.end(), [](const QModelIndex &a, const QModelIndex &b) {
        return a.row() > b.row();
    });

    std::vector<deleted_track> batch;
    for (const QModelIndex &idx : rows)
    {
        const int row = idx.row();
        if (row < 0 || static_cast<size_t>(row) >= current_tracks.size())
            continue;

        batch.push_back(deleted_track{row, current_tracks[static_cast<size_t>(row)]});
        current_tracks.erase(current_tracks.begin() + row);
        model->removeRow(row);
    }

    if (batch.empty())
        return;

    edited_tracks.clear();

    std::reverse(batch.begin(), batch.end());
    deleted_batches.push_back(std::move(batch));

    selected = QModelIndex();
    ui->total_tracks_display->setText(
        QString::fromStdString("Total tracks: " + std::to_string(current_tracks.size()))
        );
    ui->undo_changes_btn->setEnabled(true);
}


void TrackEditor::on_undo_changes_btn_clicked()
{
    if (!deleted_batches.empty())
    {
        std::vector<deleted_track> batch = std::move(deleted_batches.back());
        deleted_batches.pop_back();

        for (const deleted_track &entry : batch)
        {
            const int clampedRow = std::clamp(entry.row, 0, static_cast<int>(current_tracks.size()));
            current_tracks.insert(current_tracks.begin() + clampedRow, entry.item);

            const track_data &data = entry.item.get_track_data();
            auto *item = new QStandardItem(QString::fromStdString(data.title));
            item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
            model->insertRow(clampedRow, item);
        }

        ui->total_tracks_display->setText(
            QString::fromStdString("Total tracks: " + std::to_string(current_tracks.size()))
            );
        ui->undo_changes_btn->setEnabled(!deleted_batches.empty() || ui->track_details_box->isEnabled());
        return;
    }

    const int index = selected.row();
    if (!selected.isValid() || edited_tracks.find(index) == edited_tracks.end())
    {
        qDebug() << "Nothing to undo!";
        ui->undo_changes_btn->setEnabled(false);
        return;
    }

    edited_tracks.erase(index);
    ui->undo_changes_btn->setEnabled(false);
    ui->track_details_box->setEnabled(false);
    ui->apply_changes_btn->setEnabled(false);
}


void TrackEditor::on_save_btn_clicked()
{
    for (const auto& [index, _track] : edited_tracks)
    {
        if (index < 0 || static_cast<size_t>(index) >= current_tracks.size())
        {
            qDebug() << "edit index:" << index
                     << "out of range for current tracks size:" << current_tracks.size();
            return;
        }
    }

    for (const auto& [index, _track] : edited_tracks)
    {
        current_tracks[static_cast<size_t>(index)] = _track;
    }

    const auto& settings = get_settings();
    if (settings.auto_create_backup)
        create_automatic_backup(settings.backup_dir_path);

    if (!save_tracks(current_tracks, true))
    {
        qDebug() << "Failed to save!";
        return;
    }

    edited_tracks.clear();
    deleted_batches.clear();
    model->clear();
    for (const track& _track : current_tracks)
    {
        const track_data& data = _track.get_track_data();
        QStandardItem *item = new QStandardItem(QString::fromStdString(data.title));
        item->setData(QString::fromStdString(data.song_path), Qt::UserRole);
        model->appendRow(item);
    }
    ui->total_tracks_display->setText(QString::fromStdString("Total tracks: " + std::to_string(current_tracks.size())));
}


void TrackEditor::on_view_album_art_clicked()
{
    if (!viewing_art)
    {
        album_art_display *phw = new album_art_display();
        phw->setAttribute(Qt::WA_DeleteOnClose);
        viewing_art = true;

        connect(phw, &QObject::destroyed, this, [this]()
                {
                    viewing_art = false;
                });
        phw->show();
    }
}


void TrackEditor::on_tracks_view_clicked(const QModelIndex &index)
{
    if (index.isValid() && index.row() >= 0 && index.row() < current_tracks.size())
    {
        selected = std::move(index);
        selected_track = current_tracks[index.row()];
        if (ui->track_details_box->isEnabled())
        {
            ui->track_details_box->setEnabled(false);
            ui->title_edit->setText("");
            ui->album_edit->setText("");
            ui->artist_edit->setText("");
            ui->file_path_edit->setText("");
            ui->image_edit->setText("");
        }
    } else qDebug() << "Invalid index!";
}


void TrackEditor::on_start_edit_btn_clicked()
{
    if (!selected.isValid())
    {
        qDebug() << "Invalid index!";
        return;
    }

    const track_data& data = selected_track.get_track_data();

    edited_tracks.emplace(selected.row(), selected_track);
    ui->track_details_box->setEnabled(true);
    ui->title_edit->setText(QString::fromStdString(data.title));
    ui->album_edit->setText(QString::fromStdString(data.album));
    ui->artist_edit->setText(QString::fromStdString(data.artist));
    ui->file_path_edit->setText(QString::fromStdString(data.song_path));
    ui->image_edit->setText(QString::fromStdString(data.art_path));
    ui->apply_changes_btn->setEnabled(true);
    ui->undo_changes_btn->setEnabled(true);
}


void TrackEditor::on_apply_changes_btn_clicked()
{
    track_data new_track_data;
    new_track_data.title = ui->title_edit->text().toStdString();
    new_track_data.album = ui->album_edit->text().toStdString();
    new_track_data.art_path = ui->image_edit->text().toStdString();
    new_track_data.song_path = ui->file_path_edit->text().toStdString();
    new_track_data.artist = ui->artist_edit->text().toStdString();
    new_track_data.id = selected_track.get_track_data().id;
    edited_tracks[selected.row()].edit_track_data(new_track_data);
    ui->apply_changes_btn->setEnabled(false);
    ui->track_details_box->setEnabled(false);
    ui->undo_changes_btn->setEnabled(false);
}