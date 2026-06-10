#include "history.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace spider {

History::History(std::string path, std::size_t limit) : path_(std::move(path)), limit_(limit) {}

void History::load() {
    std::ifstream file(path_);
    std::string line;
    while (std::getline(file, line)) if (!line.empty()) entries_.push_back(line);
    if (entries_.size() > limit_) entries_.erase(entries_.begin(), entries_.end() - limit_);
}

void History::save() const {
    std::ofstream file(path_, std::ios::trunc);
    for (const auto& entry : entries_) file << entry << '\n';
}

void History::add(const std::string& command) {
    if (command.empty() || (!entries_.empty() && entries_.back() == command)) return;
    entries_.push_back(command);
    if (entries_.size() > limit_) entries_.erase(entries_.begin());
    save();
}

const std::vector<std::string>& History::entries() const { return entries_; }

std::string History::expand(const std::string& input) const {
    if (input == "!!") {
        if (entries_.empty()) throw std::runtime_error("history is empty");
        return entries_.back();
    }
    if (input.size() > 1 && input[0] == '!') {
        std::size_t pos = 0;
        int index;
        try { index = std::stoi(input.substr(1), &pos); }
        catch (...) { return input; }
        if (pos != input.size() - 1 || index < 1 || static_cast<std::size_t>(index) > entries_.size())
            throw std::runtime_error("history event not found");
        return entries_[index - 1];
    }
    return input;
}

void History::print() const {
    for (std::size_t i = 0; i < entries_.size(); ++i) std::cout << "  " << i + 1 << "  " << entries_[i] << '\n';
}

}  // namespace spider
