#pragma once
#include "tracker.hpp"
#include <filesystem>
#include <map>
#include <string_view>

namespace linetrack {
struct Pair {
    std::string id;
    bool checked;
    std::filesystem::path before, after;
    std::map<int, int> labels;
};
std::vector<Pair> load(const std::filesystem::path& folder);
std::vector<std::string> read_lines(const std::filesystem::path& file);
void validate(const Mapping& mapping, std::size_t old_size, std::size_t new_size);
std::string_view outcome(int expected, int predicted);
} // namespace linetrack
