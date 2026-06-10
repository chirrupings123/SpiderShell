#pragma once

#include "types.hpp"

#include <string>
#include <vector>

namespace spider {

class Parser {
public:
    static Pipeline parse(const std::string& input);
    static std::vector<std::string> tokenize(const std::string& input);
};

}  // namespace spider
