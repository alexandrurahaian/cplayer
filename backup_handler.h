#ifndef BACKUP_HANDLER_H
#define BACKUP_HANDLER_H

#include <string_view>
#include "database_handler.hpp"
#include "playlist.hpp"
#include "statistics_handler.hpp"
#include "track.hpp"

constexpr static std::string_view FULL_BACKUP_FILE_EXTENSION = ".cpb";
constexpr static std::string_view AUTOMATIC_BACKUP_FILE_EXTENSION = ".acpb";
constexpr static std::string_view STATISTICS_BACKUP_FILE_EXTENSION = ".cpbs";
constexpr static std::string_view PLAYLIST_BACKUP_FILE_EXTENSION = ".cpbp";
constexpr static std::string_view TRACKS_BACKUP_FILE_EXTENSION = ".cpbt";
constexpr static std::string_view SETTINGS_BACKUP_FILE_EXTENSION = ".cpbss";

constexpr static std::string_view PLAYLIST_FILE_HEADER = R"(\PLAYLISTS\)";
constexpr static std::string_view STATISTICS_FILE_HEADER = R"(\STATISTICS\)";
constexpr static std::string_view TRACKS_FILE_HEADER = R"(\TRACKS\)";
constexpr static std::string_view SETTINGS_FILE_HEADER = R"(\SETTINGS\)";

constexpr static std::string_view TRACK_FILE_MARK = R"(\T:)";
constexpr static std::string_view TRACK_PARAM_DELIMITER = R"(\TD\)";
constexpr static std::string_view TRACK_PARAM_END_MARK = R"(\TDEND)";

constexpr static std::string_view PLAYLIST_PARAM_DELIMITER = R"(\PD\)";
constexpr static std::string_view PLAYLIST_HEADER_END_MARK = R"(\PDEND)";

constexpr static std::string_view STATISTICS_END_MARK = R"(\STEND)";
constexpr static std::string_view SETTINGS_END_MARK = R"(\SEEND)";
constexpr static std::string_view PLAYLIST_END_MARK = R"(\PEND)";
constexpr static std::string_view TRACKS_END_MARK = R"(\TEND)";

constexpr static int BACKUP_SYS_MAIN_VER = 1;
constexpr static int BACKUP_SYS_MINOR_VER = 0;
constexpr static int BACKUP_SYS_REVISION_VER = 0;

constexpr static int MAX_AUTO_BACKUPS = 10;
constexpr static int MINIMUM_MINUTES_BETWEEN_AUTO_BACKUPS = 5;

enum backup_type
{
    FULL = 0,
    STATISTICS = 1,
    PLAYLISTS = 2,
    TRACKS = 3,
    SETTINGS = 4,
};

struct backup
{
    backup_type type;
    saved_settings settings;
    statistics stats;
    std::vector<playlist> playlists;
    std::vector<track> tracks;
    bool empty = true;
    bool has_settings = false, has_statistics = false;
};

bool create_automatic_backup(const std::string& path, backup_type = FULL);
bool create_full_backup(const std::string& path, bool is_auto = false);
bool create_statistics_backup(const std::string& path, bool is_auto = false);
bool create_playlists_backup(const std::string& path, bool is_auto = false);
bool create_tracks_backup(const std::string& path, bool is_auto = false);
bool create_settings_backup(const std::string& path, bool is_auto = false);

backup get_backup(const std::string& path);

bool clean_old_backups(const std::string& path, float max_age);

#endif // BACKUP_HANDLER_H
