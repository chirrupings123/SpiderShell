#pragma once

#include "config.hpp"
#include "history.hpp"
#include "jobs.hpp"
#include "line_editor.hpp"
#include "types.hpp"

#include <string>
#include <vector>

namespace spider {

class Shell {
public:
    Shell();
    int run();
    int runCommand(const std::string& line);

private:
    bool isBuiltin(const std::string& name) const;
    int executeBuiltin(const Command& command, bool child = false);
    int executePipeline(const Pipeline& pipeline);
    std::vector<std::string> availableCommands() const;
    void loadPathCommands();
    void printBanner() const;

    Config config_;
    History history_;
    JobManager jobs_;
    LineEditor editor_;
    std::vector<std::string> pathCommands_;
    bool running_ = true;
    bool interactive_ = false;
};

}  // namespace spider
