#include <cstdlib>
#include <iostream>
#include <string>

#include "core/capture/recorder.h"
#include "core/capture/recorder_config.h"

int main() {
    const char* runtime_dir{ std::getenv("XDG_RUNTIME_DIR") };
    if (runtime_dir == nullptr) {
        std::cerr << "XDG_RUNTIME_DIR not set\n";
        return 1;
    }
    const std::filesystem::path socket_path{ std::filesystem::path{runtime_dir} / "gsr.sock" };

    const RecorderConfig config{
        "portal",
        "default_output",
        60,
        30,
        "/home/tja/Videos/rec",
        socket_path };

    try {
        Recorder recorder{ config };

        std::cin.get();
        recorder.request_save(12);
        std::cin.get();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}