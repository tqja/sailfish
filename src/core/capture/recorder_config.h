#pragma once

#include <filesystem>
#include <string>
#include <vector>

struct RecorderConfig {
    std::string capture_source{ "portal" };
    std::string audio_source{ "default_output" };
    int fps{ 60 };
    int replay_seconds{ 30 };
    std::filesystem::path output_dir;
    std::filesystem::path socket_path;
};

std::vector<std::string> build_args(const RecorderConfig& config);
