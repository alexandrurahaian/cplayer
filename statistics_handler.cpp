#include "statistics_handler.hpp"
#include "database_handler.hpp"
#include "track.hpp"
#include "playlist.hpp"

#include <vector>
#include <string>
#include <QDebug>
#include <chrono>
#include <ctime>

std::string weekday_name_from_tm_wday(int tm_wday)
{
    switch (tm_wday)
    {
    case 0: return "Sunday";
    case 1: return "Monday";
    case 2: return "Tuesday";
    case 3: return "Wednesday";
    case 4: return "Thursday";
    case 5: return "Friday";
    case 6: return "Saturday";
    default: return "unknown";
    }
}

void statistics_handler::increment_total_listened_tracks(int amount)
{
    tracked_statistics.total_listened_tracks += amount;
}

void statistics_handler::begin_tracking()
{
    qDebug().nospace() << "[stats " << this << "] begin_tracking total_ms="
                       << tracked_statistics.total_listening_time;
    if (is_tracking) return;
    is_tracking = true;
    session_start_time = std::chrono::steady_clock::now();

    if (tracked_statistics.install_year == -1)
    {
        std::time_t t = std::time(nullptr);
        std::tm* local_now = std::localtime(&t);
        if (local_now != nullptr)
        {
            tracked_statistics.install_year = local_now->tm_year + 1900;
            tracked_statistics.install_month = local_now->tm_mon + 1;
            tracked_statistics.install_day = local_now->tm_mday;
        }
    }
}

void statistics_handler::stop_tracking()
{
    if (!is_tracking) return;
    is_tracking = false;
    const std::vector<track>& tracks = get_tracks();
    const std::vector<playlist>& playlists = get_playlists();

    tracked_statistics.total_playlists = static_cast<int>(playlists.size());
    tracked_statistics.total_tracks = static_cast<int>(tracks.size());

    int track_count = 0;
    for (const playlist& _playlist : playlists)
    {
        track_count += static_cast<int>(_playlist.get_tracks().size());
    }
    tracked_statistics.total_tracks_in_playlists = track_count;

    int highest_plays = tracked_statistics.most_listened_song_plays;
    for (const track& _track : tracks)
    {
        const track_data& data = _track.get_track_data();
        if (data.track_plays > highest_plays)
        {
            highest_plays = data.track_plays;
            tracked_statistics.most_listened_song_plays = data.track_plays;
            tracked_statistics.most_listened_song_artist = data.artist;
            tracked_statistics.most_listened_song_title = data.title;
        }
    }

    const auto now_tp = std::chrono::steady_clock::now();
    const auto raw_session_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                                    now_tp - session_start_time).count();
    const long long session_ms = std::max<long long>(0, static_cast<long long>(raw_session_ms));

    std::time_t t = std::time(nullptr);
    std::tm* local_now = std::localtime(&t);
    if (local_now != nullptr)
    {
        if (session_ms > tracked_statistics.most_active_day_time)
        {
            tracked_statistics.most_active_day_time = session_ms;
            tracked_statistics.most_active_day = weekday_name_from_tm_wday(local_now->tm_wday);
        }

        if (session_ms > tracked_statistics.highest_session_time)
        {
            tracked_statistics.highest_session_time = session_ms;
            tracked_statistics.highest_session_date =
                std::to_string(local_now->tm_mday) + '/' +
                std::to_string(local_now->tm_mon + 1) + '/' +
                std::to_string(local_now->tm_year + 1900);
        }

        qDebug() << "local_now:"
                 << local_now->tm_mday
                 << (local_now->tm_mon + 1)
                 << (local_now->tm_year + 1900)
                 << "wday:" << local_now->tm_wday;
    }

    qDebug() << "install:"
             << tracked_statistics.install_day
             << tracked_statistics.install_month
             << tracked_statistics.install_year
             << "highest_session_date:"
             << QString::fromStdString(tracked_statistics.highest_session_date);
    save_statistics(tracked_statistics);
}

void statistics_handler::begin_tracking_listening_time()
{
    if (is_tracking_listening) return;
    is_tracking_listening = true;

    listening_start_time = std::chrono::steady_clock::now();
}
void statistics_handler::stop_tracking_listening_time()
{
    if (!is_tracking_listening)
    {
        qDebug().nospace() << "[stats " << this << "] stop_tracking_listening_time skipped (not active), total_ms="
                           << tracked_statistics.total_listening_time;
        return;
    }

    is_tracking_listening = false;

    const auto raw_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                            std::chrono::steady_clock::now() - listening_start_time).count();
    const long long elapsed_ms = std::max<long long>(0, static_cast<long long>(raw_ms));

    tracked_statistics.total_listening_time += elapsed_ms;

    qDebug().nospace() << "[stats " << this << "] added elapsed_ms=" << elapsed_ms
                       << " new total_ms=" << tracked_statistics.total_listening_time;
}