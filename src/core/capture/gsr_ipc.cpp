#include "gsr_ipc.h"

#include <cerrno>
#include <chrono>
#include <cstring>
#include <iostream>
#include <string>
#include <string_view>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/un.h>
#include <system_error>
#include <thread>

namespace {
constexpr time_t reply_timeout_seconds{ 5 };
}

UniqueFD connect_with_retry(const std::string& socket_path, const std::chrono::milliseconds max_wait) {
    const auto deadline{ std::chrono::steady_clock::now() + max_wait };

    while (true) {
        try {
            return connect_to_gsr(socket_path);
        } catch (const std::system_error& e) {
            if (deadline < std::chrono::steady_clock::now()
                || (e.code() != std::errc::no_such_file_or_directory
                && e.code() != std::errc::connection_refused)) {
                throw;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}

UniqueFD connect_to_gsr(const std::string& socket_path) {
    UniqueFD fd{ socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0) };
    if (fd.get() == -1) {
        throw std::system_error(errno, std::generic_category(), "socket");
    }

    sockaddr_un address{};
    address.sun_family = AF_UNIX;
    if (socket_path.size() >= sizeof(address.sun_path)) {
       throw std::system_error(ENAMETOOLONG, std::generic_category(), "socket path too long");
    }

    timeval timeout{};
    timeout.tv_sec = reply_timeout_seconds;
    const int sock_rc{ setsockopt(fd.get(), SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) };
    if (sock_rc == -1) {
        throw std::system_error(errno, std::generic_category(), "setsockopt");
    }

    std::memcpy(address.sun_path, socket_path.c_str(), socket_path.size());
    const int conn_rc { connect(fd.get(), reinterpret_cast<sockaddr*>(&address), sizeof(address)) };
    if (conn_rc == -1) {
        throw std::system_error(errno, std::generic_category(), "connect");
    }

    return fd;
}

void send_all(const UniqueFD& fd, const std::string_view data) {
    size_t sent{};
    while (sent < data.size()) {
        const ssize_t n{ send(fd.get(), data.data() + sent, data.size() - sent, MSG_NOSIGNAL)};

        if (n == -1) {
            if (errno == EINTR) {
                continue;
            }
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                throw::std::system_error(ETIMEDOUT, std::generic_category(), "send: timed out");
            }
            throw std::system_error(errno, std::generic_category(), "send");
        }
        if (n == 0) {
            throw std::system_error(EPIPE, std::generic_category(), "send: peer closed connection");
        }

        sent += static_cast<std::size_t>(n);
    }
}

std::string read_line(const UniqueFD& fd) {
    std::string line{};
    while (true) {
        char c{};
        const ssize_t n{ recv(fd.get(), &c, 1, 0) };

        if (n == -1) {
            if (errno == EINTR) {
                continue;
            }
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                throw std::system_error(ETIMEDOUT, std::generic_category(), "recv");
            }
            throw std::system_error(errno, std::generic_category(), "recv");
        }
        if (n == 0) {
            throw std::system_error(ECONNABORTED, std::generic_category(), "recv");
        }

        if (c == '\n') {
            return line;
        }

        line += c;
    }
}

std::filesystem::path GsrIpc::save_replay(int seconds) {
    const auto reply = request("save-replay", {{ "seconds", seconds }});
    return std::filesystem::path{ reply.at("data").get<std::string>() };
}

nlohmann::json GsrIpc::request(const std::string& name, const nlohmann::json& data) {
    if (fd_.get() == -1) {
        fd_ = connect_to_gsr(socket_path_);
    }

    const int id{ next_id_++ };
    const nlohmann::json message{{"id", id}, {"name", name}, {"data", data}};

    nlohmann::json reply{};
    try {
        send_all(fd_, message.dump() + '\n');
        reply = nlohmann::json::parse(read_line(fd_));
    } catch (...) {
        fd_ = UniqueFD{-1};
        throw;
    }

    const int reply_id{ reply.at("id").get<int>() };
    if (reply_id != id) {
        fd_ = UniqueFD{-1};
        throw std::runtime_error("request: expected id "  + std::to_string(id)
            + ", received " + std::to_string(reply_id)
            + ", reply: " + reply.dump());
    }
    if (reply.at("result").get<std::string>() == "error") {
        throw std::runtime_error("request: " + reply.at("data").get<std::string>());
    }

    return reply;
}
