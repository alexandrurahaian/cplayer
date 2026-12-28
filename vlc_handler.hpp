#ifndef VLC_HANDLER_HPP
#define VLC_HANDLER_HPP

#include <string>
#include <stdint.h>
#include <QString>
#include <QObject>
#include "track.hpp"
#include "playlist.hpp"
#include <vector>
#include <memory>
#include <vlc/vlc.h>
#include "statistics_handler.hpp"
struct libvlc_instance_t;
struct libvlc_media_player_t;

struct skip_prev_item
{
    int id;
    track _track;
};

struct increment_return
{
    bool res = false;
    track _track;
};

class vlc_player : public QObject
{
    Q_OBJECT
public:
    vlc_player(QObject *parent = nullptr);
    ~vlc_player();

    void load(const std::string& file_path);
    void play();
    void pause();
    void stop();
    void toggle_pause();
    bool is_paused();
    bool user_wants_paused = false;
    void set_volume(int volume);
    void set_mute(bool mute);
    void set_playback_speed(float rate);
    float get_playback_speed() const;
    const int get_volume();
    const bool is_muted();

    int64_t get_music_length();
    double get_current_positon();
    void set_new_position(double new_val);

    std::string ui_title, ui_artist, ui_album, current_state = "[ N O N E ]";
    bool is_repeating_all = true, is_repeating_1 = false, is_shuffled = false, incremented_current = false, opened_outside_playlist = false;;
    int current_track_plays = 0, selected_volume = 100;
    float selected_playback_speed = 1.0;

    statistics_handler* stat_handler = nullptr;
    std::vector<track> loaded_tracks, original_loaded_tracks;
    std::unique_ptr<playlist> loaded_playlist;
    track *current_track = nullptr;

    skip_prev_item skip();
    skip_prev_item prev();

    increment_return increment_play();

private:
    libvlc_instance_t *vlc_instance;
    libvlc_media_player_t *vlc_media_player;
    libvlc_event_manager_t *event_manager = nullptr;
    static void on_vlc_event(const libvlc_event_t *event, void *o);
    bool paused = false;

signals:
    void track_ended();
};

#endif // VLC_HANDLER_HPP
