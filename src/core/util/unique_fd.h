#pragma once

#include <unistd.h>
#include <utility>


class UniqueFD {
public:
    explicit UniqueFD(const int fd) : fd_(fd) {}
    UniqueFD(UniqueFD&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {}
    ~UniqueFD() { close_if_owned(fd_); }

    UniqueFD(const UniqueFD&) = delete;
    UniqueFD& operator=(const UniqueFD&) = delete;

    UniqueFD& operator=(UniqueFD&& other) noexcept {
        if (&other != this) {
            close_if_owned(fd_);
            fd_ = std::exchange(other.fd_, -1);
        }
        return *this;
    }

    int get() const {
        return fd_;
    }

private:
    int fd_;

    static void close_if_owned(const int fd) noexcept {
        if (fd != -1) {
            close(fd);
        }
    }
};
