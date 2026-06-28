#include "test_common.hpp"

#include "board.hpp"
#include "transition.hpp"

#include <string>
#include <vector>

namespace {

struct TransitionFixture {
    kesto::Puzzle puzzle;
    kesto::State state;
};

TransitionFixture parse_fixture(const std::vector<std::string>& lines) {
    TransitionFixture fixture;
    fixture.puzzle.rows = static_cast<int>(lines.size());
    fixture.puzzle.cols = static_cast<int>(lines.front().size());
    fixture.puzzle.walls = kesto::Board(fixture.puzzle.cell_count());
    fixture.puzzle.targets = kesto::Board(fixture.puzzle.cell_count());
    fixture.puzzle.start = kesto::State(fixture.puzzle.cell_count());
    fixture.state = kesto::State(fixture.puzzle.cell_count());

    for (int row = 0; row < fixture.puzzle.rows; ++row) {
        for (int col = 0; col < fixture.puzzle.cols; ++col) {
            const char ch = lines[row][col];
            const int id = kesto::cell_id(fixture.puzzle, row, col);
            if (ch == '#') {
                kesto::set_cell(fixture.puzzle.walls, id);
            } else if (ch == 'B') {
                kesto::set_cell(fixture.state, id);
            }
        }
    }
    fixture.puzzle.start = fixture.state;
    return fixture;
}

std::vector<std::string> render_fixture(const kesto::Puzzle& puzzle,
                                        const kesto::State& state,
                                        const kesto::Board& walls) {
    std::vector<std::string> lines(puzzle.rows, std::string(puzzle.cols, '.'));
    for (int id : kesto::set_bits(walls)) {
        lines[kesto::row_of(puzzle, id)][kesto::col_of(puzzle, id)] = '#';
    }
    for (int id : kesto::set_bits(state)) {
        lines[kesto::row_of(puzzle, id)][kesto::col_of(puzzle, id)] = 'B';
    }
    return lines;
}

void expect_move(const std::vector<std::string>& input,
                 kesto::Direction dir,
                 const std::vector<std::string>& expected) {
    const TransitionFixture fixture = parse_fixture(input);
    const kesto::State moved = kesto::move_state(fixture.state, dir, fixture.puzzle);
    EXPECT_TRUE(render_fixture(fixture.puzzle, moved, fixture.puzzle.walls) == expected);
}

}  // namespace

void run_transition_tests() {
    expect_move({
                    "........",
                    "........",
                    "........",
                    "..BB....",
                    "........",
                    "........",
                    "........",
                    "........",
                },
                kesto::Direction::Right,
                {
                    "........",
                    "........",
                    "........",
                    "...BB...",
                    "........",
                    "........",
                    "........",
                    "........",
                });

    expect_move({
                    "........",
                    "........",
                    "........",
                    "..BB#...",
                    "........",
                    "........",
                    "........",
                    "........",
                },
                kesto::Direction::Right,
                {
                    "........",
                    "........",
                    "........",
                    "..BB#...",
                    "........",
                    "........",
                    "........",
                    "........",
                });

    expect_move({
                    "........",
                    "........",
                    "........",
                    "..BB....",
                    "........",
                    "........",
                    "........",
                    "........",
                },
                kesto::Direction::Left,
                {
                    "........",
                    "........",
                    "........",
                    ".BB.....",
                    "........",
                    "........",
                    "........",
                    "........",
                });

    expect_move({
                    "........",
                    "........",
                    "........",
                    "B.......",
                    "........",
                    "........",
                    "........",
                    "........",
                },
                kesto::Direction::Left,
                {
                    "........",
                    "........",
                    "........",
                    "B.......",
                    "........",
                    "........",
                    "........",
                    "........",
                });

    expect_move({
                    "B..",
                    "...",
                },
                kesto::Direction::Right,
                {
                    ".B.",
                    "...",
                });
}
