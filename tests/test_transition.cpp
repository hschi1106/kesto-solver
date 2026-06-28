#include "test_common.hpp"

#include "board.hpp"
#include "transition.hpp"

#include <string>
#include <vector>

namespace {

struct TransitionFixture {
    kesto::Puzzle puzzle;
    kesto::State state = 0;
};

TransitionFixture parse_fixture(const std::vector<std::string>& lines) {
    TransitionFixture fixture;
    for (int row = 0; row < kesto::kBoardSize; ++row) {
        for (int col = 0; col < kesto::kBoardSize; ++col) {
            const char ch = lines[row][col];
            const kesto::Board bit = kesto::cell_bit(row, col);
            if (ch == '#') {
                fixture.puzzle.walls |= bit;
            } else if (ch == 'B') {
                fixture.state |= bit;
            }
        }
    }
    fixture.puzzle.start = fixture.state;
    return fixture;
}

std::vector<std::string> render_fixture(kesto::State state, kesto::Board walls) {
    std::vector<std::string> lines(kesto::kBoardSize, std::string(kesto::kBoardSize, '.'));
    for (int id : kesto::set_bits(walls)) {
        lines[kesto::row_of(id)][kesto::col_of(id)] = '#';
    }
    for (int id : kesto::set_bits(state)) {
        lines[kesto::row_of(id)][kesto::col_of(id)] = 'B';
    }
    return lines;
}

void expect_move(const std::vector<std::string>& input,
                 kesto::Direction dir,
                 const std::vector<std::string>& expected) {
    const TransitionFixture fixture = parse_fixture(input);
    const kesto::State moved = kesto::move_state(fixture.state, dir, fixture.puzzle);
    EXPECT_TRUE(render_fixture(moved, fixture.puzzle.walls) == expected);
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
}
