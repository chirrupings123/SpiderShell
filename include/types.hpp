#pragma once

#include <string>
#include <vector>

namespace spider {

struct Redirection {
    enum class Type { Input, Output, Append };
    Type type;
    std::string file;
};

struct Command {
    std::vector<std::string> args;
    std::vector<Redirection> redirections;
};

struct Pipeline {
    std::vector<Command> commands;
    bool background = false;
    std::string source;
};

}  // namespace spider
