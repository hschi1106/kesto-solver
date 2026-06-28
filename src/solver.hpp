#pragma once

#include "board.hpp"
#include "heuristic.hpp"

#include <cstdint>
#include <string>
#include <unordered_map>

namespace kesto {

struct SearchStats {
    uint64_t expanded_nodes = 0;
    uint64_t generated_nodes = 0;
    uint64_t duplicate_nodes = 0;
    double elapsed_ms = 0.0;
};

struct SolveResult {
    bool solved = false;
    std::string path;
    SearchStats stats;
    HeuristicMode heuristic_mode = HeuristicMode::Zero;
};

struct Parent {
    State prev;
    char move = '\0';
};

std::string reconstruct_path(const State& start,
                             const State& goal,
                             const std::unordered_map<State, Parent>& parents);

SolveResult solve_bfs(const Puzzle& puzzle, bool prune);
SolveResult solve_astar(const Puzzle& puzzle, bool prune, HeuristicMode mode);

}  // namespace kesto
