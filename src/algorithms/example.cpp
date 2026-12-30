#include "linetrack/tracker.hpp"
#include <string_view>
#include <unordered_map>

namespace linetrack {
// Smoke test only. Repeated text is ambiguous, absent text counts as deleted.
Mapping example(Lines before, Lines after) {
    std::unordered_map<std::string_view, int> lookup;
    for (std::size_t j = 0; j < after.size(); ++j) {
        auto [it, inserted] = lookup.emplace(after[j], static_cast<int>(j + 1));
        if (!inserted) it->second = abstain;
    }
    Mapping result;
    result.reserve(before.size());
    for (const auto& line : before) {
        auto it = lookup.find(line);
        result.push_back(it == lookup.end() ? deleted : it->second);
    }
    return result;
}

// Second control for exercising paired scoring before either tracker is ready.
Mapping position(Lines before, Lines after) {
    Mapping result(before.size(), deleted);
    for (std::size_t i = 0; i < before.size() && i < after.size(); ++i)
        result[i] = static_cast<int>(i + 1);
    return result;
}
} // namespace linetrack
