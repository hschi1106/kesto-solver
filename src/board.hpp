#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace kesto {

using Board = uint64_t;
using State = uint64_t;

inline constexpr int kBoardSize = 8;
inline constexpr int kCellCount = kBoardSize * kBoardSize;

enum class Direction {
    Up,
    Down,
    Left,
    Right,
};

inline constexpr std::array<Direction, 4> kDirections{
    Direction::Up,
    Direction::Down,
    Direction::Left,
    Direction::Right,
};

struct Puzzle {
    Board walls = 0;
    Board targets = 0;
    State start = 0;
};

int cell_id(int row, int col);
int row_of(int id);
int col_of(int id);
bool in_bounds(int row, int col);
Board cell_bit(int row, int col);
Board cell_bit_id(int id);
int popcount(Board board);
std::vector<int> set_bits(Board board);

int destination_id(int id, Direction dir);
char direction_to_char(Direction dir);
Direction direction_from_char(char move);

Puzzle parse_puzzle_lines(const std::vector<std::string>& lines,
                          std::string_view source_name = "input");
Puzzle parse_puzzle_file(const std::string& path);

std::vector<std::string> render_state(State state);

}  // namespace kesto
