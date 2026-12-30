#include "linetrack/tracker.hpp"
#include <stdexcept>

namespace linetrack {
Mapping candidate([[maybe_unused]] Lines before, [[maybe_unused]] Lines after) {
    // TODO: Replace the exception with your implementation.
    // Mapping result(before.size(), abstain);
    // result[i] = j + 1;  // old index i maps to new index j
    // return result;
    throw std::logic_error("Implement src/algorithms/candidate.cpp first");
}
} // namespace linetrack
