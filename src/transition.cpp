#include "transition.hpp"

namespace kesto {

namespace {

void apply_cell(const State& state,
                Direction dir,
                const Puzzle& puzzle,
                int id,
                State& moved_from,
                State& result) {
    if (!contains_cell(state, id)) {
        return;
    }

    const int dest = destination_id(puzzle, id, dir);
    bool can_move = false;
    if (dest >= 0) {
        if (!contains_cell(puzzle.walls, dest)) {
            if (!contains_cell(state, dest)) {
                can_move = true;
            } else if (contains_cell(moved_from, dest)) {
                can_move = true;
            }
        }
    }

    if (can_move) {
        set_cell(moved_from, id);
        set_cell(result, dest);
    } else {
        set_cell(result, id);
    }
}

}  // namespace

State move_state(const State& state, Direction dir, const Puzzle& puzzle) {
    State moved_from(puzzle.cell_count());
    State result(puzzle.cell_count());

    switch (dir) {
        case Direction::Up:
            for (int row = 0; row < puzzle.rows; ++row) {
                for (int col = 0; col < puzzle.cols; ++col) {
                    apply_cell(state, dir, puzzle, cell_id(puzzle, row, col), moved_from, result);
                }
            }
            break;
        case Direction::Down:
            for (int row = puzzle.rows - 1; row >= 0; --row) {
                for (int col = 0; col < puzzle.cols; ++col) {
                    apply_cell(state, dir, puzzle, cell_id(puzzle, row, col), moved_from, result);
                }
            }
            break;
        case Direction::Left:
            for (int col = 0; col < puzzle.cols; ++col) {
                for (int row = 0; row < puzzle.rows; ++row) {
                    apply_cell(state, dir, puzzle, cell_id(puzzle, row, col), moved_from, result);
                }
            }
            break;
        case Direction::Right:
            for (int col = puzzle.cols - 1; col >= 0; --col) {
                for (int row = 0; row < puzzle.rows; ++row) {
                    apply_cell(state, dir, puzzle, cell_id(puzzle, row, col), moved_from, result);
                }
            }
            break;
    }

    return result;
}

}  // namespace kesto
