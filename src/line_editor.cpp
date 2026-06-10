#include "line_editor.hpp"

#include <dirent.h>
#include <termios.h>
#include <unistd.h>

#include <algorithm>
#include <iostream>
#include <set>

namespace spider {
namespace {
class RawMode {
public:
    RawMode() {
        tcgetattr(STDIN_FILENO, &old_);
        auto raw = old_;
        raw.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
        raw.c_cc[VMIN] = 1;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    }
    ~RawMode() { tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_); }
private:
    termios old_{};
};
void redraw(const std::string& prompt, const std::string& line) {
    std::cout << "\r\033[2K" << prompt << line << std::flush;
}
}

std::vector<std::string> LineEditor::completions(const std::string& line,
                                                  const std::vector<std::string>& commands) {
    auto split = line.find_last_of(" \t");
    std::string prefix = split == std::string::npos ? line : line.substr(split + 1);
    std::set<std::string> result;
    if (split == std::string::npos) {
        for (const auto& command : commands) if (command.rfind(prefix, 0) == 0) result.insert(command);
    } else {
        std::string dir = ".";
        std::string base = prefix;
        auto slash = prefix.find_last_of('/');
        if (slash != std::string::npos) {
            dir = prefix.substr(0, slash);
            if (dir.empty()) dir = "/";
            base = prefix.substr(slash + 1);
        }
        if (DIR* handle = opendir(dir.c_str())) {
            while (auto* entry = readdir(handle)) {
                std::string name = entry->d_name;
                if (name.rfind(base, 0) == 0) result.insert((slash == std::string::npos ? "" : prefix.substr(0, slash + 1)) + name);
            }
            closedir(handle);
        }
    }
    return {result.begin(), result.end()};
}

std::string LineEditor::readLine(const std::string& prompt,
                                 const std::vector<std::string>& history,
                                 const std::vector<std::string>& commands) {
    RawMode raw;
    std::string line;
    std::size_t historyIndex = history.size();
    std::cout << prompt << std::flush;
    char c;
    while (read(STDIN_FILENO, &c, 1) == 1) {
        if (c == '\n' || c == '\r') {
            std::cout << '\n';
            return line;
        }
        if (c == 4 && line.empty()) {
            std::cout << '\n';
            return "exit";
        }
        if (c == 127 || c == 8) {
            if (!line.empty()) line.pop_back();
            redraw(prompt, line);
        } else if (c == '\t') {
            auto matches = completions(line, commands);
            auto split = line.find_last_of(" \t");
            std::size_t start = split == std::string::npos ? 0 : split + 1;
            if (matches.size() == 1) {
                line.replace(start, std::string::npos, matches.front());
                redraw(prompt, line);
            } else if (!matches.empty()) {
                std::cout << '\n';
                for (const auto& match : matches) std::cout << match << "  ";
                std::cout << '\n';
                redraw(prompt, line);
            }
        } else if (c == 27) {
            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) != 1 || read(STDIN_FILENO, &seq[1], 1) != 1) continue;
            if (seq[0] == '[' && seq[1] == 'A' && historyIndex > 0) line = history[--historyIndex];
            else if (seq[0] == '[' && seq[1] == 'B') {
                if (historyIndex + 1 < history.size()) line = history[++historyIndex];
                else { historyIndex = history.size(); line.clear(); }
            }
            redraw(prompt, line);
        } else if (c >= 32) {
            line += c;
            std::cout << c << std::flush;
        }
    }
    return "exit";
}

}  // namespace spider
