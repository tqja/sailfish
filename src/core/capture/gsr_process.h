#pragma once
#include <vector>


class GsrProcess {
public:
    explicit GsrProcess(const std::vector<std::string>& args);
    ~GsrProcess() noexcept;

    GsrProcess(const GsrProcess&) = delete;
    GsrProcess& operator=(const GsrProcess&) = delete;

    void stop();

private:
    pid_t pid_{ -1 };
};
