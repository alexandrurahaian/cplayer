#ifndef UTILITY_HPP
#define UTILITY_HPP

#include <string>
#include <vector>
class track;

std::string get_string_from_track_vector(const std::vector<track>& tracks);
std::vector<track> get_tracks_from_string(const std::string& track_str);

struct version
{
    int major = -1, minor = -1, revision = -1;
};

const std::string TRACK_SEPARATOR = "|||";
const std::string TRACK_VALUE_SEPARATOR = "<<&>>";

static std::string newest_version_str = "?.?.?";
constexpr static std::string_view CURRENT_APPLICATION_VERSION = "0.1.0";
constexpr static std::string_view APP_GITHUB_URL = "https://github.com/alexandrurahaian/cplayer";

version get_ver_from_str(const std::string& version_str);

#endif // UTILITY_HPP
