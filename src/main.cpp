#include "core/capture/gsr_ipc.h"
#include "core/util/unique_fd.h"

#include <fcntl.h>
#include <iostream>
#include <string>
#include <string_view>
#include <sys/socket.h>

int main() {
    const char* runtime_dir{ std::getenv("XDG_RUNTIME_DIR") };
    const std::string socket_path{ std::string{runtime_dir} + "/gsr.sock" };

    GsrIpc gsr{socket_path};
    std::filesystem::path clip{};

    try {
        clip = gsr.save_replay(10);
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }

    std::cout << clip << '\n';
}