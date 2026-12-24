#ifndef ADD_PLAYLIST_WINDOW_H
#define ADD_PLAYLIST_WINDOW_H

#include <QWidget>
#include <QStandardItemModel>

namespace Ui {
class add_playlist_window;
}

class add_playlist_window : public QWidget
{
    Q_OBJECT

public:
    explicit add_playlist_window(QWidget *parent = nullptr);
    ~add_playlist_window();

private slots:
    void on_save_playlist_btn_clicked();

    void on_add_playlist_art_cover_check_checkStateChanged(const Qt::CheckState &arg1);

    void on_add_selected_btn_clicked();

    void on_remove_selected_btn_clicked();

    void on_playlist_name_box_textChanged(const QString &arg1);

    void on_open_file_btn_clicked();

    void on_tracks_search_edit_returnPressed();

    void on_added_tracks_search_edit_returnPressed();

    void on_tracks_search_edit_textChanged(const QString &arg1);

    void on_added_tracks_search_edit_textChanged(const QString &arg1);

private:
    Ui::add_playlist_window *ui;
    QStandardItemModel* tracks_model = new QStandardItemModel(this);
    QStandardItemModel* added_tracks_model = new QStandardItemModel(this);
};


#endif // ADD_PLAYLIST_WINDOW_H
