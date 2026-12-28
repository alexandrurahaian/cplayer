#ifndef COMPACT_WINDOW_H
#define COMPACT_WINDOW_H

#include <QMainWindow>
#include "vlc_handler.hpp"
#include <QTimer>

class MainWindow;

namespace Ui {
class compact_window;
}

class compact_window : public QMainWindow
{
    Q_OBJECT

public:
    explicit compact_window(QWidget *parent = nullptr, vlc_player* vlc_handler = nullptr, bool always_on_top = false);
    ~compact_window();
    void refresh_ui();

private slots:
    void on_volume_dial_valueChanged(int value);

    void on_repeat_btn_clicked();

    void on_shuffle_btn_clicked();

    void on_skip_btn_clicked();

    void on_pause_play_btn_clicked();

    void on_stop_btn_clicked();

    void on_prev_btn_clicked();

    void on_playback_speed_combo_currentIndexChanged(int index);

private:
    Ui::compact_window *ui;
    vlc_player* vlc_p;
    QTimer* m_marquee_timer;
    int m_marquee_offset = 30;
};

#endif // COMPACT_WINDOW_H
