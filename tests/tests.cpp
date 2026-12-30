#include "linetrack/benchmark.hpp"
#include <stdexcept>
using namespace linetrack;

void check(bool ok) {
    if (!ok) throw std::runtime_error("Contract check failed");
}

int main() {
    check(outcome(1, 1) == "correct");
    check(outcome(-1, -1) == "correct");
    check(outcome(2, 1) == "change");
    check(outcome(2, deleted) == "eliminate");
    check(outcome(deleted, 2) == "spurious");
    check(outcome(deleted, abstain) == "abstain");
    validate({1, 1, abstain, deleted}, 4, 1);
    for (const Mapping& bad : std::vector<Mapping>{{}, {-2}, {2}}) {
        bool rejected = false;
        try { validate(bad, 1, 1); }
        catch (const std::logic_error&) { rejected = true; }
        check(rejected);
    }
    std::vector<std::string> a{"x", "y", "z"}, b{"y", "x", "y"};
    check(example(a, b) == Mapping({2, abstain, deleted}));
    check(position(a, {}) == Mapping(3, deleted));
    check(example({}, b).empty());
}
