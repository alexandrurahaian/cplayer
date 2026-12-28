#include "backup_handler.h"
#include "database_handler.hpp"
#include "playlist.hpp"
#include "statistics_handler.hpp"
#include "track.hpp"
#include <filesystem>
#include <fstream>
#include <string>
#include <ctime>
#include <QFileInfo>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QStringList>
#include <random>
#include <chrono>

namespace file
{
    std::chrono::steady_clock::time_point last_backup_time;
    bool has_last_backup_time = false;

    struct backup_file_info
    {
        std::string header, path;
    };

    const std::string HEADER_MAGIC = R"(\ALX09)";
    std::string create_header(backup_type type, bool is_auto)
    {
        std::string created_header = HEADER_MAGIC;
        std::time_t time = std::time(nullptr);
        std::tm* local_now = std::localtime(&time);

        std::string date_str = R"(\D:)";
        if (local_now != nullptr)
        {
            int year = local_now->tm_year + 1900;
            int month = local_now->tm_mon + 1;
            int day = local_now->tm_mday;
            int hour = local_now->tm_hour;
            int minute = local_now->tm_min;
            int seconds = local_now->tm_sec;

            const std::string year_str = (year > 10 ? std::to_string(year) : '0' + std::to_string(year));
            const std::string month_str = (month < 10 ? '0' + std::to_string(month) : std::to_string(month));
            const std::string day_str = (day > 10 ? std::to_string(day) : '0' + std::to_string(day));
            const std::string hour_str = (hour > 10 ? std::to_string(hour) : '0' + std::to_string(hour));
            const std::string minute_str = (minute > 10 ? std::to_string(minute) : '0' + std::to_string(minute));
            const std::string seconds_str = (seconds > 10 ? std::to_string(seconds) : '0' + std::to_string(seconds));

            date_str += year_str + R"(\)" + month_str + R"(\)" + day_str + '@' + hour_str + R"(\)" + minute_str + R"(\)" + seconds_str;
        }
        else
            date_str += "?\?\?@?\?\?";
        created_header += date_str;
        created_header += R"(\V:)" + std::to_string(BACKUP_SYS_MAIN_VER) + '_' + std::to_string(BACKUP_SYS_MINOR_VER) + '_' + std::to_string(BACKUP_SYS_REVISION_VER);
        created_header += R"(\B_T:)" + std::to_string(type);
        if (is_auto) created_header += R"(\AUTO)";
        return created_header;
    }

    std::string generate_unique_id()
    {
        static constexpr int ID_LEN = 10;
        static constexpr char chars[] =
            "abcdefghijklmnopqrstuvwxyz0123456789";

        thread_local std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<std::size_t> dist(0, sizeof(chars) - 2);

        std::string id;
        id.reserve(ID_LEN);
        for (int i = 0; i < ID_LEN; ++i) {
            id.push_back(chars[dist(rng)]);
        }
        return id;
    }

    std::string get_file_name(backup_type type, bool is_auto)
    {
        std::string made_name;
        std::time_t time = std::time(nullptr);
        std::tm* local_now = std::localtime(&time);

        if (local_now != nullptr)
        {
            int year = local_now->tm_year + 1900;
            int month = local_now->tm_mon + 1;
            int day = local_now->tm_mday;
            int hour = local_now->tm_hour;
            int minute = local_now->tm_min;
            int second = local_now->tm_sec;

            const std::string year_str = (year > 10 ? std::to_string(year) : '0' + std::to_string(year));
            const std::string month_str = (month < 10 ? '0' + std::to_string(month) : std::to_string(month));
            const std::string day_str = (day > 10 ? std::to_string(day) : '0' + std::to_string(day));
            const std::string hour_str = (hour > 10 ? std::to_string(hour) : '0' + std::to_string(hour));
            const std::string minute_str = (minute > 10 ? std::to_string(minute) : '0' + std::to_string(minute));
            const std::string second_str = (second > 10 ? std::to_string(second) : '0' + std::to_string(second));

            const std::string time_str = hour_str + minute_str + second_str + '_' + generate_unique_id();

            made_name = year_str + '_' + month_str + '_' + day_str + '_' + time_str;
            if (is_auto)
            {
                made_name += AUTOMATIC_BACKUP_FILE_EXTENSION;
                return made_name;
            }


            switch (type)
            {
            case backup_type::FULL:
                made_name += FULL_BACKUP_FILE_EXTENSION;
                break;
            case backup_type::PLAYLISTS:
                made_name += PLAYLIST_BACKUP_FILE_EXTENSION;
                break;
            case backup_type::STATISTICS:
                made_name += STATISTICS_BACKUP_FILE_EXTENSION;
                break;
            case backup_type::TRACKS:
                made_name += TRACKS_BACKUP_FILE_EXTENSION;
                break;
            case backup_type::SETTINGS:
                made_name += SETTINGS_BACKUP_FILE_EXTENSION;
                break;
            }
        } else qDebug() << "Couldn't fetch local time!";

        return made_name;
    }

    backup_file_info get_file_info(const std::string& path, backup_type type, bool is_auto)
    {
        std::string file_name = get_file_name(type, is_auto);
        if (file_name.empty()) return {};

        std::string file_path = (std::filesystem::path(path) / file_name).string();

        int tries_left = 50;
        while (std::filesystem::exists(file_path) && tries_left > 0)
        {
            file_path = (std::filesystem::path(path) / get_file_name(type, is_auto)).string();
            tries_left--;
        }

        std::string header = create_header(type, is_auto);
        return {.header = header, .path = file_path};
    }

    std::string create_playlist_header(const playlist& _playlist)
    {
        std::string playlist_header_str;
        playlist_header_str += _playlist.p_name();
        playlist_header_str += PLAYLIST_PARAM_DELIMITER;
        playlist_header_str += std::to_string(_playlist.get_plays());
        playlist_header_str += PLAYLIST_PARAM_DELIMITER;
        playlist_header_str += _playlist.cover_art();
        playlist_header_str += PLAYLIST_HEADER_END_MARK;
        return playlist_header_str;
    }

    std::string create_statistics_header(const statistics& stats)
    {
        std::string stats_header;
        stats_header += R"(\STATISTICS\)";
        stats_header += '\n';
        stats_header += R"(\IY:)";
        stats_header += std::to_string(stats.install_year);
        stats_header += '\n';
        stats_header += R"(\IM:)";
        stats_header += std::to_string(stats.install_month);
        stats_header += '\n';
        stats_header += R"(\ID:)";
        stats_header += std::to_string(stats.install_day);
        stats_header += '\n';
        stats_header += R"(\TLT:)";
        stats_header += std::to_string(stats.total_listening_time);
        stats_header += '\n';
        stats_header += R"(\HST:)";
        stats_header += std::to_string(stats.highest_session_time);
        stats_header += '\n';
        stats_header += R"(\HSTD:)";
        stats_header += stats.highest_session_date;
        stats_header += '\n';
        stats_header += R"(\MADT:)";
        stats_header += std::to_string(stats.most_active_day_time);
        stats_header += '\n';
        stats_header += R"(\MAD:)";
        stats_header += stats.most_active_day;
        stats_header += '\n';
        stats_header += R"(\MLSP:)";
        stats_header += std::to_string(stats.most_listened_song_plays);
        stats_header += '\n';
        stats_header += R"(\MLST:)";
        stats_header += stats.most_listened_song_title;
        stats_header += '\n';
        stats_header += R"(\MLSA:)";
        stats_header += stats.most_listened_song_artist;
        stats_header += '\n';
        stats_header += R"(\TP:)";
        stats_header += std::to_string(stats.total_playlists);
        stats_header += '\n';
        stats_header += R"(\TTP:)";
        stats_header += std::to_string(stats.total_tracks_in_playlists);
        stats_header += '\n';
        stats_header += R"(\TT:)";
        stats_header += std::to_string(stats.total_tracks);
        stats_header += '\n';
        stats_header += R"(\LTT:)";
        stats_header += std::to_string(stats.total_listened_tracks);
        stats_header += '\n';
        stats_header += STATISTICS_END_MARK;

        return stats_header;
    }

    std::string create_track_data(const track& _track)
    {
        std::string track_entry_str;
        const track_data& data = _track.get_track_data();

        track_entry_str += std::to_string(data.id);
        track_entry_str += TRACK_PARAM_DELIMITER;
        track_entry_str += std::to_string(data.track_plays);
        track_entry_str += TRACK_PARAM_DELIMITER;
        track_entry_str += data.title;
        track_entry_str += TRACK_PARAM_DELIMITER;
        track_entry_str += data.artist;
        track_entry_str += TRACK_PARAM_DELIMITER;
        track_entry_str += data.album;
        track_entry_str += TRACK_PARAM_DELIMITER;
        track_entry_str += data.art_path;
        track_entry_str += TRACK_PARAM_DELIMITER;
        track_entry_str += data.song_path;
        track_entry_str += TRACK_PARAM_END_MARK;

        return track_entry_str;
    }

    std::string create_settings_header(const saved_settings& settings)
    {
        auto get_bool_val = [](bool value)
        {
            if (value) return "true";
            else return "false";
        };

        std::string settings_str = static_cast<std::string>(SETTINGS_FILE_HEADER);
        settings_str += '\n';
        settings_str += R"(\BDIR:)";
        settings_str += settings.backup_dir_path;
        settings_str += '\n';
        settings_str += R"(\ACB:)";
        settings_str += get_bool_val(settings.auto_create_backup);
        settings_str += '\n';
        settings_str += R"(\ARB:)";
        settings_str += get_bool_val(settings.auto_remove_old_backups);
        settings_str += '\n';
        settings_str += R"(\BRT:)";
        settings_str += std::to_string(settings.backup_remove_time);
        settings_str += '\n';
        settings_str += R"(\CUS:)";
        settings_str += get_bool_val(settings.check_for_updates_on_startup);
        settings_str += '\n';
        settings_str += R"(\DM:)";
        settings_str += get_bool_val(settings.dark_mode);
        settings_str += '\n';
        settings_str += R"(\DRP:)";
        settings_str += get_bool_val(settings.discord_rich_presence);
        settings_str += '\n';
        settings_str += R"(\SM:)";
        settings_str += get_bool_val(settings.sidebar_minimized);
        settings_str += '\n';
        settings_str += R"(\SU:)";
        settings_str += get_bool_val(settings.silent_update);
        settings_str += '\n';
        settings_str += R"(\TS:)";
        settings_str += get_bool_val(settings.track_statistics);
        settings_str += '\n';
        settings_str += SETTINGS_END_MARK;
        return settings_str;
    }

    std::string create_tracks_header(const std::vector<track>& tracks)
    {
        std::string track_str = R"(\TRACKS\)";
        track_str += '\n';

        for (const track& t : tracks)
        {
            track_str += create_track_data(t) + '\n';
        }

        return track_str;
    }

    bool split_prefix(std::string_view& view, std::string_view delim, std::string& out)
    {
        const auto pos = view.find(delim);
        if (pos == std::string_view::npos)
            return false;

        out.assign(view.substr(0, pos));
        view.remove_prefix(pos + delim.size());
        return true;
    }

    bool parse_int(std::string_view text, int& out)
    {
        if (text.empty())
            return false;

        try
        {
            std::size_t idx = 0;
            const std::string str(text);
            const int value = std::stoi(str, &idx);
            if (idx != str.size())
                return false;
            out = value;
            return true;
        }
        catch (...)
        {
            return false;
        }
    }

    std::vector<track> extract_tracks_from_line(const std::string line)
    {
        std::string_view view(line);
        const std::string_view delim(TRACK_PARAM_DELIMITER);
        const std::string_view end_mark(TRACK_PARAM_END_MARK);

        if (view.find(delim) == std::string_view::npos || view.rfind(end_mark) == std::string_view::npos)
            return {};

        track_data data;
        std::string field;

        if (!split_prefix(view, delim, field) || !parse_int(field, data.id))
        {
            qDebug() << "Failed to convert id:" << QString::fromStdString(field) << "to int!";
            return {};
        }

        if (!split_prefix(view, delim, field) || !parse_int(field, data.track_plays))
        {
            qDebug() << "Failed to convert track plays:" << QString::fromStdString(field) << "to int!";
            return {};
        }

        if (!split_prefix(view, delim, data.title)) return {};
        if (!split_prefix(view, delim, data.artist)) return {};
        if (!split_prefix(view, delim, data.album)) return {};
        if (!split_prefix(view, delim, data.art_path)) return {};
        if (!split_prefix(view, end_mark, data.song_path)) return {};

        return { track(data) };
    }

    std::vector<track> extract_tracks(std::ifstream& file_stream)
    {
        std::vector<track> tracks;
        std::string line;
        bool found_start = false;
        while (std::getline(file_stream, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            if (line == TRACKS_END_MARK) break;
            if (line == TRACKS_FILE_HEADER)
            {
                found_start = true;
                continue;
            }

            if (found_start)
            {
                std::vector<track> fetched = extract_tracks_from_line(line);
                tracks.insert(tracks.end(), fetched.begin(), fetched.end());
            }
        }

        return tracks;
    }

    std::vector<playlist> extract_playlists(std::ifstream& file_stream)
    {
        std::vector<playlist> fetched;

        bool in_playlists = false;
        bool has_active_playlist = false;
        std::string title;
        int plays = 0;
        std::string cover_art;
        std::vector<track> current_tracks;

        auto flush_playlist = [&]()
        {
            if (!has_active_playlist)
                return;

            fetched.emplace_back(title, plays, current_tracks, cover_art);
            title.clear();
            plays = 0;
            cover_art.clear();
            current_tracks.clear();
            has_active_playlist = false;
        };

        auto try_parse_playlist_header = [&](std::string_view line) -> bool
        {
            const std::string_view delim(PLAYLIST_PARAM_DELIMITER);
            const std::string_view end_mark(PLAYLIST_HEADER_END_MARK);

            if (line.find(end_mark) == std::string_view::npos)
                return false;

            std::string_view view = line;
            std::string parsed_title;
            std::string plays_str;
            std::string parsed_cover;

            if (!split_prefix(view, delim, parsed_title)) return false;
            if (!split_prefix(view, delim, plays_str)) return false;
            if (!split_prefix(view, end_mark, parsed_cover)) return false;

            int parsed_plays = 0;
            if (!parse_int(plays_str, parsed_plays))
            {
                qDebug() << "Failed to parse playlist plays:" << QString::fromStdString(plays_str) << "to int!";
                return false;
            }

            flush_playlist();
            title = std::move(parsed_title);
            plays = parsed_plays;
            cover_art = std::move(parsed_cover);
            has_active_playlist = true;
            return true;
        };

        std::string line;
        while (std::getline(file_stream, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            if (line == PLAYLIST_FILE_HEADER)
            {
                in_playlists = true;
                continue;
            }

            if (!in_playlists)
                continue;

            if (line == PLAYLIST_END_MARK)
            {
                flush_playlist();
                break;
            }

            if (line.empty())
                continue;

            if (try_parse_playlist_header(line))
                continue;

            if (has_active_playlist)
            {
                std::vector<track> line_tracks = extract_tracks_from_line(line);
                current_tracks.insert(current_tracks.end(), line_tracks.begin(), line_tracks.end());
            }
        }

        flush_playlist();
        return fetched;
    }

    saved_settings extract_settings(std::ifstream& file)
    {
        auto trim_cr = [](std::string s)
        {
            if (!s.empty() && s.back() == '\r')
                s.pop_back();
            return s;
        };

        const std::vector<std::string> TOKENS = {
            R"(\BDIR:)", R"(\ACB:)", R"(\ARB:)", R"(\BRT:)", R"(\CUS:)",
            R"(\DM:)",   R"(\DRP:)", R"(\SM:)",  R"(\SU:)",  R"(\TS:)"
        };

        saved_settings settings;
        std::string line;
        bool found_start = false;

        auto get_bool_val = [](const std::string& str_val) -> bool {
            return str_val == "true" || str_val == "1";
        };

        auto handle_token = [&](const std::string& token, std::string token_value) {
            if (token == TOKENS[0])
                settings.backup_dir_path = std::move(token_value);
            else if (token == TOKENS[1])
                settings.auto_create_backup = get_bool_val(token_value);
            else if (token == TOKENS[2])
                settings.auto_remove_old_backups = get_bool_val(token_value);
            else if (token == TOKENS[3]) {
                try {
                    settings.backup_remove_time = std::stoi(token_value);
                } catch (...) {
                    qDebug().nospace().noquote()
                    << "Failed to convert settings backup remove time: "
                    << QString::fromStdString(token_value) << " to int!";
                }
            } else if (token == TOKENS[4])
                settings.check_for_updates_on_startup = get_bool_val(token_value);
            else if (token == TOKENS[5])
                settings.dark_mode = get_bool_val(token_value);
            else if (token == TOKENS[6])
                settings.discord_rich_presence = get_bool_val(token_value);
            else if (token == TOKENS[7])
                settings.sidebar_minimized = get_bool_val(token_value);
            else if (token == TOKENS[8])
                settings.silent_update = get_bool_val(token_value);
            else if (token == TOKENS[9])
                settings.track_statistics = get_bool_val(token_value);
        };

        auto handle_settings_line = [&]() {
            for (const std::string& token : TOKENS) {
                const size_t find_pos = line.find(token);
                if (find_pos != std::string::npos) {
                    std::string value = line.substr(find_pos + token.length());
                    handle_token(token, std::move(value));
                    break;
                }
            }
        };

        while (std::getline(file, line)) {
            line = trim_cr(std::move(line));

            if (line == SETTINGS_END_MARK)
                break;

            if (line == SETTINGS_FILE_HEADER) {
                found_start = true;
                continue;
            }

            if (found_start)
                handle_settings_line();
        }

        if (!found_start) {
            qDebug().nospace().noquote() << "Settings start marker not found in backup file.";
        }

        return settings;
    }

    statistics extract_statistics(std::ifstream& file)
    {
        auto trim_cr = [](std::string s)
        {
            if (!s.empty() && s.back() == '\r')
                s.pop_back();
            return s;
        };

        statistics stats;
        std::string line;
        bool found_start = false;

        const std::vector<std::string> TOKENS = {
            R"(\IY:)",   R"(\IM:)",   R"(\ID:)",   R"(\TLT:)",  R"(\HST:)",
            R"(\HSTD:)", R"(\MADT:)", R"(\MAD:)",  R"(\MLSP:)", R"(\MLST:)",
            R"(\MLSA:)", R"(\TP:)",   R"(\TTP:)",  R"(\TT:)", R"(\LTT:)"
        };

        auto handle_token = [&](const std::string& token, std::string value)
        {
            try
            {
                if (token == TOKENS[0]) stats.install_year = std::stoi(value);
                else if (token == TOKENS[1]) stats.install_month = std::stoi(value);
                else if (token == TOKENS[2]) stats.install_day = std::stoi(value);
                else if (token == TOKENS[3]) stats.total_listening_time = std::stol(value);
                else if (token == TOKENS[4]) stats.highest_session_time = std::stol(value);
                else if (token == TOKENS[5]) stats.highest_session_date = value;
                else if (token == TOKENS[6]) stats.most_active_day_time = std::stol(value);
                else if (token == TOKENS[7]) stats.most_active_day = value;
                else if (token == TOKENS[8]) stats.most_listened_song_plays = std::stoi(value);
                else if (token == TOKENS[9]) stats.most_listened_song_title = value;
                else if (token == TOKENS[10]) stats.most_listened_song_artist = value;
                else if (token == TOKENS[11]) stats.total_playlists = std::stoi(value);
                else if (token == TOKENS[12]) stats.total_tracks_in_playlists = std::stoi(value);
                else if (token == TOKENS[13]) stats.total_tracks = std::stoi(value);
                else if (token == TOKENS[14]) stats.total_listened_tracks = std::stoi(value);
            }
            catch (const std::exception& e)
            {
                qDebug() << "Failed to handle token: " << token << '-' << e.what();
            }
        };

        auto handle_statistics_line = [&]()
        {
            const size_t max_size = line.length();
            for (const std::string& token : TOKENS)
            {
                size_t found_pos = line.find(token);
                if (found_pos != std::string::npos && (found_pos + token.length()) <= max_size)
                {
                    handle_token(token, line.substr(found_pos + token.length()));
                    break;
                }
                if (found_pos != std::string::npos) break;
            }
        };

        while (std::getline(file, line))
        {
            line = trim_cr(std::move(line));
            if (line == STATISTICS_END_MARK) break;
            if (line == STATISTICS_FILE_HEADER)
            {
                found_start = true;
                continue;
            }

            if (found_start)
                handle_statistics_line();
        }


        return stats;
    }

    QDateTime get_file_creation_date(const std::string& fpath)
    {
        const QFileInfo finfo = QFileInfo(QString::fromStdString(fpath));
        if (!finfo.exists()) return {};

        const QDateTime birth = finfo.birthTime(QTimeZone::systemTimeZone());
        if (birth.isValid()) return birth;

        return finfo.lastModified(QTimeZone::systemTimeZone());
    }
}

using namespace file;

bool create_full_backup(const std::string& path, bool is_auto)
{
    const std::vector<playlist>& playlists = get_playlists();
    const std::vector<track>& tracks = get_tracks();
    const statistics& stats = get_statistics();
    const saved_settings settings = get_settings();

    backup_file_info f_info = get_file_info(path, backup_type::FULL, is_auto);
    if (f_info.path.empty()) return false;

    const std::filesystem::path out_path(f_info.path);
    if (out_path.has_parent_path()) {
        std::filesystem::create_directories(out_path.parent_path());
    }

    std::ofstream file(out_path);
    if (!file.is_open())
        return false;

    file << f_info.header << "\n\n\n";
    file << PLAYLIST_FILE_HEADER << '\n';

    for (const playlist& _playlist : playlists)
    {
        std::string playlist_header_str = create_playlist_header(_playlist);
        file << playlist_header_str << '\n';

        for (const track& _track : _playlist.get_tracks())
        {
            std::string track_entry_str = create_track_data(_track);

            file << track_entry_str << '\n';
        }
    }

    file << "\n\n\n";
    file << create_tracks_header(tracks);
    file << "\n\n\n";
    file << create_statistics_header(stats);
    file << "\n\n\n";
    file << create_settings_header(settings);
    file.close();
    return !file.fail();
}
bool create_statistics_backup(const std::string& path, bool is_auto)
{
    const statistics& stats = get_statistics();
    backup_file_info f_info = get_file_info(path, backup_type::STATISTICS, is_auto);
    if (f_info.path.empty()) return false;

    const std::filesystem::path out_path(f_info.path);
    if (out_path.has_parent_path()) {
        std::filesystem::create_directories(out_path.parent_path());
    }
    std::ofstream file(out_path);
    if (!file.is_open())
        return false;

    file << f_info.header << "\n\n\n";
    file << create_statistics_header(stats);
    file.close();
    return !file.fail();
}
bool create_playlists_backup(const std::string& path, bool is_auto)
{
    const std::vector<playlist>& playlists = get_playlists();
    backup_file_info f_info = get_file_info(path, backup_type::PLAYLISTS, is_auto);
    if (f_info.path.empty()) return false;

    const std::filesystem::path out_path(f_info.path);
    if (out_path.has_parent_path()) {
        std::filesystem::create_directories(out_path.parent_path());
    }

    std::ofstream file(out_path);
    if (!file.is_open())
        return false;

    file << f_info.header << "\n\n\n";
    file << PLAYLIST_FILE_HEADER << '\n';

    for (const playlist& _playlist : playlists)
    {
        std::string playlist_header_str = create_playlist_header(_playlist);
        file << playlist_header_str << '\n';

        for (const track& _track : _playlist.get_tracks())
        {
            std::string track_entry_str = create_track_data(_track);

            file << track_entry_str << '\n';
        }
    }
    file.close();
    return !file.fail();
}
bool create_tracks_backup(const std::string& path, bool is_auto)
{
    const std::vector<track>& tracks = get_tracks();
    backup_file_info f_info = get_file_info(path, backup_type::TRACKS, is_auto);
    if (f_info.path.empty()) return false;

    const std::filesystem::path out_path(f_info.path);
    if (out_path.has_parent_path()) {
        std::filesystem::create_directories(out_path.parent_path());
    }

    std::ofstream file(out_path);
    if (!file.is_open())
        return false;

    file << f_info.header << "\n\n\n";
    file << create_tracks_header(tracks);
    file.close();
    return !file.fail();
}

bool create_settings_backup(const std::string& path, bool is_auto)
{
    const saved_settings& settings = get_settings();
    backup_file_info f_info = get_file_info(path, backup_type::SETTINGS, is_auto);
    if (f_info.path.empty()) return false;

    const std::filesystem::path out_path(f_info.path);
    if (out_path.has_parent_path()) {
        std::filesystem::create_directories(out_path.parent_path());
    }

    std::ofstream file(out_path);
    if (!file.is_open())
        return false;

    file << f_info.header << "\n\n\n";
    file << create_settings_header(settings);
    file.close();
    return !file.fail();
}

backup get_backup(const std::string& path)
{
    backup fetched;
    backup_type b_type;
    if (!std::filesystem::exists(path)) return fetched;
    const std::string file_ext = std::filesystem::path(path).filename().extension().string();

    if (file_ext == FULL_BACKUP_FILE_EXTENSION) b_type = FULL;
    else if (file_ext == PLAYLIST_BACKUP_FILE_EXTENSION) b_type = PLAYLISTS;
    else if (file_ext == STATISTICS_BACKUP_FILE_EXTENSION) b_type = STATISTICS;
    else if (file_ext == SETTINGS_BACKUP_FILE_EXTENSION) b_type = SETTINGS;
    else if (file_ext == TRACKS_BACKUP_FILE_EXTENSION) b_type = TRACKS;
    else return {};

    std::ifstream file(path);
    if (!file.is_open())
    {
        qDebug() << "Failed to open file @ " << path;
        return fetched;
    }
    if (file.peek() == std::ifstream::traits_type::eof()) return {};
    fetched.type = b_type;

    auto extract_from_start = [&](auto fn)
    {
        file.clear();
        file.seekg(0, std::ios::beg);
        return fn(file);
    };

    if (b_type == PLAYLISTS || b_type == FULL)
        fetched.playlists = extract_from_start(extract_playlists);
    if (b_type == TRACKS || b_type == FULL)
        fetched.tracks = extract_from_start(extract_tracks);
    if (b_type == SETTINGS || b_type == FULL)
        fetched.settings = extract_from_start(extract_settings);
    if (b_type == STATISTICS || b_type == FULL)
        fetched.stats = extract_from_start(extract_statistics);

    if (fetched.stats.install_year != 2000)
        fetched.has_statistics = true;

    if (!fetched.settings.backup_dir_path.empty())
        fetched.has_settings = true;

    /*
    qDebug().nospace().noquote() << "install_day=" << fetched.stats.install_day;
    qDebug().nospace().noquote() << "install_month=" << fetched.stats.install_month;
    qDebug().nospace().noquote() << "install_year=" << fetched.stats.install_year;
    qDebug().nospace().noquote() << "total_listening_time=" << fetched.stats.total_listening_time;
    qDebug().nospace().noquote() << "highest_session_time=" << fetched.stats.highest_session_time;
    qDebug().nospace().noquote() << "most_active_day_time=" << fetched.stats.most_active_day_time;
    qDebug().nospace().noquote() << "current_session=" << fetched.stats.current_session;
    qDebug().nospace().noquote() << "most_active_day=" << QString::fromStdString(fetched.stats.most_active_day);
    qDebug().nospace().noquote() << "highest_session_date=" << QString::fromStdString(fetched.stats.highest_session_date);
    qDebug().nospace().noquote() << "most_listened_song_title=" << QString::fromStdString(fetched.stats.most_listened_song_title);
    qDebug().nospace().noquote() << "most_listened_song_artist=" << QString::fromStdString(fetched.stats.most_listened_song_artist);
    qDebug().nospace().noquote() << "total_tracks=" << fetched.stats.total_tracks;
    qDebug().nospace().noquote() << "total_tracks_in_playlists=" << fetched.stats.total_tracks_in_playlists;
    qDebug().nospace().noquote() << "most_listened_song_plays=" << fetched.stats.most_listened_song_plays;
    qDebug().nospace().noquote() << "total_playlists=" << fetched.stats.total_playlists;
/////////////////////////////////
    qDebug().nospace().noquote() << "dark_mode=" << fetched.settings.dark_mode;
    qDebug().nospace().noquote() << "sidebar_minimized=" << fetched.settings.sidebar_minimized;
    qDebug().nospace().noquote() << "discord_rich_presence=" << fetched.settings.discord_rich_presence;
    qDebug().nospace().noquote() << "track_statistics=" << fetched.settings.track_statistics;
    qDebug().nospace().noquote() << "check_for_updates_on_startup=" << fetched.settings.check_for_updates_on_startup;
    qDebug().nospace().noquote() << "silent_update=" << fetched.settings.silent_update;
    qDebug().nospace().noquote() << "auto_create_backup=" << fetched.settings.auto_create_backup;
    qDebug().nospace().noquote() << "auto_remove_old_backups=" << fetched.settings.auto_remove_old_backups;
    qDebug().nospace().noquote() << "backup_remove_time=" << fetched.settings.backup_remove_time;
    qDebug().nospace().noquote() << "backup_dir_path=" << QString::fromStdString(fetched.settings.backup_dir_path);
/////////////////////////////////
    for (const auto& p: fetched.tracks)
    {
        const auto& td = p.get_track_data();
        qDebug().noquote().nospace() << td.id << ' ' << td.track_plays << ' ' << td.title << ' ' << td.artist << ' ' << td.album << ' ' << td.art_path << ' ' << td.song_path;
    }


    for (const auto& p : fetched.playlists)
    {
        qDebug().noquote().nospace() << p.p_name() << ' ' << p.get_plays() << ' ' << p.cover_art();
        for (const auto& x : p.get_tracks())
        {
            const auto& f = x.get_track_data();
            qDebug().noquote().nospace() << f.id << ' ' << f.track_plays << ' ' << f.title << ' ' << f.artist << ' ' << f.album << ' ' << f.art_path << ' ' << f.song_path;
        }
    }
    */
    fetched.empty = false;
    return fetched;
}

bool clean_old_backups(const std::string& path, float max_age)
{
    if (max_age < 0.0)
        return false;

    bool success = true;
    const QDir dir(QString::fromStdString(path));
    if (!dir.exists())
        return false;

    const QStringList filters = {"*.acpb"};
    QFileInfoList list = dir.entryInfoList(filters, QDir::Files | QDir::Readable, QDir::Time);
    const QDateTime now = QDateTime::currentDateTime();

    const int min_keep = 5;
    if (list.size() <= min_keep)
        return true;

    int remaining = static_cast<int>(list.size());
    for (int i = static_cast<int>(list.size()) - 1; i >= 0; --i)
    {
        if (remaining <= min_keep)
            break;

        const QFileInfo& item = list.at(i);
        QDateTime timestamp = item.birthTime(QTimeZone::systemTimeZone());
        if (!timestamp.isValid())
            timestamp = item.lastModified(QTimeZone::systemTimeZone());
        if (!timestamp.isValid())
            continue;

        if (timestamp.daysTo(now) >= max_age)
        {
            const QString filePath = item.absoluteFilePath();
            if (!QFile::remove(filePath))
            {
                qDebug() << "Failed to delete file:" << filePath;
                success = false;
            } else
            {
                qDebug() << "Removed " << filePath;
                --remaining;
            }
        }
    }

    return success;
}

std::string get_oldest_auto_backup(const std::string& path)
{
    if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path))
    {
        qDebug() << path << " does not exist or isn't a directory!";
        return "";
    }
    std::string file_path;
    QDateTime max = QDateTime::currentDateTime();
    for (const auto& entry : std::filesystem::directory_iterator(path))
    {
        if (entry.path().extension().generic_string() != AUTOMATIC_BACKUP_FILE_EXTENSION) continue;
        if (!entry.is_regular_file()) continue;

        QFileInfo info(entry.path());
        QDateTime timestamp = info.birthTime(QTimeZone::systemTimeZone());
        if (!timestamp.isValid())
            timestamp = info.lastModified(QTimeZone::systemTimeZone());
        if (!timestamp.isValid()) continue;

        if (timestamp < max)
        {
            max = timestamp;
            file_path = entry.path().generic_string();
        }
    }

    return file_path;
}

int get_current_auto_backups(const std::string& path)
{
    if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path))
    {
        qDebug() << path << " does not exist or isn't a directory!";
        return -1;
    }

    int found = 0;
    for (const auto& entry : std::filesystem::directory_iterator(path))
    {
        if (entry.path().extension().generic_string() == AUTOMATIC_BACKUP_FILE_EXTENSION)
            found++;
    }

    return found;
}

bool create_automatic_backup(const std::string& path, backup_type b_type)
{
    if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path))
    {
        qDebug() << path << " does not exist or is not a directory!";
        return false;
    }

    if (has_last_backup_time)
    {
        const auto now_tp = std::chrono::steady_clock::now();
        const auto raw_backup_time_minutes = std::chrono::duration_cast<std::chrono::minutes>(
                                                 now_tp - last_backup_time).count();
        const int backup_time_minutes = std::max<int>(0, static_cast<int>(raw_backup_time_minutes));

        if (backup_time_minutes < MINIMUM_MINUTES_BETWEEN_AUTO_BACKUPS) return false;
    }

    int current_auto_backups = get_current_auto_backups(path);
    if (current_auto_backups == -1) return false;

    if (current_auto_backups >= MAX_AUTO_BACKUPS)
    {
        std::string oldest_path = std::move(get_oldest_auto_backup(path));
        if (oldest_path.empty() || !std::filesystem::exists(oldest_path) || !std::filesystem::is_regular_file(oldest_path))
        {
            qDebug() << "Invalid oldest backup path: " << oldest_path;
            return false;
        }

        try
        {
            while (current_auto_backups >= MAX_AUTO_BACKUPS)
            {
                if (oldest_path.empty() || !std::filesystem::exists(oldest_path) || !std::filesystem::is_regular_file(oldest_path))
                {
                    qDebug() << "Invalid oldest backup path: " << oldest_path;
                    break;
                }

                std::filesystem::remove(oldest_path);
                current_auto_backups--;
                oldest_path = std::move(get_oldest_auto_backup(path));
            }
        }
        catch (const std::exception& e)
        {
            qDebug() << "Failed to delete overflow backups: " << e.what();
            return false;
        }
    }


    bool success = true;

    switch (b_type)
    {
    case FULL:
        success = create_full_backup(path, true);
        break;
    case TRACKS:
        success = create_tracks_backup(path, true);
        break;
    case PLAYLISTS:
        success = create_playlists_backup(path, true);
        break;
    case SETTINGS:
        success = create_settings_backup(path, true);
        break;
    case STATISTICS:
        success = create_statistics_backup(path, true);
        break;
    default:
        success = false;
    }

    if (success)
    {
        last_backup_time = std::chrono::steady_clock::now();
        has_last_backup_time = true;
    }

    return success;
}