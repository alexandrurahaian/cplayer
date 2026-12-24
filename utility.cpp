#include "utility.hpp"
#include <vector>
#include "track.hpp"
#include <string>
#include <QDebug>



std::string get_string_from_track_vector(const std::vector<track>& tracks)
{
    std::string result;

    for (const auto& track : tracks)
    {
        std::string append_str;
        const track_data& t_data = track.get_track_data();
        append_str = std::to_string(t_data.id) + TRACK_VALUE_SEPARATOR + (t_data.title.empty() ? "no title" : t_data.title) + TRACK_VALUE_SEPARATOR + (t_data.album.empty() ? "unknown" : t_data.album) + TRACK_VALUE_SEPARATOR + (t_data.artist.empty() ? "unknown" : t_data.artist) +
                     TRACK_VALUE_SEPARATOR + t_data.song_path + TRACK_VALUE_SEPARATOR + (t_data.art_path.empty() ? "none" : t_data.art_path);
        if (result.empty()) result += append_str;
        else result += (TRACK_SEPARATOR + append_str);
    }

    return result;
}

std::vector<std::string> split_by_delimiter(const std::string& text, const std::string& delimiter)
{
    std::vector<std::string> parts;
    if (delimiter.empty())
    {
        parts.push_back(text);
        return parts;
    }

    size_t pos = 0;
    while (true)
    {
        const size_t found = text.find(delimiter, pos);
        if (found == std::string::npos)
        {
            parts.push_back(text.substr(pos));
            break;
        }
        parts.push_back(text.substr(pos, found - pos));
        pos = found + delimiter.size();
    }

    return parts;
}

track_data parse_track_fields(const std::vector<std::string>& fields)
{
    track_data t_data{};

    for (size_t idx = 0; idx < fields.size(); ++idx)
    {
        const std::string& val = fields[idx];
        switch (idx)
        {
        case 0:
        {
            if (val.empty())
            {
                t_data.id = 0;
            }
            else
            {
                try
                {
                    t_data.id = std::stoi(val);
                }
                catch (const std::exception& e)
                {
                    qDebug() << "Failed to parse id as int:"
                             << QString::fromStdString(val)
                             << "(" << e.what() << ")";
                    t_data.id = 0;
                }
            }
            break;
        }
        case 1:
            t_data.title = val;
            break;
        case 2:
            t_data.album = val;
            break;
        case 3:
            t_data.artist = val;
            break;
        case 4:
            t_data.song_path = val;
            break;
        case 5:
            t_data.art_path = val;
            break;
        default:
            break;
        }
    }

    return t_data;
}

std::vector<track> get_tracks_from_string(const std::string& track_str)
{
    std::vector<track> result;
    if (track_str.empty())
        return result;

    const std::vector<std::string> raw_tracks = split_by_delimiter(track_str, TRACK_SEPARATOR);

    for (size_t i = 0; i < raw_tracks.size(); ++i)
    {
        const std::string& raw_track = raw_tracks[i];

        if (raw_track.empty() && i + 1 == raw_tracks.size() && !TRACK_SEPARATOR.empty())
            continue;

        if (raw_track.empty())
            continue;

        const std::vector<std::string> fields = split_by_delimiter(raw_track, TRACK_VALUE_SEPARATOR);
        result.emplace_back(parse_track_fields(fields));
    }

    return result;
}

version get_ver_from_str(const std::string& version_str)
{
    version ver;
    int ver_nr = 0;
    int current = 0;
    for (const char& c : version_str)
    {
        if (c >= 0 && c <= 9)
            ver_nr += c - '0';

        if (c == '.')
        {
            if (current == 0) ver.major = ver_nr;
            else if (current == 1) ver.minor = ver_nr;
            else if (current == 2) ver.revision = ver_nr;

            ver_nr = 0;
            current++;
        }
    }
    return ver;
}