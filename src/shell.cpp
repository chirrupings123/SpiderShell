#include "shell.hpp"

#include "parser.hpp"

#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <set>
#include <sstream>

namespace spider {
namespace {
std::string homePath(const char* suffix) {
    const char* home = std::getenv("HOME");
    return std::string(home ? home : ".") + suffix;
}
const std::vector<std::string> builtins = {
    "cd", "pwd", "exit", "help", "clear", "spidey", "webhead", "multiverse", "history", "jobs", "theme",
    "leap", "thwip"
};
void applyRedirections(const Command& command) {
    for (const auto& redir : command.redirections) {
        int fd;
        if (redir.type == Redirection::Type::Input) fd = open(redir.file.c_str(), O_RDONLY);
        else {
            int flags = O_WRONLY | O_CREAT | (redir.type == Redirection::Type::Append ? O_APPEND : O_TRUNC);
            fd = open(redir.file.c_str(), flags, 0644);
        }
        if (fd < 0) {
            std::cerr << "spidershell: " << redir.file << ": " << std::strerror(errno) << '\n';
            _exit(1);
        }
        dup2(fd, redir.type == Redirection::Type::Input ? STDIN_FILENO : STDOUT_FILENO);
        close(fd);
    }
}
}

Shell::Shell() : history_(homePath("/.spidershell_history")) {
    config_.load(homePath("/.spidershellrc"));
    history_.load();
    loadPathCommands();
}

void Shell::printBanner() const {
    std::cout << "\033[1;31mSpiderShell\033[0m  v1.0.0  |  your friendly neighborhood command line\n"
              << "Type \033[1mhelp\033[0m to explore the web.\n\n";
}

int Shell::run() {
    interactive_ = isatty(STDIN_FILENO);
    if (interactive_ && config_.banner) printBanner();
    std::string line;
    while (running_) {
        jobs_.reap();
        if (interactive_) line = editor_.readLine(config_.prompt(), history_.entries(), availableCommands());
        else if (!std::getline(std::cin, line)) break;
        runCommand(line);
    }
    return 0;
}

int Shell::runCommand(const std::string& raw) {
    if (raw.find_first_not_of(" \t\r\n") == std::string::npos) return 0;
    try {
        std::string line = history_.expand(raw);
        if (line != raw && interactive_) std::cout << line << '\n';
        history_.add(line);
        auto pipeline = Parser::parse(line);
        if (pipeline.commands.empty() || pipeline.commands.front().args.empty()) return 0;
        if (pipeline.commands.size() == 1 && !pipeline.background && isBuiltin(pipeline.commands[0].args[0]) &&
            pipeline.commands[0].redirections.empty())
            return executeBuiltin(pipeline.commands[0]);
        return executePipeline(pipeline);
    } catch (const std::exception& error) {
        std::cerr << "spidershell: " << error.what() << '\n';
        return 1;
    }
}

bool Shell::isBuiltin(const std::string& name) const {
    return std::find(builtins.begin(), builtins.end(), name) != builtins.end();
}

int Shell::executeBuiltin(const Command& command, bool child) {
    const auto& args = command.args;
    const auto& name = args[0];
    if (name == "cd") {
        const char* target = args.size() > 1 ? args[1].c_str() : std::getenv("HOME");
        if (!target || chdir(target) != 0) { std::cerr << "cd: " << (target ? target : "") << ": " << std::strerror(errno) << '\n'; return 1; }
    } else if (name == "pwd") {
        std::cout << std::filesystem::current_path().string() << '\n';
    } else if (name == "exit") {
        if (!child) running_ = false;
    } else if (name == "clear") {
        std::cout << "\033[2J\033[H";
    } else if (name == "history") {
        history_.print();
    } else if (name == "jobs") {
        jobs_.reap();
        jobs_.print();
    } else if (name == "theme") {
        if (args.size() < 2) std::cout << "Current theme: " << config_.theme.name << "\nAvailable: miles classic gwen 2099\n";
        else config_.setTheme(args[1]);
    } else if (name == "help") {
        std::cout << "SpiderShell built-ins\n"
                  << "  cd [dir]       change directory       pwd             print directory\n"
                  << "  history        command history       jobs            background jobs\n"
                  << "  theme [name]   switch visual theme   clear           clear screen\n"
                  << "  spidey         subtle ASCII art      webhead         a timely quote\n"
                  << "  multiverse     project information   exit            leave the shell\n"
                  << "\nSupports quotes, escapes, < > >>, chained pipes, &, !!, !N, and Tab completion.\n";
    } else if (name == "spidey") {
        std::cout << "       /\\  /\\\n"
                  << "      /  \\/  \\\n"
                  << "     |  /\\  |\n"
                  << "      \\____/\n"
                  << "   friendly neighborhood CLI\n";
    } else if (name == "webhead") {
        static const char* quotes[] = {
            "Anyone can wear the mask.",
            "It's a leap of faith.",
            "With great power comes great responsibility.",
            "No matter how buried it gets, the past is always there."
        };
        std::cout << quotes[history_.entries().size() % 4] << '\n';
    } else if (name == "multiverse") {
        std::cout << "SpiderShell v1.0.0\n"
                  << "A C++17 POSIX shell inspired by the Spider-Verse.\n"
                  << "Theme: " << config_.theme.name << "\n"
                  << "Built with standard C++ and POSIX APIs.\n";
    } else if (name == "leap") {
        std::cout << "It's a leap of faith.\n";
    } else if (name == "thwip") {
        std::cout << "Connected to the web.\n";
    }
    return 0;
}

int Shell::executePipeline(const Pipeline& pipeline) {
    std::vector<pid_t> pids;
    int previousRead = -1;
    for (std::size_t i = 0; i < pipeline.commands.size(); ++i) {
        int pipefd[2] = {-1, -1};
        if (i + 1 < pipeline.commands.size() && pipe(pipefd) < 0) {
            std::cerr << "spidershell: pipe: " << std::strerror(errno) << '\n';
            return 1;
        }
        pid_t pid = fork();
        if (pid < 0) {
            std::cerr << "spidershell: fork: " << std::strerror(errno) << '\n';
            return 1;
        }
        if (pid == 0) {
            if (previousRead != -1) dup2(previousRead, STDIN_FILENO);
            if (pipefd[1] != -1) dup2(pipefd[1], STDOUT_FILENO);
            if (previousRead != -1) close(previousRead);
            if (pipefd[0] != -1) close(pipefd[0]);
            if (pipefd[1] != -1) close(pipefd[1]);
            applyRedirections(pipeline.commands[i]);
            if (isBuiltin(pipeline.commands[i].args[0])) {
                int result = executeBuiltin(pipeline.commands[i], true);
                std::cout.flush();
                std::cerr.flush();
                _exit(result);
            }
            std::vector<char*> argv;
            for (const auto& arg : pipeline.commands[i].args) argv.push_back(const_cast<char*>(arg.c_str()));
            argv.push_back(nullptr);
            execvp(argv[0], argv.data());
            std::cerr << "spidershell: " << argv[0] << ": command not found\n";
            _exit(127);
        }
        pids.push_back(pid);
        if (previousRead != -1) close(previousRead);
        if (pipefd[1] != -1) close(pipefd[1]);
        previousRead = pipefd[0];
    }
    if (pipeline.background) {
        jobs_.add(std::move(pids), pipeline.source);
        return 0;
    }
    int status = 0;
    for (pid_t pid : pids) waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}

void Shell::loadPathCommands() {
    std::set<std::string> found;
    const char* path = std::getenv("PATH");
    std::stringstream stream(path ? path : "");
    std::string directory;
    while (std::getline(stream, directory, ':')) {
        std::error_code error;
        for (const auto& entry : std::filesystem::directory_iterator(directory, error)) {
            if (!error && access(entry.path().c_str(), X_OK) == 0) found.insert(entry.path().filename().string());
        }
    }
    pathCommands_ = {found.begin(), found.end()};
}

std::vector<std::string> Shell::availableCommands() const {
    auto result = pathCommands_;
    result.insert(result.end(), builtins.begin(), builtins.end());
    return result;
}

}  // namespace spider
