#include "jobs.hpp"

#include <sys/wait.h>

#include <algorithm>
#include <iostream>

namespace spider {

void JobManager::add(std::vector<pid_t> pids, const std::string& command) {
    jobs_.push_back({nextId_++, std::move(pids), command});
    std::cout << '[' << jobs_.back().id << "] " << jobs_.back().pids.back() << '\n';
}

void JobManager::reap() {
    jobs_.erase(std::remove_if(jobs_.begin(), jobs_.end(), [](Job& job) {
        job.pids.erase(std::remove_if(job.pids.begin(), job.pids.end(), [](pid_t pid) {
            int status;
            return waitpid(pid, &status, WNOHANG) == pid;
        }), job.pids.end());
        if (job.pids.empty()) {
            std::cout << '\n' << '[' << job.id << "] Done  " << job.command << '\n';
            return true;
        }
        return false;
    }), jobs_.end());
}

void JobManager::print() const {
    for (const auto& job : jobs_) std::cout << '[' << job.id << "] Running  " << job.command << " (" << job.pids.back() << ")\n";
}

}  // namespace spider
