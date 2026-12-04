#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>
#include <stop_token>
#include <string>
#include <thread>

#include "gsr_ipc.h"

class Recorder {
public:
    explicit Recorder(const std::string& socket_path)
        : ipc_{ socket_path },
        worker_{ [this](const std::stop_token& stop) { run(stop); }} {}

    void request_save(int seconds);

private:
    void run(const std::stop_token& stop);

    GsrIpc ipc_;
    std::mutex mutex_;
    std::condition_variable_any wake_;
    std::queue<int> pending_;
    std::jthread worker_;
};

