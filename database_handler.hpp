#ifndef DATABASE_HANDLER_H
#define DATABASE_HANDLER_H
#include <vector>
#include <string>

class track;
class playlist;
struct statistics;

struct saved_settings
{
    bool dark_mode = false;
    bool sidebar_minimized = false;
    bool discord_rich_presence = false;
    bool track_statistics = true;
    bool check_for_updates_on_startup = true;
    bool silent_update = false;
    bool auto_create_backup = true;
    bool auto_remove_old_backups = true;
    int backup_remove_time = 30; // in days --> default of 30 days
    std::string backup_dir_path = "";
};

bool initialise();
bool save_playlist(const playlist& _plst);
bool update_playlist(const std::string& original_name, const playlist& new_playlist);
bool save_track(const track& _trk);
bool save_tracks(const std::vector<track>& trk, bool clear_prev = false);
bool update_tracks(const std::vector<track>& trk);
bool does_playlist_already_exist(const std::string& playlist_name);
bool delete_playlist(const std::string& playlist_name);
bool delete_playlists();
bool save_settings(const saved_settings new_settings);
bool increment_track_plays(const std::string& track_name, const int new_plays);
bool save_statistics(const statistics& stats);

const std::string& get_db_path();
void set_db_name(const std::string& db_path);

const std::vector<track> get_tracks();
const std::vector<playlist> get_playlists();
saved_settings get_settings();
statistics get_statistics();


#endif // DATABASE_HANDLER_H
