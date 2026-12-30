#include "linetrack/benchmark.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace linetrack {
std::vector<std::string> read_lines(const std::filesystem::path& file) {
    std::ifstream input(file, std::ios::binary);
    if (!input) throw std::runtime_error("Cannot open " + file.string());
    std::vector<std::string> lines;
    for (std::string line; std::getline(input, line);) {
        if (line.ends_with('\r')) line.pop_back();
        lines.push_back(std::move(line));
    }
    if (input.bad()) throw std::runtime_error("Read error in " + file.string());
    return lines;
}

std::vector<Pair> load(const std::filesystem::path& folder) {
    const auto rows = read_lines(folder / "labels.tsv");
    if (rows.empty() || rows.front() != "pair\tchecked\told_file\tnew_file\tsource\ttarget")
        throw std::runtime_error("Invalid labels.tsv header");
    std::map<std::string, Pair> pairs;
    for (std::size_t k = 1; k < rows.size(); ++k) {
        std::istringstream row(rows[k]);
        std::string id, old_file, new_file, extra;
        int checked, i, j;
        if (!(row >> id >> checked >> old_file >> new_file >> i >> j) || row >> extra ||
            (checked != 0 && checked != 1) || i < 1 || (j < 1 && j != deleted))
            throw std::runtime_error("Invalid label row " + std::to_string(k + 1));
        auto [it, inserted] = pairs.try_emplace(id, Pair{id, checked == 1,
            folder / old_file, folder / new_file, {}});
        auto& p = it->second;
        if (p.checked != (checked == 1) || p.before != folder / old_file ||
            p.after != folder / new_file || !p.labels.emplace(i, j).second)
            throw std::runtime_error("Conflicting pair or repeated source in " + id);
    }
    std::vector<Pair> result;
    for (auto& [id, pair] : pairs) result.push_back(std::move(pair));
    return result;
}

void validate(const Mapping& mapping, std::size_t old_size, std::size_t new_size) {
    if (mapping.size() != old_size) throw std::invalid_argument("Expected one entry per old line");
    for (int j : mapping)
        if (j < deleted || (j > 0 && static_cast<std::size_t>(j) > new_size))
            throw std::out_of_range("Invalid prediction " + std::to_string(j));
}

std::string_view outcome(int expected, int predicted) {
    if (predicted == abstain) return "abstain";
    if (predicted == expected) return "correct";
    if (predicted == deleted) return "eliminate";
    if (expected == deleted) return "spurious";
    return "change";
}
} // namespace linetrack
