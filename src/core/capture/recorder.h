#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>
#include <stop_token>
#include <string>
#include <thread>
#include <vector>

#include "gsr_ipc.h"
#include "gsr_process.h"
#include "recorder_config.h"

class Recorder {
public:
    explicit Recorder(const RecorderConfig& config);

    void request_save(int seconds);

private:
    void run(const std::stop_token& stop);

    GsrProcess gsr_;
    GsrIpc ipc_;
    std::mutex mutex_;
    std::condition_variable_any wake_;
    std::queue<int> pending_;
    std::jthread worker_;
};

