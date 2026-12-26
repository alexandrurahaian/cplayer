#ifndef ADD_TRACKS_WINDOW_H
#define ADD_TRACKS_WINDOW_H

#include <QWidget>
#include <QStandardItemModel>
#include "track.hpp"
namespace Ui {
class add_tracks_window;
}

class add_tracks_window : public QWidget
{
    Q_OBJECT

public:
    explicit add_tracks_window(QWidget *parent = nullptr);
    ~add_tracks_window();

private slots:
    void on_open_file_clicked();

    void on_open_directory_clicked();

    void on_files_display_clicked(const QModelIndex &index);

    void on_add_track_clicked();

    void on_pushButton_clicked();

    void on_save_and_exit_clicked();

    void on_remove_selected_files_clicked();

    void on_remove_selected_tracks_clicked();

    void on_tracks_display_clicked(const QModelIndex &index);

    void on_add_all_tracks_clicked();

    void on_remove_all_clicked();

private:
    Ui::add_tracks_window *ui;
    void display_message(const QString& msg);
    QStandardItemModel *opened_files_model;
    QStandardItemModel *added_tracks_model;
    QModelIndex selected_item, selected_track_item;
    QString title, artist, album, file_path, art_path;
    std::vector<track> new_tracks, current_tracks;
    std::atomic<bool> displaying_message{false};
};

#endif // ADD_TRACKS_WINDOW_H
