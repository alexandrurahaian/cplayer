#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <thread>
#include <atomic>
#include "database_handler.hpp"
#include "compact_window.h"
#include <mutex>

class playlist;
class track;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    bool is_compact_mode = false;
    bool compact_always_on_top = false;
    void set_compact_mode(bool enable);

private slots:
    void on_playlist_display_btn_clicked(bool checked);
    void on_volume_dial_valueChanged(int value);
    void on_edit_playlists_triggered();
    void on_edit_tracks_triggered();
    void on_add_tracks_triggered();
    void on_open_folder_triggered();
    void on_new_playlist_triggered();
    void on_open_files_triggered();
    void on_quit_mbtn_triggered();
    bool on_clear_opened_mbtn_triggered();
    void on_playback_speed_combo_currentIndexChanged(int index);
    void on_pause_play_btn_clicked();
    void on_stop_btn_clicked();
    void on_prev_btn_clicked();
    void on_shuffle_btn_clicked();
    void on_repeat_btn_clicked();
    void on_skip_btn_clicked();
    void on_search_btn_clicked();
    void on_search_line_edit_returnPressed();
    void on_edit_preferences_triggered();
    void on_view_playlists_mbtn_triggered();
    void on_view_statistics_triggered();
    void on_search_line_edit_textChanged(const QString &arg1);

    void on_sidebar_list_clicked(const QModelIndex &index);
    void on_help_mbtn_triggered();

    // VLC

    void on_track_ended();

    void on_title_box_textChanged(const QString &arg1);

    void on_import_backup_mbtn_triggered();
    void on_create_backup_mbtn_triggered();
    void on_create_track_backup_mbtn_triggered();
    void on_create_playlist_backup_mbtn_triggered();
    void on_create_statistics_backup_mbtn_triggered();
    void on_create_settings_backup_mbtn_triggered();

    // playback
    void on_actionPlay_Pause_triggered();
    void on_actionStop_triggered();
    void on_actionNext_track_triggered();
    void on_actionPrevious_Track_triggered();
    void on_actionShuffle_triggered();
    void on_actionall_triggerd();
    void on_actioncurrent_triggered();
    void on_actionNone_triggered();

    void on_seek_slider_sliderPressed();

    void on_seek_slider_sliderReleased();

    void on_mute_unmute_btn_clicked();
    void on_open_bkp_folder_mbtn_triggered();
    void on_start_compact_mode_mbtn_triggered();

private:
    Ui::MainWindow *ui;
    compact_window* compact_win = nullptr;
    std::mutex title_mutex;
    std::thread seekbar_thread, title_thread;
    std::atomic<bool> is_updating_seekbar{false}, is_updating_title{false}, set_title_text_by_thread{false};
    void start_seekbar_updating();
    void stop_seekbar_updating();
    void start_title_updating();
    void stop_title_updating();
    void set_status(QString new_status);
    void load_playlist(std::unique_ptr<playlist> playlist_to_load);
    void update_selected_sidebar_list_item(int index, bool all_off = false);
    void increment_play();
    void refresh_settings();
    void set_track_info(const track& track);
    bool save_all();

    void updateMuteIcon();
    bool isDarkThemeActive() const;

    void reset_for_db_change();
    void sync_ui_from_player();

    QStandardItemModel* sidebar_model = new QStandardItemModel(this);
protected:
    void closeEvent(QCloseEvent *event) override;
};

#endif // MAIN_WINDOW_H