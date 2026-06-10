#include "config.hpp"

#include <cstdlib>
#include <fstream>
#include <limits.h>
#include <sstream>
#include <unistd.h>
#include <unordered_map>

namespace spider {
namespace {
constexpr const char* RESET = "\033[0m";
std::string trim(std::string value) {
    auto first = value.find_first_not_of(" \t\r\n");
    auto last = value.find_last_not_of(" \t\r\n");
    return first == std::string::npos ? "" : value.substr(first, last - first + 1);
}
void replaceAll(std::string& text, const std::string& from, const std::string& to) {
    for (std::size_t pos = 0; (pos = text.find(from, pos)) != std::string::npos; pos += to.size())
        text.replace(pos, from.size(), to);
}
}

void Config::setTheme(const std::string& name) {
    static const std::unordered_map<std::string, Theme> themes = {
        {"miles", {"miles", "🕷️", "miles", "\033[1;31m", "\033[90m"}},
        {"classic", {"classic", "🕸️", "spider", "\033[1;31m", "\033[34m"}},
        {"gwen", {"gwen", "🕸️", "gwen", "\033[1;35m", "\033[36m"}},
        {"2099", {"2099", "⚡", "2099", "\033[1;34m", "\033[31m"}}
    };
    auto it = themes.find(name);
    theme = it == themes.end() ? themes.at("miles") : it->second;
}

void Config::load(const std::string& path) {
    setTheme("miles");
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        auto equal = line.find('=');
        if (equal == std::string::npos) continue;
        auto key = trim(line.substr(0, equal));
        auto value = trim(line.substr(equal + 1));
        if (key == "theme") setTheme(value);
        else if (key == "banner") banner = value != "false" && value != "off" && value != "0";
        else if (key == "color") color = value != "false" && value != "off" && value != "0";
        else if (key == "prompt") promptTemplate = value;
    }
}

std::string Config::prompt() const {
    char cwd[PATH_MAX];
    std::string path = getcwd(cwd, sizeof(cwd)) ? cwd : "?";
    if (const char* home = std::getenv("HOME"); home && path.rfind(home, 0) == 0) path.replace(0, std::string(home).size(), "~");
    std::string result = promptTemplate;
    replaceAll(result, "{icon}", theme.icon);
    replaceAll(result, "{identity}", theme.identity);
    replaceAll(result, "{cwd}", path);
    if (color) return theme.primary + result + RESET;
    return result;
}

}  // namespace spider
