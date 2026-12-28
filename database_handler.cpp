#include "SQLiteCpp/SQLiteCpp.h"
#include "database_handler.hpp"
#include "playlist.hpp"
#include "track.hpp"
#include "utility.hpp"
#include "statistics_handler.hpp"
#include <string>
#include <vector>
#include <cstdint>
#include <QDebug>

static std::string DATABASE_NAME = "music.db";
static bool initialised = false;

namespace {
bool hasColumn(SQLite::Database& db, const char* table, const char* column)
{
    std::string sql = "PRAGMA table_info(\"";
    sql += table;
    sql += "\");";

    SQLite::Statement query(db, sql);
    while (query.executeStep())
    {
        const char* name = query.getColumn(1).getText();
        if (name && std::strcmp(name, column) == 0)
        {
            return true;
        }
    }
    return false;
}
}

void set_db_name(const std::string& db_path)
{
    DATABASE_NAME = db_path;
}

const std::string& get_db_path()
{
    return DATABASE_NAME;
}

bool initialise()
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        db.exec(R"(
        CREATE TABLE IF NOT EXISTS "playlists" (
            "name"	TEXT NOT NULL,
            "tracks"	TEXT NOT NULL,
            "plays"	INTEGER DEFAULT 0,
            "track_plays"	TEXT,
            "cover_art"	TEXT DEFAULT 'none',
            PRIMARY KEY("name")
        )
        )"
        );

        db.exec(R"(
CREATE TABLE IF NOT EXISTS "statistics" (
    "install_day"	INTEGER DEFAULT 1,
    "install_month"	INTEGER DEFAULT 1,
    "install_year"	INTEGER DEFAULT -1,
    "total_listening_time"	INTEGER DEFAULT 0,
    "total_tracks_listened" INTEGER DEFAULT 0,
    "highest_session_time"	INTEGER DEFAULT 0,
    "highest_session_date"	TEXT DEFAULT '1/1/2000',
    "most_active_day"	TEXT DEFAULT 'unknown',
    "most_active_day_time"	INTEGER DEFAULT 0,
    "total_playlists"	INTEGER DEFAULT 0,
    "total_tracks"	INTEGER DEFAULT 0,
    "total_tracks_in_playlists"	INTEGER DEFAULT 0,
    "most_listened_song_title"	TEXT,
    "most_listened_song_artist"	INTEGER,
    "most_listened_song_plays"	INTEGER DEFAULT 0
);
        )"
        );

        db.exec(R"(
CREATE TABLE IF NOT EXISTS "tracks" (
    "id"	INTEGER NOT NULL,
    "plays"	INTEGER DEFAULT 0,
    "title"	TEXT NOT NULL,
    "album"	TEXT,
    "artist"	TEXT,
    "song_path"	TEXT NOT NULL,
    "art_path"	TEXT,
    PRIMARY KEY("id" AUTOINCREMENT)
)
        )"
        );

        db.exec(R"(
        CREATE TABLE IF NOT EXISTS "settings" (
            "dark_mode_enabled"	INTEGER DEFAULT 0,
            "sidebar_minimized"	INTEGER DEFAULT 0,
            "discord_rich_presence"	INTEGER DEFAULT 0,
            "track_statistics"	INTEGER DEFAULT 1,
            "check_for_update_on_start"	INTEGER DEFAULT 1,
            "silent_update"	INTEGER DEFAULT 0,
            "auto_create_backup"	INTEGER DEFAULT 1,
            "auto_remove_old_backups"	INTEGER DEFAULT 1,
            "backup_remove_time"	INTEGER DEFAULT 43200,
            "backup_directory_location"	TEXT DEFAULT '.'
        );
        )"
        );

        if (!hasColumn(db, "statistics", "total_tracks_listened"))
        {
            db.exec(R"(
                ALTER TABLE "statistics"
                ADD COLUMN "total_tracks_listened" INTEGER DEFAULT 0;
            )");
        }

        initialised = true;
        qDebug() << "Successfully initialised database: " << DATABASE_NAME;
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qCritical() << "Failed to initialise database: " << e.getErrorCode() << ' ' << e.what();
        return false;
    }
}

const std::vector<track> get_tracks()
{
    if (!initialised)
    {
        qCritical() << "Database not initialised. Aborting fetch...";
        return {};
    }

    std::vector<track> fetched_tracks;
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READONLY);
        SQLite::Statement query(db, "SELECT id, plays, title, album, artist, song_path, art_path FROM tracks");

        while (query.executeStep())
        {
            track_data t_data;
            t_data.id        = query.getColumn(0).getInt();
            t_data.track_plays = query.getColumn(1).getInt();
            t_data.title     = query.getColumn(2).getString();
            t_data.album     = query.getColumn(3).getString();
            t_data.artist    = query.getColumn(4).getString();
            t_data.song_path = query.getColumn(5).getString();
            t_data.art_path  = query.getColumn(6).getString();

            fetched_tracks.emplace_back(t_data);
        }
    }
    catch (const SQLite::Exception& e)
    {
        qCritical() << "Failed to read tracks from database: " << e.getErrorCode() << ' ' << e.what();
        return fetched_tracks;
    }
    return fetched_tracks;
}
const std::vector<playlist> get_playlists()
{
    std::vector<playlist> fetched_playlists;
    std::unordered_map<std::string, int> plays_by_path;

    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READONLY);

        {
            SQLite::Statement tracks_query(db, "SELECT song_path, plays FROM tracks");
            while (tracks_query.executeStep())
            {
                plays_by_path[tracks_query.getColumn(0).getString()] = tracks_query.getColumn(1).getInt();
            }
        }

        SQLite::Statement query(db, "SELECT name, tracks, plays FROM playlists");
        while (query.executeStep())
        {
            std::string name = query.getColumn(0).getString();
            std::string tracksStr = query.getColumn(1).getString();
            int plays = query.getColumn(2).getInt();

            std::vector<track> pl_tracks = get_tracks_from_string(tracksStr);
            for (track& t : pl_tracks)
            {
                track_data td = t.get_track_data();
                auto it = plays_by_path.find(td.song_path);
                if (it != plays_by_path.end())
                {
                    td.track_plays = it->second;
                    t.edit_track_data(td);
                }
            }

            fetched_playlists.emplace_back(std::move(name), plays, std::move(pl_tracks));
        }
    }
    catch (const SQLite::Exception& e)
    {
        qCritical() << "Failed to get playlists: " << e.getErrorCode() << " " << e.what();
        return fetched_playlists;
    }

    return fetched_playlists;
}

bool does_playlist_already_exist(const std::string& playlist_name)
{
    const std::vector<playlist> playlists = get_playlists();
    for (const playlist& _playlist : playlists)
    {
        if (_playlist.p_name() == playlist_name) return true;
    }
    return false;
}

bool save_playlist(const playlist& _plst)
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        SQLite::Statement query(db, "INSERT INTO playlists (name, tracks, plays, cover_art) VALUES (?, ?, ?, ?)");
        SQLite::Statement delete_all(db, "DELETE FROM playlists");

        query.bind(1, _plst.p_name());
        query.bind(2, get_string_from_track_vector(_plst.get_tracks()));
        query.bind(3, _plst.get_plays());
        query.bind(4, _plst.cover_art());

        query.exec();
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qCritical() << "Failed to save playlist: " << e.getErrorCode() << " " << e.what();
        return false;
    }

    return true;
}
bool save_track(track& _trk)
{
    std::vector<track> tracks = get_tracks();
    tracks.push_back(_trk);
    const std::string track_str = get_string_from_track_vector(tracks);
    if (track_str.empty())
    {
        qDebug() << "Track string came out empty!";
        return false;
    }

    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        SQLite::Statement query(db, "INSERT INTO tracks (plays, title, album, artist, song_path, art_path) VALUES (?, ?, ?, ?, ?, ?)");
        SQLite::Statement delete_query(db, "DELETE FROM sqlite_sequence WHERE NAME='tracks'");
        delete_query.exec();

        const track_data& data = _trk.get_track_data();
        query.bind(1, data.track_plays);
        query.bind(2, data.title);
        query.bind(3, data.album);
        query.bind(4, data.artist);
        query.bind(5, data.song_path);
        query.bind(6, (data.art_path.empty() ? "none" : data.art_path));

        query.exec();
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to save track: " << e.getErrorCode() << ' ' << e.what();
        return false;
    }

    return true;
}
bool save_tracks(const std::vector<track>& trk, bool clear_previous)
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        SQLite::Transaction transaction(db);

        if (clear_previous)
        {
            SQLite::Statement delete_all(db, "DELETE FROM tracks");
            delete_all.exec();

            SQLite::Statement delete_seq(db, "DELETE FROM sqlite_sequence WHERE name = 'tracks'");
            delete_seq.exec();
        }

        if (!trk.empty())
        {
            SQLite::Statement query(
                db,
                "INSERT INTO tracks (plays, title, album, artist, song_path, art_path) VALUES (?, ?, ?, ?, ?, ?)"
                );

            for (const track& _track : trk)
            {
                const track_data& data = _track.get_track_data();
                query.reset();
                query.clearBindings();
                query.bind(1, data.track_plays);
                query.bind(2, data.title);
                query.bind(3, data.album);
                query.bind(4, data.artist);
                query.bind(5, data.song_path);
                query.bind(6, (data.art_path.empty() ? "none" : data.art_path));
                query.exec();
            }
        }

        transaction.commit();
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to save tracks: " << e.getErrorCode() << ' ' << e.what();
        return false;
    }
}

int get_track_plays(const track& trk)
{
    const auto& data = trk.get_track_data();
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READONLY);
        SQLite::Statement query(db, "SELECT plays FROM tracks WHERE title = ? LIMIT 1");
        query.bind(1, data.title);

        if (query.executeStep())
        {
            return query.getColumn(0).getInt();
        } else return -1;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to fetch track play count for track:" << data.title
                 << "-->" << e.getErrorCode() << e.what();
        return -1;
    }

    return -1;
}

bool update_tracks(const std::vector<track>& trk)
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        SQLite::Transaction transaction(db);
        if (trk.empty())
        {
            qDebug() << "Attempted to update with empty vector!";
            return false;
        }

        SQLite::Statement delete_all(db, "DELETE FROM tracks");
        delete_all.exec();

        SQLite::Statement reset_seq(db, "DELETE FROM sqlite_sequence WHERE name = 'tracks'");
        reset_seq.exec();

        if (!trk.empty())
        {
            SQLite::Statement query(db, R"(
                INSERT INTO tracks (plays, title, album, artist, song_path, art_path)
                VALUES (?, ?, ?, ?, ?, ?)
            )");

            for (const track& _track : trk)
            {
                const track_data& data = _track.get_track_data();
                query.reset();
                query.clearBindings();

                query.bind(1, data.track_plays);
                query.bind(2, data.title);
                query.bind(3, data.album);
                query.bind(4, data.artist);
                query.bind(5, data.song_path);
                query.bind(6, data.art_path.empty() ? "none" : data.art_path);

                query.exec();
            }
        }

        transaction.commit();
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to save tracks:" << e.getErrorCode() << e.what();
        return false;
    }
}

bool update_playlist(const std::string& original_name, const playlist& new_playlist)
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);

        SQLite::Statement query(db, "UPDATE playlists SET name=?, tracks=?, plays=?, cover_art=? WHERE name=?");
        query.bind(1, new_playlist.p_name());
        query.bind(2, get_string_from_track_vector(new_playlist.get_tracks()));
        query.bind(3, new_playlist.get_plays());
        query.bind(4, new_playlist.cover_art());
        query.bind(5, original_name);

        int rows_affected = query.exec();
        if (rows_affected == 0)
        {
            qDebug() << "No playlist found with original name:" << QString::fromStdString(original_name);
            return false;
        }
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to update playlist with original name:"
                 << QString::fromStdString(original_name)
                 << "-" << e.what();
        return false;
    }
}

bool delete_playlist(const std::string& playlist_name)
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        SQLite::Statement query(db, "DELETE FROM playlists WHERE name=?");
        query.bind(1, playlist_name);

        int rows_affected = query.exec();
        if (rows_affected == 0)
        {
            qDebug() << "No playlist found with name: " << playlist_name;
            return false;
        }
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to delete playlist with name: " << playlist_name << e.what() << ' ' << e.getErrorCode();
        return false;
    }
}

bool delete_playlists()
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        SQLite::Statement query(db, "DELETE FROM playlists");
        query.exec();
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to delete playlists";
        return false;
    }
}

bool save_settings(const saved_settings new_settings)
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        SQLite::Statement clear_query(db, "DELETE FROM settings");
        SQLite::Statement query(db, "INSERT INTO settings (dark_mode_enabled, sidebar_minimized, discord_rich_presence, track_statistics, check_for_update_on_start, silent_update, auto_create_backup, auto_remove_old_backups, backup_remove_time, backup_directory_location) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");

        query.bind(1, new_settings.dark_mode);
        query.bind(2, new_settings.sidebar_minimized);
        query.bind(3, new_settings.discord_rich_presence);
        query.bind(4, new_settings.track_statistics);
        query.bind(5, new_settings.check_for_updates_on_startup);
        query.bind(6, new_settings.silent_update);
        query.bind(7, new_settings.auto_create_backup);
        query.bind(8, new_settings.auto_remove_old_backups);
        query.bind(9, new_settings.backup_remove_time);
        query.bind(10, new_settings.backup_dir_path);

        clear_query.exec();
        query.exec();
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to save settings: " << e.getErrorCode() << ' ' << e.what();
        return false;
    }
}

saved_settings get_settings()
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READONLY);
        SQLite::Statement query(db, "SELECT * FROM settings");

        saved_settings settings;

        while (query.executeStep())
        {
            settings.dark_mode = (query.getColumn(0).getInt() == 1);
            settings.sidebar_minimized = (query.getColumn(1).getInt() == 1);
            settings.discord_rich_presence = (query.getColumn(2).getInt() == 1);
            settings.track_statistics = (query.getColumn(3).getInt() == 1);
            settings.check_for_updates_on_startup = (query.getColumn(4).getInt() == 1);
            settings.silent_update = (query.getColumn(5).getInt() == 1);
            settings.auto_create_backup = (query.getColumn(6).getInt() == 1);
            settings.auto_remove_old_backups = (query.getColumn(7).getInt() == 1);
            settings.backup_remove_time = query.getColumn(8).getInt();
            settings.backup_dir_path = query.getColumn(9).getString();
        }
        return settings;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to get settings: " << e.getErrorCode() << ' ' << e.what();
        return {};
    }
}

bool increment_track_plays(const std::string& track_path, const int new_plays)
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE);
        SQLite::Statement query(db, "UPDATE tracks SET plays=? WHERE song_path = ?");
        query.bind(1, new_plays);
        query.bind(2, track_path);

        int rows = query.exec();
        if (rows <= 0)
        {
            qDebug() << "Failed to increment plays for " << track_path;
            return false;
        }
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to increment plays: " << e.getErrorCode() << ' ' << e.what();
        return false;
    }
}

bool save_statistics(const statistics& stats)
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READWRITE);
        SQLite::Transaction transaction(db);

        SQLite::Statement delete_query(db, "DELETE FROM statistics");
        delete_query.exec();

        SQLite::Statement query(
            db,
            "INSERT INTO statistics ("
            "install_day, install_month, install_year, "
            "total_listening_time, highest_session_time, highest_session_date, "
            "most_active_day, most_active_day_time, "
            "total_playlists, total_tracks, total_tracks_in_playlists, "
            "most_listened_song_title, most_listened_song_artist, most_listened_song_plays,"
            "total_tracks_listened"
            ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"
            );

        query.bind(1, stats.install_day);
        query.bind(2, stats.install_month);
        query.bind(3, stats.install_year);
        query.bind(4, static_cast<std::int64_t>(stats.total_listening_time));
        query.bind(5, static_cast<std::int64_t>(stats.highest_session_time));
        query.bind(6, stats.highest_session_date);
        query.bind(7, stats.most_active_day);
        query.bind(8, static_cast<std::int64_t>(stats.most_active_day_time));
        query.bind(9, stats.total_playlists);
        query.bind(10, stats.total_tracks);
        query.bind(11, stats.total_tracks_in_playlists);
        query.bind(12, stats.most_listened_song_title);
        query.bind(13, stats.most_listened_song_artist);
        query.bind(14, stats.most_listened_song_plays);
        query.bind(15, stats.total_listened_tracks);

        const int rows_inserted = query.exec();
        if (rows_inserted <= 0)
        {
            qDebug() << "Failed to save statistics: no rows inserted.";
            return false;
        }

        transaction.commit();
        return true;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to save statistics:" << e.getErrorCode() << e.what();
        return false;
    }
}

statistics get_statistics()
{
    try
    {
        SQLite::Database db(DATABASE_NAME, SQLite::OPEN_READONLY);
        SQLite::Statement query(
            db,
            "SELECT "
            "install_day, install_month, install_year, "
            "total_listening_time, highest_session_time, highest_session_date, "
            "most_active_day, most_active_day_time, "
            "total_playlists, total_tracks, total_tracks_in_playlists, "
            "most_listened_song_title, most_listened_song_artist, most_listened_song_plays, total_tracks_listened "
            "FROM statistics LIMIT 1"
            );

        statistics stats;

        if (query.executeStep())
        {
            stats.install_day = query.getColumn(0).getInt();
            stats.install_month = query.getColumn(1).getInt();
            stats.install_year = query.getColumn(2).getInt();

            stats.total_listening_time = static_cast<long>(query.getColumn(3).getInt64());
            stats.highest_session_time = static_cast<long>(query.getColumn(4).getInt64());
            stats.highest_session_date = query.getColumn(5).getString();
            stats.most_active_day = query.getColumn(6).getString();
            stats.most_active_day_time = static_cast<long>(query.getColumn(7).getInt64());

            stats.total_playlists = query.getColumn(8).getInt();
            stats.total_tracks = query.getColumn(9).getInt();
            stats.total_tracks_in_playlists = query.getColumn(10).getInt();

            stats.most_listened_song_title = query.getColumn(11).getString();
            stats.most_listened_song_artist = query.getColumn(12).getString();
            stats.most_listened_song_plays = query.getColumn(13).getInt();
            stats.total_listened_tracks = query.getColumn(14).getInt();
        }

        return stats;
    }
    catch (const SQLite::Exception& e)
    {
        qDebug() << "Failed to get statistics:" << e.getErrorCode() << e.what();
        return {};
    }
}