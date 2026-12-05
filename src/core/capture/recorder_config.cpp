#include "recorder_config.h"

std::vector<std::string> build_args(const RecorderConfig& config) {
    std::vector<std::string> args {
        "gpu-screen-recorder",
        "-w", config.capture_source,
        "-f", std::to_string(config.fps),
        "-c", "mp4",
        "-r", std::to_string(config.replay_seconds),
        "-a", "default_output",
        "-o", config.output_dir.string(),
        "-ipc", config.socket_path.string()
    };

    if (config.capture_source == "portal") {
        args.emplace_back("-restore-portal-session");
        args.emplace_back("yes");

        args.emplace_back("-portal-session-token-filepath");
        args.emplace_back(config.portal_token_path.string());
    }

    return args;
}

std::filesystem::path token_path(const std::filesystem::path& state_dir, const std::string_view game_id) {
    auto path{ state_dir / "portal" / game_id};
    path += ".token";
    std::filesystem::create_directories(path.parent_path());
    return path;
}
