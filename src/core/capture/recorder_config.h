#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

struct RecorderConfig {
    std::string capture_source{ "portal" };
    std::string audio_source{ "default_output" };
    int fps{ 60 };
    int replay_seconds{ 30 };
    std::filesystem::path output_dir;
    std::filesystem::path socket_path;
    std::filesystem::path portal_token_path;
};

std::vector<std::string> build_args(const RecorderConfig& config);
std::filesystem::path token_path(const std::filesystem::path& state_dir, std::string_view game_id);
