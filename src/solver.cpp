#include "solver.hpp"

#include "pruning.hpp"
#include "transition.hpp"

#include <algorithm>
#include <chrono>
#include <queue>
#include <unordered_map>

namespace kesto {

namespace {

using Clock = std::chrono::steady_clock;

double elapsed_ms_since(Clock::time_point start) {
    const auto elapsed = Clock::now() - start;
    return std::chrono::duration<double, std::milli>(elapsed).count();
}

}  // namespace

std::string reconstruct_path(const State& start,
                             const State& goal,
                             const std::unordered_map<State, Parent>& parents) {
    std::string path;
    State current = goal;
    while (current != start) {
        const Parent parent = parents.at(current);
        path.push_back(parent.move);
        current = parent.prev;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

SolveResult solve_bfs(const Puzzle& puzzle, bool prune) {
    const auto start_time = Clock::now();
    SolveResult result;
    result.heuristic_mode = HeuristicMode::Zero;

    if (prune && !wall_component_feasible(puzzle)) {
        result.stats.elapsed_ms = elapsed_ms_since(start_time);
        return result;
    }

    if (puzzle.start == puzzle.targets) {
        result.solved = true;
        result.stats.elapsed_ms = elapsed_ms_since(start_time);
        return result;
    }

    std::queue<State> queue;
    std::unordered_map<State, Parent> parents;
    parents.reserve(4096);
    parents.emplace(puzzle.start, Parent{puzzle.start, '\0'});
    queue.push(puzzle.start);

    while (!queue.empty()) {
        const State state = queue.front();
        queue.pop();
        ++result.stats.expanded_nodes;

        for (Direction dir : kDirections) {
            const State next = move_state(state, dir, puzzle);
            if (next == state) {
                continue;
            }

            ++result.stats.generated_nodes;
            if (parents.find(next) != parents.end()) {
                ++result.stats.duplicate_nodes;
                continue;
            }

            parents.emplace(next, Parent{state, direction_to_char(dir)});
            if (next == puzzle.targets) {
                result.solved = true;
                result.path = reconstruct_path(puzzle.start, next, parents);
                result.stats.elapsed_ms = elapsed_ms_since(start_time);
                return result;
            }
            queue.push(next);
        }
    }

    result.stats.elapsed_ms = elapsed_ms_since(start_time);
    return result;
}

SolveResult solve_astar(const Puzzle& puzzle, bool prune, HeuristicMode mode) {
    const auto start_time = Clock::now();
    SolveResult result;

    if (prune && !wall_component_feasible(puzzle)) {
        result.stats.elapsed_ms = elapsed_ms_since(start_time);
        return result;
    }

    Heuristic heuristic(puzzle, mode);
    result.heuristic_mode = heuristic.selected_mode();

    if (puzzle.start == puzzle.targets) {
        result.solved = true;
        result.stats.elapsed_ms = elapsed_ms_since(start_time);
        return result;
    }

    const int h0 = heuristic.evaluate(puzzle.start);
    if (h0 >= Heuristic::INF) {
        result.stats.elapsed_ms = elapsed_ms_since(start_time);
        return result;
    }

    struct Node {
        State state;
        int g = 0;
        int f = 0;
    };

    struct CompareNode {
        bool operator()(const Node& lhs, const Node& rhs) const {
            if (lhs.f != rhs.f) {
                return lhs.f > rhs.f;
            }
            return lhs.g < rhs.g;
        }
    };

    std::priority_queue<Node, std::vector<Node>, CompareNode> open;
    std::unordered_map<State, int> best_g;
    std::unordered_map<State, Parent> parents;
    best_g.reserve(4096);
    parents.reserve(4096);

    best_g.emplace(puzzle.start, 0);
    parents.emplace(puzzle.start, Parent{puzzle.start, '\0'});
    open.push(Node{puzzle.start, 0, h0});

    while (!open.empty()) {
        const Node node = open.top();
        open.pop();

        const auto current_best = best_g.find(node.state);
        if (current_best == best_g.end() || current_best->second != node.g) {
            continue;
        }

        ++result.stats.expanded_nodes;
        if (node.state == puzzle.targets) {
            result.solved = true;
            result.path = reconstruct_path(puzzle.start, node.state, parents);
            result.stats.elapsed_ms = elapsed_ms_since(start_time);
            return result;
        }

        for (Direction dir : kDirections) {
            const State next = move_state(node.state, dir, puzzle);
            if (next == node.state) {
                continue;
            }

            ++result.stats.generated_nodes;
            const int next_g = node.g + 1;
            const auto old = best_g.find(next);
            if (old != best_g.end() && next_g >= old->second) {
                ++result.stats.duplicate_nodes;
                continue;
            }

            const int h = heuristic.evaluate(next);
            if (h >= Heuristic::INF) {
                continue;
            }

            best_g[next] = next_g;
            parents[next] = Parent{node.state, direction_to_char(dir)};
            open.push(Node{next, next_g, next_g + h});
        }
    }

    result.stats.elapsed_ms = elapsed_ms_since(start_time);
    return result;
}

}  // namespace kesto
