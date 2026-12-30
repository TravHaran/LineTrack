#include "linetrack/benchmark.hpp"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <sstream>

namespace fs = std::filesystem;
using namespace linetrack;

namespace {
const std::map<std::string, Tracker> trackers{
    {"example", example}, {"position", position}, {"lhdiff", lhdiff}, {"candidate", candidate}
};

struct Stats {
    std::map<std::string_view, int> counts;
    int wins = 0, losses = 0;
    double milliseconds = 0;
};

void usage() {
    std::cout << "linetrack [example|position|lhdiff|candidate ...] [--data DIR] [--all] "
                 "[--pair ID] [--out DIR]\n"
                 "Defaults: example, data/sample, checked pairs, runs/latest\n";
}
} // namespace

int main(int argc, char** argv) try {
    fs::path data = "data/sample", output = "runs/latest";
    bool all = false;
    std::string filter;
    std::vector<std::string> methods;
    std::map<std::string, Stats> stats;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--help") { usage(); return 0; }
        if (arg == "--all") all = true;
        else if (arg == "--data" || arg == "--out" || arg == "--pair") {
            if (++i == argc) throw std::invalid_argument("Missing value for " + arg);
            if (arg == "--data") data = argv[i];
            else if (arg == "--out") output = argv[i];
            else filter = argv[i];
        } else {
            if (!trackers.contains(arg) || !stats.try_emplace(arg).second)
                throw std::invalid_argument("Unknown or repeated tracker " + arg);
            methods.push_back(arg);
        }
    }
    if (methods.empty()) methods.push_back("example");
    std::ostringstream details, times, summary;
    details << "pair,checked,source,expected";
    for (const auto& name : methods) details << ',' << name << ',' << name << "_outcome";
    details << '\n';
    times << "pair,tracker,ms\n";
    int pairs = 0, labels = 0;
    for (const auto& pair : load(data)) {
        if ((!all && !pair.checked) || (!filter.empty() && filter != pair.id)) continue;
        const auto before = read_lines(pair.before);
        const auto after = read_lines(pair.after);
        ++pairs;
        std::vector<Mapping> results;
        for (const auto& name : methods) {
            const auto track = trackers.at(name);
            const auto start = std::chrono::steady_clock::now();
            auto prediction = track(before, after);
            const auto elapsed = std::chrono::steady_clock::now() - start;
            const double ms = std::chrono::duration<double, std::milli>(elapsed).count();
            validate(prediction, before.size(), after.size());
            stats[name].milliseconds += ms;
            times << pair.id << ',' << name << ',' << ms << '\n';
            results.push_back(std::move(prediction));
        }
        for (auto [source, expected] : pair.labels) {
            if (static_cast<std::size_t>(source) > before.size() ||
                (expected > 0 && static_cast<std::size_t>(expected) > after.size()))
                throw std::out_of_range("Invalid gold label in " + pair.id);
            ++labels;
            details << pair.id << ',' << pair.checked << ',' << source << ',' << expected;
            const auto index = static_cast<std::size_t>(source - 1);
            const bool reference_correct = results.front()[index] == expected;
            for (std::size_t k = 0; k < methods.size(); ++k) {
                const int predicted = results[k][index];
                const auto status = outcome(expected, predicted);
                auto& s = stats[methods[k]];
                ++s.counts[status];
                s.wins += !reference_correct && predicted == expected;
                s.losses += reference_correct && predicted != expected;
                details << ',' << predicted << ',' << status;
            }
            details << '\n';
        }
    }
    if (!labels) throw std::invalid_argument("No matching labels. Check --pair or --all.");
    std::cout << pairs << (pairs == 1 ? " pair, " : " pairs, ") << labels << " labels. Reference: " << methods.front() << '\n';
    summary << "tracker,labels,accuracy_pct,correct,change,spurious,eliminate,abstain,wins,losses,total_ms\n";
    for (const auto& name : methods) {
        auto& s = stats[name];
        const double pct = 100.0 * s.counts["correct"] / labels;
        summary << name << ',' << labels << ',' << pct;
        for (auto category : {"correct", "change", "spurious", "eliminate", "abstain"})
            summary << ',' << s.counts[category];
        summary << ',' << s.wins << ',' << s.losses << ',' << s.milliseconds << '\n';
        std::cout << std::fixed << std::setprecision(2) << name << "  " << s.counts["correct"]
                  << '/' << labels << " (" << pct << "%)  wins " << s.wins << "  losses "
                  << s.losses << "  " << s.milliseconds << " ms\n";
    }
    fs::create_directories(output);
    auto save = [&](const char* name, const std::ostringstream& content) {
        std::ofstream file(output / name);
        file.exceptions(std::ios::badbit | std::ios::failbit);
        file << content.str();
        file.close();
    };
    save("summary.csv", summary);
    save("lines.csv", details);
    save("times.csv", times);
    std::cout << "Reports in " << output << '\n';
} catch (const std::exception& e) {
    std::cerr << "linetrack: " << e.what() << '\n';
    return 1;
}
