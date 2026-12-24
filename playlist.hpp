#ifndef PLAYLIST_HPP
#define PLAYLIST_HPP
#include <string>
#include <vector>
#include "track.hpp"

class playlist
{
private:
    std::string name, cover_art_path = "none";
    int plays = 0;
    std::vector<track> tracks;
public:
    playlist() = default;
    playlist(std::string _name, int _plays, const std::vector<track>& _tracks, std::string _cover_art_path = "none")
    {
        name = std::move(_name);
        plays = std::move(_plays);
        tracks = std::move(_tracks);
        cover_art_path = std::move(_cover_art_path);
    }

    const std::string p_name() const {return name;}
    const std::string cover_art() const {return cover_art_path;}
    const std::vector<track>& get_tracks() const { return tracks; }
    std::vector<track>& get_tracks() { return tracks;}
    const int get_plays() const {return plays;}
    void add_track(track new_track) {tracks.push_back(new_track);}
    ~playlist() = default;
};

#endif // PLAYLIST_HPP
