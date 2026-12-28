#include "vlc_handler.hpp"
#include <vlc/vlc.h>
#include <QDebug>
#include <QDir>
#include <QUrl>
#include "database_handler.hpp"

vlc_player::vlc_player(QObject *parent)
    : QObject(parent)
{
    const char *const vlc_args[] = {
        "--intf=dummy",
        "--no-osd",
        "--no-audio-time-stretch",
        "--audio-filter=spatializer",
        "--spatializer-roomsize=0.92",
        "--spatializer-width=1.0",
        "--spatializer-wet=0.65",
        "--spatializer-dry=0.55",
        "--spatializer-damp=0.35"
    };
    vlc_instance = libvlc_new(9, vlc_args);

    if (!vlc_instance) {
        qWarning() << "libvlc_new with spatializer failed:" << libvlc_errmsg();
        const char *const fallback_args[] = {
            "--intf=dummy",
            "--no-osd",
            "--no-audio-time-stretch"
        };
        vlc_instance = libvlc_new(3, fallback_args);
    }

    if (!vlc_instance) {
        qCritical() << "libvlc_new fallback failed:" << libvlc_errmsg();
        return;
    }

    vlc_media_player = libvlc_media_player_new(vlc_instance);

    if (vlc_media_player) {
        event_manager = libvlc_media_player_event_manager(vlc_media_player);
        if (event_manager) {
            libvlc_event_attach(event_manager, libvlc_MediaPlayerEndReached, &vlc_player::on_vlc_event, this);
        }
    }

    if (stat_handler) stat_handler = new statistics_handler();
}

vlc_player::~vlc_player() {
    if (vlc_media_player) {
        libvlc_media_player_stop(vlc_media_player);
        libvlc_media_player_release(vlc_media_player);
    }
    if (event_manager)
    {
        libvlc_event_detach(event_manager, libvlc_MediaPlayerEndReached, &vlc_player::on_vlc_event, this);
        event_manager = nullptr;
    }
    if (vlc_instance) {
        libvlc_release(vlc_instance);
    }

    delete stat_handler;
    delete current_track;
    loaded_playlist.reset();
}

bool vlc_player::is_paused()
{
    if (!vlc_media_player) return false;
    return (libvlc_media_player_get_state(vlc_media_player) == libvlc_Paused);
}

void vlc_player::toggle_pause() {
    if (!vlc_media_player) return;

    libvlc_state_t state = libvlc_media_player_get_state(vlc_media_player);
    if (state == libvlc_Paused) {
        libvlc_media_player_set_pause(vlc_media_player, 0);
        paused = false;
    } else if (state == libvlc_Playing || state == libvlc_Buffering) {
        if (libvlc_media_player_can_pause(vlc_media_player)) {
            libvlc_media_player_set_pause(vlc_media_player, 1);
            paused = true;
        }
    } else {
        libvlc_media_player_play(vlc_media_player);
        paused = false;
    }
}

void vlc_player::load(const std::string& filePath) {
    if (!vlc_instance || !vlc_media_player) return;

    QString qPath = QString::fromUtf8(filePath.c_str());
    if (qPath.startsWith(QStringLiteral("file:"), Qt::CaseInsensitive)) {
        qPath = QUrl(qPath).toLocalFile();
    }
    qPath = QDir::cleanPath(qPath);
    const QString nativePath = QDir::toNativeSeparators(qPath);

    if (!QFileInfo::exists(nativePath)) {
        qWarning() << "Audio file does not exist:" << nativePath;
    }

    const QByteArray utf8Path = nativePath.toUtf8();
    libvlc_media_t *media = libvlc_media_new_path(vlc_instance, utf8Path.constData());
    if (!media) {
        qWarning() << "libvlc_media_new_path failed for" << nativePath << ":" << libvlc_errmsg();
        return;
    }

    libvlc_media_player_set_media(vlc_media_player, media);
    libvlc_media_release(media);
}

void vlc_player::play() {
    if (!vlc_media_player) return;

    libvlc_state_t state = libvlc_media_player_get_state(vlc_media_player);
    if (state == libvlc_Paused) {
        libvlc_media_player_set_pause(vlc_media_player, 0);
    } else {
        int rc = libvlc_media_player_play(vlc_media_player);
        if (rc != 0) {
            qWarning() << "libvlc_media_player_play failed (" << rc << "):" << libvlc_errmsg();
        }
    }
}

void vlc_player::pause() {
    if (!vlc_media_player) return;

    libvlc_media_player_set_pause(vlc_media_player, 1);
}

void vlc_player::stop() {
    if (!vlc_media_player) return;
    libvlc_media_player_stop(vlc_media_player);
    paused = true;
}

int64_t vlc_player::get_music_length()
{
    if (!vlc_media_player) return -1;
    return static_cast<int64_t>(libvlc_media_player_get_length(vlc_media_player));
}

double vlc_player::get_current_positon()
{
    if (!vlc_media_player) return 0.0;
    return static_cast<double>(libvlc_media_player_get_position(vlc_media_player));
}

void vlc_player::set_new_position(double new_val)
{
    if (!vlc_media_player) return;
    libvlc_media_player_set_position(vlc_media_player, static_cast<float>(new_val));
}

void vlc_player::on_vlc_event(const libvlc_event_t *event, void *o)
{
    auto *self = static_cast<vlc_player *>(o);
    if (!self || !event) return;

    if (event->type == libvlc_MediaPlayerEndReached) {
        QMetaObject::invokeMethod(self, [self]() {
            self->paused = true;
            emit self->track_ended();
        }, Qt::QueuedConnection);
    }
}

void vlc_player::set_volume(int volume)
{
    if (!vlc_media_player) return;
    if (volume < 0) volume = 0;
    libvlc_audio_set_volume(vlc_media_player, volume);
    selected_volume = volume;
}

const int vlc_player::get_volume()
{
    if (!vlc_media_player) return -1;
    return libvlc_audio_get_volume(vlc_media_player);
}

void vlc_player::set_mute(bool mute)
{
    if (!vlc_media_player) return;
    libvlc_audio_set_mute(vlc_media_player, mute ? 1 : 0);
}

const bool vlc_player::is_muted()
{
    if (!vlc_media_player) return false;
    return libvlc_audio_get_mute(vlc_media_player) != 0;
}

void vlc_player::set_playback_speed(float rate) {
    if (!vlc_media_player) return;
    if (rate <= 0.05f) rate = 0.05f;
    libvlc_media_player_set_rate(vlc_media_player, rate);
}

float vlc_player::get_playback_speed() const {
    if (!vlc_media_player) return 1.0f;
    return libvlc_media_player_get_rate(vlc_media_player);
}

increment_return vlc_player::increment_play()
{
    if (opened_outside_playlist == true)
        return {.res = true};

    if (this->current_track == nullptr || this->incremented_current)
        return {.res = false};

    const track_data& data = this->current_track->get_track_data();
    const int track_nr = static_cast<int>(this->loaded_tracks.size());

    for (int i = 0; i < track_nr; ++i) {
        track& fetched_track = this->loaded_tracks[i];
        track_data& fetched_data = const_cast<track_data&>(fetched_track.get_track_data());

        if (data.title == fetched_data.title && data.song_path == fetched_data.song_path) {
            fetched_data.track_plays++;
            this->current_track->edit_track_data(fetched_data);
            increment_track_plays(fetched_data.song_path, fetched_data.track_plays);
            current_track_plays++;
            this->incremented_current = true;
            for (track& t : original_loaded_tracks)
            {
                auto& d = const_cast<track_data&>(t.get_track_data());
                if (d.song_path == fetched_data.song_path)
                    d.track_plays = fetched_data.track_plays;
            }

            return {.res = true, ._track = fetched_track};
        }
    }

    return {.res = false};
}

skip_prev_item vlc_player::skip()
{
    this->stop();
    const int track_nr = static_cast<int>(this->loaded_tracks.size());
    if (track_nr == 0) return {.id = -1};

    int current_idx = -1;
    if (this->current_track != nullptr) {
        const track_data& loaded_data = this->current_track->get_track_data();
        for (int i = 0; i < track_nr; ++i) {
            const track_data& fetched_data = this->loaded_tracks[i].get_track_data();
            if (fetched_data.title == loaded_data.title &&
                fetched_data.song_path == loaded_data.song_path) {
                current_idx = i;
                break;
            }
        }
    }

    const int next_idx = (current_idx >= 0 && current_idx + 1 < track_nr)
                             ? (current_idx + 1)
                             : 0;

    if (current_idx != 0 && next_idx == 0 && !this->is_repeating_all) return {.id = -1};

    track& next_track = this->loaded_tracks[next_idx];
    const track_data& next_track_data = next_track.get_track_data();

    this->current_track = &next_track;
    this->load(next_track_data.song_path);
    incremented_current = false;
    if (!user_wants_paused)
    {
        this->play();
        increment_play();
    }
    return {.id = next_idx, ._track = next_track};
}

skip_prev_item vlc_player::prev()
{
    const int track_nr = static_cast<int>(this->loaded_tracks.size());
    if (track_nr < 2 || !this->current_track) return {.id = -1};

    const track_data& loaded_track_data = this->current_track->get_track_data();

    for (int i = 0; i < track_nr - 1; ++i) {
        track& iterated_track = this->loaded_tracks[i];
        const track_data& next_track_data = this->loaded_tracks[i + 1].get_track_data();

        if (loaded_track_data.title == next_track_data.title &&
            loaded_track_data.song_path == next_track_data.song_path) {
            this->current_track = &iterated_track;
            this->stop();
            this->load(iterated_track.get_track_data().song_path);
            incremented_current = false;
            if (!user_wants_paused)
            {
                this->play();
                increment_play();
            }
            return {.id = i, ._track = iterated_track};
        }
    }

    return {.id = -1};
}