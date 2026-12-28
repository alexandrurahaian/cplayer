#ifndef STATISTICS_HANDLER_H
#define STATISTICS_HANDLER_H

#include <string>
#include <chrono>

struct statistics
{
    int install_day = 1, install_month = 1, install_year = -1;
    long long total_listening_time = 0, highest_session_time = 0, most_active_day_time = 0, current_session = 0;
    std::string most_active_day = "unknown", highest_session_date = "1/1/2000", most_listened_song_title = "unknown", most_listened_song_artist = "unknown";
    int total_tracks = 0, total_tracks_in_playlists = 0, most_listened_song_plays = 0, total_playlists = 0;
    int total_listened_tracks = 0;
};

inline std::chrono::steady_clock::time_point session_start_time;
inline std::chrono::steady_clock::time_point listening_start_time;

class statistics_handler
{
private:
    bool is_tracking = false, is_tracking_listening = false;
    statistics tracked_statistics;
public:
    statistics_handler() = default;
    statistics_handler(statistics to_track)
    {
        tracked_statistics = to_track;
    };
    ~statistics_handler() = default;

    void increment_total_listened_tracks(int amount = 1);
    void begin_tracking_listening_time();
    void stop_tracking_listening_time();
    void begin_tracking();
    void stop_tracking();
    inline statistics get_current_statistics()
    {
        statistics snapshot = tracked_statistics;

        if (is_tracking)
        {
            const auto now_tp = std::chrono::steady_clock::now();
            const long long elapsed_ms = std::max<long long>(
                0,
                static_cast<long long>(
                    std::chrono::duration_cast<std::chrono::milliseconds>(now_tp - session_start_time).count()
                    )
                );

            snapshot.current_session = elapsed_ms;

            if (elapsed_ms > snapshot.highest_session_time)
            {
                snapshot.highest_session_time = elapsed_ms;
            }

            if (elapsed_ms > snapshot.most_active_day_time)
            {
                snapshot.most_active_day_time = elapsed_ms;
            }
        }
        else
        {
            snapshot.current_session = 0;
        }

        return snapshot;
    }
};

#endif // STATISTICS_HANDLER_H
