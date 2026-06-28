#pragma once

#include "board.hpp"

#include <array>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace kesto {

enum class HeuristicMode {
    Zero,
    Nearest,
    MaxMatching,
    SumMatching,
    Combined,
    Auto,
};

std::optional<HeuristicMode> parse_heuristic_mode(std::string_view text);
std::string heuristic_mode_name(HeuristicMode mode);

class Heuristic {
public:
    static constexpr int INF = 1'000'000'000;

    Heuristic(const Puzzle& puzzle, HeuristicMode mode);

    int evaluate(State state);
    HeuristicMode selected_mode() const;

private:
    Puzzle puzzle_;
    HeuristicMode mode_ = HeuristicMode::Zero;
    std::vector<int> targets_;
    std::vector<std::array<int, kCellCount>> target_dist_;
    std::array<int, kCellCount> nearest_dist_{};
    std::unordered_map<State, int> cache_;

    HeuristicMode select_auto_mode() const;
    std::array<int, kCellCount> bfs_from_target(int target_id) const;

    int compute(State state) const;
    int compute_nearest(State state) const;
    int compute_max_matching(State state) const;
    int compute_sum_matching(State state) const;
};

}  // namespace kesto
