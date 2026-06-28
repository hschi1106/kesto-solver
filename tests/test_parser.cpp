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
        EXPECT_EQ(kesto::popcount(puzzle.start), 1);
        EXPECT_EQ(kesto::popcount(puzzle.targets), 1);
        EXPECT_EQ(puzzle.walls, 0ULL);
    }

    {
        auto lines = empty_map();
        lines.pop_back();
        EXPECT_THROWS(kesto::parse_puzzle_lines(lines, "too_few"));
    }

    {
        auto lines = empty_map();
        lines.push_back("........");
        EXPECT_THROWS(kesto::parse_puzzle_lines(lines, "too_many"));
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
        const kesto::Board bit = kesto::cell_bit(4, 4);
        EXPECT_EQ(kesto::popcount(puzzle.start), 1);
        EXPECT_EQ(kesto::popcount(puzzle.targets), 1);
        EXPECT_TRUE((puzzle.start & bit) != 0);
        EXPECT_TRUE((puzzle.targets & bit) != 0);
    }
}
