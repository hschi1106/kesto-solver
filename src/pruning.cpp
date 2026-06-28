#include "pruning.hpp"

#include <array>
#include <queue>

namespace kesto {

bool wall_component_feasible(const Puzzle& puzzle) {
    std::array<bool, kCellCount> seen{};

    for (int start = 0; start < kCellCount; ++start) {
        const Board start_bit = cell_bit_id(start);
        if (seen[start] || (puzzle.walls & start_bit) != 0) {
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

            const Board bit = cell_bit_id(id);
            if ((puzzle.start & bit) != 0) {
                ++block_count;
            }
            if ((puzzle.targets & bit) != 0) {
                ++target_count;
            }

            for (Direction dir : kDirections) {
                const int next = destination_id(id, dir);
                if (next < 0 || seen[next] || (puzzle.walls & cell_bit_id(next)) != 0) {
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
