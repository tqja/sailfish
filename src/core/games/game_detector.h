#pragma once

#include <filesystem>
#include <optional>
#include <set>
#include <string>
#include <vector>


std::optional<std::string> match_steam(const std::vector<std::string>& args);
std::vector<std::string> read_cmdline(const std::filesystem::path& file);
std::set<std::string> scan_games(const std::filesystem::path& proc_dir);