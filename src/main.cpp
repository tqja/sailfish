#include <cstdlib>
#include <iostream>

#include "core/capture/recorder.h"
#include "core/capture/recorder_config.h"

int main() {
    const char* home_dir{ std::getenv("HOME") };
    if (home_dir == nullptr) {
        std::cerr << "HOME not set\n";
        return 1;
    }

    const char* runtime_dir{ std::getenv("XDG_RUNTIME_DIR") };
    if (runtime_dir == nullptr) {
        std::cerr << "XDG_RUNTIME_DIR not set\n";
        return 1;
    }

    const std::filesystem::path output_dir{ std::filesystem::path{home_dir} / "Videos" / "sailfish" };
    const std::filesystem::path state_dir{ std::filesystem::path{home_dir} / ".local" / "state" / "sailfish" / "portal" };
    const std::filesystem::path socket_path{ std::filesystem::path{runtime_dir} / "gsr.sock" };

    const std::string game_id{ "steam-730" };

    try {
        const RecorderConfig config {
            .output_dir = output_dir,
            .socket_path = socket_path,
            .portal_token_path = token_path(state_dir, game_id)
        };

        Recorder recorder{ config };

        std::cin.get();
        recorder.request_save(12);
        std::cin.get();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}