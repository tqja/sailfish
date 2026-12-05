#include "game_detector.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <set>
#include <string>
#include <string_view>
#include <vector>
#include <utility>

namespace {
bool is_numeric(const std::string_view id) {
    return !id.empty() && std::ranges::all_of(id, [](const unsigned char c) { return std::isdigit(c) != 0; });
}
}

std::optional<std::string> match_steam(const std::vector<std::string>& args) {
    constexpr std::string_view prefix{"AppId="};
    if (args.size() < 3
        || std::filesystem::path{args[0]}.filename() != "reaper"
        || args[1] != "SteamLaunch"
        || !args[2].starts_with(prefix)) {
        return std::nullopt;
    }

    const std::string_view app_id { std::string_view{args[2]}.substr(prefix.length()) };
    if (is_numeric(app_id)) {
        return std::string{"steam-"}.append(app_id);
    }

    return std::nullopt;
}

std::vector<std::string> read_cmdline(const std::filesystem::path& file) {
    std::vector<std::string> args;
    std::ifstream input{ file, std::ios::binary };

    std::string arg;
    while (std::getline(input, arg, '\0')) {
        args.push_back(std::move(arg));
    }

    return args;
}

std::set<std::string> scan_games(const std::filesystem::path& proc_dir) {
    std::set<std::string> games;
    for (const auto& entry : std::filesystem::directory_iterator{proc_dir}) {
        if (!is_numeric(entry.path().filename().string())) {
           continue;
        }

        const std::vector<std::string> args{ read_cmdline(entry.path() / "cmdline") };
        if (const auto id{ match_steam(args) }) {
            games.insert(*id);
        }
    }

    return games;
}
