#ifndef PLAYLIST_SELECT_WINDOW_H
#define PLAYLIST_SELECT_WINDOW_H

#include <QDialog>
#include "playlist.hpp"
#include "database_handler.hpp"

namespace Ui {
class playlist_select_window;
}

class playlist_select_window : public QDialog
{
    Q_OBJECT

public:
    explicit playlist_select_window(QWidget *parent = nullptr);
    ~playlist_select_window();
    playlist selected_playlist;
    bool playlist_exists()
    {
        return (get_playlists().size() > 0);
    }

private slots:
    void on_load_btn_clicked();

    void on_cancel_btn_clicked();

private:
    Ui::playlist_select_window *ui;

    std::vector<playlist> playlists;
};

#endif // PLAYLIST_SELECT_WINDOW_H
