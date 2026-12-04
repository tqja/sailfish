#include "gsr_process.h"

#include <cerrno>
#include <chrono>
#include <csignal>
#include <cstring>
#include <iostream>
#include <ostream>
#include <spawn.h>
#include <stdexcept>
#include <string>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>
#include <vector>

GsrProcess::GsrProcess(const std::vector<std::string>& args) {
    if (args.empty()) {
        throw std::invalid_argument("GsrProcess: no arguments given");
    }

    std::vector<char*> argv;
    for (const auto& arg : args) {
        argv.push_back(const_cast<char*>(arg.c_str()));
    }
    argv.push_back(nullptr);

    const int rc = posix_spawnp(
        &pid_,
        argv[0],
        nullptr,
        nullptr,
        argv.data(),
        environ);

    if (rc != 0) {
        throw std::system_error(rc, std::generic_category(), "posix_spawnp: gpu-screen-recorder");
    }
}

GsrProcess::~GsrProcess() noexcept {
    stop();
}

void GsrProcess::stop() {
    if (pid_ == -1) {
        return;
    }

    if (kill(pid_, SIGINT) == -1) {
        std::cerr << "kill: " << std::strerror(errno) << '\n';
    }

    const std::chrono::seconds max_wait{5};
    const auto deadline{ std::chrono::steady_clock::now() + max_wait };

    while (std::chrono::steady_clock::now() < deadline) {
        int status{};
        const pid_t result{ waitpid(pid_, &status, WNOHANG) };

        if (result == pid_) {
            pid_ = -1;
            return;
        }
        if (result == 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        else if (errno != EINTR) {
            std::cerr << "waitpid: " << std::strerror(errno) << '\n';
            pid_ = -1;
            return;
        }
    }

    if (kill(pid_, SIGKILL) == -1) {
        std::cerr << "kill: " << std::strerror(errno) << '\n';
    }

    int status{};
    while (waitpid(pid_, &status, 0) == -1) {
        if (errno != EINTR) {
            std::cerr << "waitpid: " << std::strerror(errno) << '\n';
            break;
        }
    }

    pid_ = -1;
}
