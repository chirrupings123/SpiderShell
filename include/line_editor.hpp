#pragma once

#include <string>
#include <vector>

namespace spider {

class LineEditor {
public:
    std::string readLine(const std::string& prompt,
                         const std::vector<std::string>& history,
                         const std::vector<std::string>& commands);

private:
    static std::vector<std::string> completions(const std::string& line,
                                                 const std::vector<std::string>& commands);
};

}  // namespace spider
