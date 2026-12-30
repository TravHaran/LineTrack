#pragma once
#include <span>
#include <string>
#include <vector>

namespace linetrack {
using Lines = std::span<const std::string>;
using Mapping = std::vector<int>; // result[i] describes old line i + 1
inline constexpr int deleted = -1;
inline constexpr int abstain = 0;
using Tracker = Mapping (*)(Lines, Lines);

Mapping example(Lines before, Lines after);
Mapping position(Lines before, Lines after);
Mapping lhdiff(Lines before, Lines after);
Mapping candidate(Lines before, Lines after);
} // namespace linetrack
