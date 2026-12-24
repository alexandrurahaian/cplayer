#ifndef ADD_TRACKS_WINDOW_H
#define ADD_TRACKS_WINDOW_H

#include <QWidget>
#include <QStandardItemModel>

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

private:
    Ui::add_tracks_window *ui;
    void display_message(const QString& msg);
    QStandardItemModel *opened_files_model;
    QStandardItemModel *added_tracks_model;
};

#endif // ADD_TRACKS_WINDOW_H
