#include "transition.hpp"

namespace kesto {

namespace {

void apply_cell(State state,
                Direction dir,
                const Puzzle& puzzle,
                int id,
                State& moved_from,
                State& result) {
    const Board bit = cell_bit_id(id);
    if ((state & bit) == 0) {
        return;
    }

    const int dest = destination_id(id, dir);
    bool can_move = false;
    if (dest >= 0) {
        const Board dest_bit = cell_bit_id(dest);
        if ((puzzle.walls & dest_bit) == 0) {
            if ((state & dest_bit) == 0) {
                can_move = true;
            } else if ((moved_from & dest_bit) != 0) {
                can_move = true;
            }
        }
    }

    if (can_move) {
        moved_from |= bit;
        result |= cell_bit_id(dest);
    } else {
        result |= bit;
    }
}

}  // namespace

State move_state(State state, Direction dir, const Puzzle& puzzle) {
    State moved_from = 0;
    State result = 0;

    switch (dir) {
        case Direction::Up:
            for (int row = 0; row < kBoardSize; ++row) {
                for (int col = 0; col < kBoardSize; ++col) {
                    apply_cell(state, dir, puzzle, cell_id(row, col), moved_from, result);
                }
            }
            break;
        case Direction::Down:
            for (int row = kBoardSize - 1; row >= 0; --row) {
                for (int col = 0; col < kBoardSize; ++col) {
                    apply_cell(state, dir, puzzle, cell_id(row, col), moved_from, result);
                }
            }
            break;
        case Direction::Left:
            for (int col = 0; col < kBoardSize; ++col) {
                for (int row = 0; row < kBoardSize; ++row) {
                    apply_cell(state, dir, puzzle, cell_id(row, col), moved_from, result);
                }
            }
            break;
        case Direction::Right:
            for (int col = kBoardSize - 1; col >= 0; --col) {
                for (int row = 0; row < kBoardSize; ++row) {
                    apply_cell(state, dir, puzzle, cell_id(row, col), moved_from, result);
                }
            }
            break;
    }

    return result;
}

}  // namespace kesto
