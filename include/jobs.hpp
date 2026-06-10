#pragma once

#include <sys/types.h>

#include <string>
#include <vector>

namespace spider {

struct Job {
    int id;
    std::vector<pid_t> pids;
    std::string command;
};

class JobManager {
public:
    void add(std::vector<pid_t> pids, const std::string& command);
    void reap();
    void print() const;

private:
    int nextId_ = 1;
    std::vector<Job> jobs_;
};

}  // namespace spider
