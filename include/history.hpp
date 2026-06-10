#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace spider {

class History {
public:
    explicit History(std::string path, std::size_t limit = 1000);
    void load();
    void add(const std::string& command);
    const std::vector<std::string>& entries() const;
    std::string expand(const std::string& input) const;
    void print() const;

private:
    void save() const;
    std::string path_;
    std::size_t limit_;
    std::vector<std::string> entries_;
};

}  // namespace spider
