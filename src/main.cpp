#include "core/capture/gsr_ipc.h"
#include "core/util/unique_fd.h"

#include <fcntl.h>
#include <iostream>
#include <string>
#include <string_view>
#include <sys/socket.h>

#include "core/capture/recorder.h"

int main() {
    const char* runtime_dir{ std::getenv("XDG_RUNTIME_DIR") };
    const std::string socket_path{ std::string{runtime_dir} + "/gsr.sock" };

    GsrIpc gsr{socket_path};
    std::filesystem::path clip{};

    Recorder recorder{socket_path};

    try {
        recorder.request_save(15);
        recorder.request_save(5);
        std::cin.get();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }
}