#include "heuristic.hpp"

#include <algorithm>
#include <limits>
#include <queue>
#include <stdexcept>

namespace kesto {

std::optional<HeuristicMode> parse_heuristic_mode(std::string_view text) {
    if (text == "zero") {
        return HeuristicMode::Zero;
    }
    if (text == "nearest") {
        return HeuristicMode::Nearest;
    }
    if (text == "max_matching") {
        return HeuristicMode::MaxMatching;
    }
    if (text == "sum_matching") {
        return HeuristicMode::SumMatching;
    }
    if (text == "combined") {
        return HeuristicMode::Combined;
    }
    if (text == "auto") {
        return HeuristicMode::Auto;
    }
    return std::nullopt;
}

std::string heuristic_mode_name(HeuristicMode mode) {
    switch (mode) {
        case HeuristicMode::Zero:
            return "zero";
        case HeuristicMode::Nearest:
            return "nearest";
        case HeuristicMode::MaxMatching:
            return "max_matching";
        case HeuristicMode::SumMatching:
            return "sum_matching";
        case HeuristicMode::Combined:
            return "combined";
        case HeuristicMode::Auto:
            return "auto";
    }
    return "unknown";
}

Heuristic::Heuristic(const Puzzle& puzzle, HeuristicMode mode)
    : puzzle_(puzzle), targets_(set_bits(puzzle.targets)) {
    target_dist_.reserve(targets_.size());
    for (int target : targets_) {
        target_dist_.push_back(bfs_from_target(target));
    }

    nearest_dist_.assign(puzzle_.cell_count(), INF);
    for (int id = 0; id < puzzle_.cell_count(); ++id) {
        for (const auto& dist : target_dist_) {
            nearest_dist_[id] = std::min(nearest_dist_[id], dist[id]);
        }
    }

    mode_ = (mode == HeuristicMode::Auto) ? select_auto_mode() : mode;
}

int Heuristic::evaluate(State state) {
    if (mode_ == HeuristicMode::Zero) {
        return 0;
    }
    const auto found = cache_.find(state);
    if (found != cache_.end()) {
        return found->second;
    }

    const int value = compute(state);
    cache_.emplace(state, value);
    return value;
}

HeuristicMode Heuristic::selected_mode() const {
    return mode_;
}

HeuristicMode Heuristic::select_auto_mode() const {
    // The bundled benchmark suite currently favors nearest end-to-end.
    return HeuristicMode::Nearest;
}

std::vector<int> Heuristic::bfs_from_target(int target_id) const {
    std::vector<int> dist(puzzle_.cell_count(), INF);
    std::queue<int> q;
    dist[target_id] = 0;
    q.push(target_id);

    while (!q.empty()) {
        const int id = q.front();
        q.pop();
        for (Direction dir : kDirections) {
            const int next = destination_id(puzzle_, id, dir);
            if (next < 0 || contains_cell(puzzle_.walls, next)) {
                continue;
            }
            if (dist[next] != INF) {
                continue;
            }
            dist[next] = dist[id] + 1;
            q.push(next);
        }
    }

    return dist;
}

int Heuristic::compute(State state) const {
    switch (mode_) {
        case HeuristicMode::Zero:
            return 0;
        case HeuristicMode::Nearest:
            return compute_nearest(state);
        case HeuristicMode::MaxMatching:
            return compute_max_matching(state);
        case HeuristicMode::SumMatching:
            return compute_sum_matching(state);
        case HeuristicMode::Combined: {
            const int nearest = compute_nearest(state);
            const int max_matching = compute_max_matching(state);
            const int sum_matching = compute_sum_matching(state);
            if (nearest >= INF || max_matching >= INF || sum_matching >= INF) {
                return INF;
            }
            return std::max({nearest, max_matching, sum_matching});
        }
        case HeuristicMode::Auto:
            throw std::logic_error("auto heuristic should be resolved in constructor");
    }
    return INF;
}

int Heuristic::compute_nearest(State state) const {
    int answer = 0;
    for (int block : set_bits(state)) {
        const int dist = nearest_dist_[block];
        if (dist >= INF) {
            return INF;
        }
        answer = std::max(answer, dist);
    }
    return answer;
}

int Heuristic::compute_max_matching(State state) const {
    const std::vector<int> blocks = set_bits(state);
    const int n = static_cast<int>(blocks.size());
    if (n != static_cast<int>(targets_.size())) {
        return INF;
    }
    if (n == 0) {
        return 0;
    }

    int max_finite = 0;
    for (int i = 0; i < n; ++i) {
        bool has_target = false;
        for (int j = 0; j < n; ++j) {
            const int dist = target_dist_[j][blocks[i]];
            if (dist < INF) {
                has_target = true;
                max_finite = std::max(max_finite, dist);
            }
        }
        if (!has_target) {
            return INF;
        }
    }

    auto can_match = [&](int threshold) {
        std::vector<int> match_target(n, -1);

        auto dfs = [&](auto&& self, int block_index, std::vector<char>& seen) -> bool {
            for (int target_index = 0; target_index < n; ++target_index) {
                if (seen[target_index]) {
                    continue;
                }
                const int dist = target_dist_[target_index][blocks[block_index]];
                if (dist > threshold) {
                    continue;
                }
                seen[target_index] = 1;
                if (match_target[target_index] == -1 ||
                    self(self, match_target[target_index], seen)) {
                    match_target[target_index] = block_index;
                    return true;
                }
            }
            return false;
        };

        for (int i = 0; i < n; ++i) {
            std::vector<char> seen(n, 0);
            if (!dfs(dfs, i, seen)) {
                return false;
            }
        }
        return true;
    };

    for (int threshold = 0; threshold <= max_finite; ++threshold) {
        if (can_match(threshold)) {
            return threshold;
        }
    }

    return INF;
}

int Heuristic::compute_sum_matching(State state) const {
    const std::vector<int> blocks = set_bits(state);
    const int n = static_cast<int>(blocks.size());
    if (n != static_cast<int>(targets_.size())) {
        return INF;
    }
    if (n == 0) {
        return 0;
    }

    constexpr long long kBig = 1'000'000;
    constexpr long long kHungarianInf = 1'000'000'000;
    std::vector<std::vector<long long>> cost(n + 1, std::vector<long long>(n + 1, kBig));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            const int dist = target_dist_[j - 1][blocks[i - 1]];
            cost[i][j] = dist >= INF ? kBig : dist;
        }
    }

    std::vector<long long> u(n + 1), v(n + 1), minv(n + 1);
    std::vector<int> p(n + 1), way(n + 1);

    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        std::fill(minv.begin(), minv.end(), kHungarianInf);
        std::vector<char> used(n + 1, 0);
        do {
            used[j0] = 1;
            const int i0 = p[j0];
            long long delta = kHungarianInf;
            int j1 = 0;
            for (int j = 1; j <= n; ++j) {
                if (used[j]) {
                    continue;
                }
                const long long cur = cost[i0][j] - u[i0] - v[j];
                if (cur < minv[j]) {
                    minv[j] = cur;
                    way[j] = j0;
                }
                if (minv[j] < delta) {
                    delta = minv[j];
                    j1 = j;
                }
            }
            for (int j = 0; j <= n; ++j) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);

        do {
            const int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }

    const long long assignment_sum = -v[0];
    if (assignment_sum >= kBig / 2) {
        return INF;
    }
    return static_cast<int>((assignment_sum + n - 1) / n);
}

}  // namespace kesto
