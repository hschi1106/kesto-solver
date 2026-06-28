#include "replay.hpp"

#include "transition.hpp"

#include <stdexcept>

namespace kesto {

ReplayResult replay_path(const Puzzle& puzzle, std::string_view path) {
    ReplayResult result;
    result.valid = true;
    result.final_state = puzzle.start;

    for (char move : path) {
        try {
            const Direction dir = direction_from_char(move);
            result.final_state = move_state(result.final_state, dir, puzzle);
            ++result.steps;
        } catch (const std::invalid_argument&) {
            result.valid = false;
            result.error = "path contains a character other than U, D, L, R";
            return result;
        }
    }

    return result;
}

}  // namespace kesto
