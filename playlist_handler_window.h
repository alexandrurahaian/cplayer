#ifndef PLAYLIST_HANDLER_WINDOW_H
#define PLAYLIST_HANDLER_WINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>

namespace Ui {
class PlaylistHandlerWindow;
}

class PlaylistHandlerWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit PlaylistHandlerWindow(QWidget *parent = nullptr);
    ~PlaylistHandlerWindow();

private slots:
    void on_load_playlist_btn_clicked();

    void on_pushButton_2_clicked();

    void on_add_selected_btn_clicked();

    void on_add_playlist_cover_check_checkStateChanged(const Qt::CheckState &arg1);

    void on_unload_playlist_btn_clicked();

    void on_playlist_items_search_box_returnPressed();

    void on_tracks_search_box_returnPressed();

    void on_tracks_search_box_textChanged(const QString &arg1);

    void on_playlist_items_search_box_textChanged(const QString &arg1);

    void on_playlist_search_box_returnPressed();

    void on_search_btn_clicked();

    void on_playlist_search_box_textChanged(const QString &arg1);

    void on_delete_selected_btn_clicked();

    void on_cover_image_file_btn_clicked();

    void on_delete_playlist_btn_clicked();

private:
    Ui::PlaylistHandlerWindow *ui;
    QStandardItemModel* playlists_model = new QStandardItemModel(this), *tracks_model = new QStandardItemModel(this), *playlist_tracks_model = new QStandardItemModel(this);
};

#endif // PLAYLIST_HANDLER_WINDOW_H
