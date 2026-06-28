#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <string>
#include <string_view>
#include <vector>

namespace kesto {

struct CellSet {
    std::vector<uint64_t> words;

    CellSet() = default;
    explicit CellSet(int cell_count);

    bool operator==(const CellSet& other) const = default;
};

using Board = CellSet;
using State = CellSet;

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
    int rows = 0;
    int cols = 0;
    Board walls;
    Board targets;
    State start;

    int cell_count() const;
};

int cell_id(const Puzzle& puzzle, int row, int col);
int row_of(const Puzzle& puzzle, int id);
int col_of(const Puzzle& puzzle, int id);
bool in_bounds(const Puzzle& puzzle, int row, int col);
Board cell_bit(const Puzzle& puzzle, int row, int col);
Board cell_bit_id(const Puzzle& puzzle, int id);
bool contains_cell(const CellSet& cells, int id);
void set_cell(CellSet& cells, int id);
bool intersects(const CellSet& lhs, const CellSet& rhs);
int popcount(const CellSet& cells);
std::vector<int> set_bits(const CellSet& cells);

int destination_id(const Puzzle& puzzle, int id, Direction dir);
char direction_to_char(Direction dir);
Direction direction_from_char(char move);

Puzzle parse_puzzle_lines(const std::vector<std::string>& lines,
                          std::string_view source_name = "input");
Puzzle parse_puzzle_file(const std::string& path);

std::vector<std::string> render_state(const Puzzle& puzzle, const State& state);

std::ostream& operator<<(std::ostream& out, const CellSet& cells);

}  // namespace kesto

namespace std {

template <>
struct hash<kesto::CellSet> {
    std::size_t operator()(const kesto::CellSet& cells) const noexcept {
        std::size_t seed = cells.words.size();
        for (uint64_t word : cells.words) {
            seed ^= std::hash<uint64_t>{}(word) + 0x9e3779b97f4a7c15ULL + (seed << 6) +
                    (seed >> 2);
        }
        return seed;
    }
};

}  // namespace std
