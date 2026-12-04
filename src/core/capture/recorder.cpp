#include "recorder.h"

#include <iostream>

void Recorder::request_save(int seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    pending_.emplace(seconds);
    wake_.notify_one();
}

void Recorder::run(const std::stop_token& stop) {
    while (true) {
        std::unique_lock<std::mutex> lock(mutex_);
        wake_.wait(lock, stop, [this] { return !pending_.empty(); });

        if (stop.stop_requested()) {
            return;
        }

        const int seconds{ pending_.front() };
        pending_.pop();
        lock.unlock();

        try {
            std::cout << ipc_.save_replay(seconds) << std::endl;
        } catch (const std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    }
}
