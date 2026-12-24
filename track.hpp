#ifndef TRACK_H
#define TRACK_H
#include <string>

struct track_data
{
    int id, track_plays = 0;
    std::string title = "untitled", artist = "unknown", album = "unknown", song_path = "invalid", art_path = "none";
};

inline static bool track_data_equal(const track_data& d1, const track_data& d2)
{
    // true --> not equal
    // false --> equal

    if (d1.song_path == d2.song_path) return true;
    if (d1.title == d2.title && (d2.artist == d2.artist || d2.album == d1.album)) return true;

    return false;
}

class track
{
private:
    track_data data;
public:
    track() = default;
    track(const track_data& _data)
    {
        data = _data;
    }
    ~track() = default;
    const track_data& get_track_data() const {return data;}
    inline void edit_track_data(track_data new_track_data)
    {
        data = std::move(new_track_data);
    }
};

#endif // TRACK_H
