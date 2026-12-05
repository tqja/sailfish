#include "recorder_config.h"

std::vector<std::string> build_args(const RecorderConfig& config) {
    return std::vector<std::string> {
        "gpu-screen-recorder",
        "-w", config.capture_source,
        "-f", std::to_string(config.fps),
        "-c", "mp4",
        "-r", std::to_string(config.replay_seconds),
        "-a", "default_output",
        "-o", config.output_dir.string(),
        "-ipc", config.socket_path.string()
    };
}
