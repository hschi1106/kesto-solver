#include "test_common.hpp"

#include "board.hpp"

#include <string>
#include <vector>

namespace {

std::vector<std::string> empty_map() {
    return std::vector<std::string>(8, "........");
}

}  // namespace

void run_parser_tests() {
    {
        auto lines = empty_map();
        lines[3] = "..BT....";
        const kesto::Puzzle puzzle = kesto::parse_puzzle_lines(lines, "valid");
        EXPECT_EQ(puzzle.rows, 8);
        EXPECT_EQ(puzzle.cols, 8);
        EXPECT_EQ(kesto::popcount(puzzle.start), 1);
        EXPECT_EQ(kesto::popcount(puzzle.targets), 1);
        EXPECT_EQ(kesto::popcount(puzzle.walls), 0);
    }

    {
        const std::vector<std::string> lines;
        EXPECT_THROWS(kesto::parse_puzzle_lines(lines, "empty"));
    }

    {
        std::vector<std::string> lines{""};
        EXPECT_THROWS(kesto::parse_puzzle_lines(lines, "empty_row"));
    }

    {
        auto lines = empty_map();
        lines[0] = ".......";
        EXPECT_THROWS(kesto::parse_puzzle_lines(lines, "too_short"));
    }

    {
        auto lines = empty_map();
        lines[0] = "........#";
        EXPECT_THROWS(kesto::parse_puzzle_lines(lines, "too_long"));
    }

    {
        auto lines = empty_map();
        lines[1] = "...Q....";
        EXPECT_THROWS(kesto::parse_puzzle_lines(lines, "bad_char"));
    }

    {
        auto lines = empty_map();
        lines[2] = "...B....";
        EXPECT_THROWS(kesto::parse_puzzle_lines(lines, "mismatch"));
    }

    {
        auto lines = empty_map();
        lines[4] = "....X...";
        const kesto::Puzzle puzzle = kesto::parse_puzzle_lines(lines, "x");
        const int id = kesto::cell_id(puzzle, 4, 4);
        EXPECT_EQ(kesto::popcount(puzzle.start), 1);
        EXPECT_EQ(kesto::popcount(puzzle.targets), 1);
        EXPECT_TRUE(kesto::contains_cell(puzzle.start, id));
        EXPECT_TRUE(kesto::contains_cell(puzzle.targets, id));
    }

    {
        const std::vector<std::string> lines{
            "B.T",
            "...",
        };
        const kesto::Puzzle puzzle = kesto::parse_puzzle_lines(lines, "variable");
        EXPECT_EQ(puzzle.rows, 2);
        EXPECT_EQ(puzzle.cols, 3);
        EXPECT_TRUE(kesto::contains_cell(puzzle.start, kesto::cell_id(puzzle, 0, 0)));
        EXPECT_TRUE(kesto::contains_cell(puzzle.targets, kesto::cell_id(puzzle, 0, 2)));
    }
}
