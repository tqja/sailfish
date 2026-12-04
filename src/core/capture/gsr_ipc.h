#pragma once

#include <chrono>
#include <nlohmann/json.hpp>
#include <string>
#include <string_view>
#include "../util/unique_fd.h"

UniqueFD connect_to_gsr(const std::string& socket_path);
UniqueFD connect_with_retry(const std::string& socket_path, std::chrono::milliseconds max_wait);
void send_all(const UniqueFD& fd, std::string_view data);
std::string read_line(const UniqueFD& fd);

class GsrIpc {
public:
    explicit GsrIpc(const std::string& socket_path)
        : fd_{connect_with_retry(socket_path, std::chrono::seconds{5})},
        socket_path_{socket_path} {};

    std::filesystem::path save_replay(int seconds);

private:
    UniqueFD fd_;
    int next_id_{ 1 };
    std::filesystem::path socket_path_{};

    nlohmann::json request(const std::string& name, const nlohmann::json& data);
};
