#include "pruning.hpp"

#include <queue>
#include <vector>

namespace kesto {

bool wall_component_feasible(const Puzzle& puzzle) {
    std::vector<bool> seen(puzzle.cell_count(), false);

    for (int start = 0; start < puzzle.cell_count(); ++start) {
        if (seen[start] || contains_cell(puzzle.walls, start)) {
            continue;
        }

        int block_count = 0;
        int target_count = 0;
        std::queue<int> q;
        q.push(start);
        seen[start] = true;

        while (!q.empty()) {
            const int id = q.front();
            q.pop();

            if (contains_cell(puzzle.start, id)) {
                ++block_count;
            }
            if (contains_cell(puzzle.targets, id)) {
                ++target_count;
            }

            for (Direction dir : kDirections) {
                const int next = destination_id(puzzle, id, dir);
                if (next < 0 || seen[next] || contains_cell(puzzle.walls, next)) {
                    continue;
                }
                seen[next] = true;
                q.push(next);
            }
        }

        if (block_count != target_count) {
            return false;
        }
    }

    return true;
}

}  // namespace kesto
