#pragma once

#include <string>

namespace spider {

struct Theme {
    std::string name;
    std::string icon;
    std::string identity;
    std::string primary;
    std::string secondary;
};

class Config {
public:
    void load(const std::string& path);
    void setTheme(const std::string& name);
    std::string prompt() const;

    Theme theme;
    bool banner = true;
    bool color = true;
    std::string promptTemplate = "{icon} {identity}@SpiderShell {cwd} > ";
};

}  // namespace spider
