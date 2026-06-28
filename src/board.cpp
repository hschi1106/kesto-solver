#include "board.hpp"

#include <bit>
#include <fstream>
#include <stdexcept>

namespace kesto {

int cell_id(int row, int col) {
    return row * kBoardSize + col;
}

int row_of(int id) {
    return id / kBoardSize;
}

int col_of(int id) {
    return id % kBoardSize;
}

bool in_bounds(int row, int col) {
    return row >= 0 && row < kBoardSize && col >= 0 && col < kBoardSize;
}

Board cell_bit(int row, int col) {
    return 1ULL << cell_id(row, col);
}

Board cell_bit_id(int id) {
    return 1ULL << id;
}

int popcount(Board board) {
    return std::popcount(board);
}

std::vector<int> set_bits(Board board) {
    std::vector<int> ids;
    ids.reserve(popcount(board));
    while (board != 0) {
        const int id = std::countr_zero(board);
        ids.push_back(id);
        board &= board - 1;
    }
    return ids;
}

int destination_id(int id, Direction dir) {
    const int row = row_of(id);
    const int col = col_of(id);
    switch (dir) {
        case Direction::Up:
            return row == 0 ? -1 : cell_id(row - 1, col);
        case Direction::Down:
            return row == kBoardSize - 1 ? -1 : cell_id(row + 1, col);
        case Direction::Left:
            return col == 0 ? -1 : cell_id(row, col - 1);
        case Direction::Right:
            return col == kBoardSize - 1 ? -1 : cell_id(row, col + 1);
    }
    return -1;
}

char direction_to_char(Direction dir) {
    switch (dir) {
        case Direction::Up:
            return 'U';
        case Direction::Down:
            return 'D';
        case Direction::Left:
            return 'L';
        case Direction::Right:
            return 'R';
    }
    return '?';
}

Direction direction_from_char(char move) {
    switch (move) {
        case 'U':
            return Direction::Up;
        case 'D':
            return Direction::Down;
        case 'L':
            return Direction::Left;
        case 'R':
            return Direction::Right;
        default:
            throw std::invalid_argument("invalid move character");
    }
}

Puzzle parse_puzzle_lines(const std::vector<std::string>& lines,
                          std::string_view source_name) {
    if (lines.size() != kBoardSize) {
        throw std::invalid_argument(std::string(source_name) +
                                    ": expected exactly 8 rows");
    }

    Puzzle puzzle;
    for (int row = 0; row < kBoardSize; ++row) {
        const std::string& line = lines[row];
        if (line.empty()) {
            throw std::invalid_argument(std::string(source_name) +
                                        ": rows must be non-empty");
        }
        if (line.size() != kBoardSize) {
            throw std::invalid_argument(std::string(source_name) +
                                        ": each row must contain exactly 8 characters");
        }

        for (int col = 0; col < kBoardSize; ++col) {
            const Board bit = cell_bit(row, col);
            switch (line[col]) {
                case '#':
                    puzzle.walls |= bit;
                    break;
                case '.':
                    break;
                case 'B':
                    puzzle.start |= bit;
                    break;
                case 'T':
                    puzzle.targets |= bit;
                    break;
                case 'X':
                    puzzle.start |= bit;
                    puzzle.targets |= bit;
                    break;
                default:
                    throw std::invalid_argument(std::string(source_name) +
                                                ": invalid map character");
            }
        }
    }

    if ((puzzle.walls & puzzle.start) != 0 || (puzzle.walls & puzzle.targets) != 0) {
        throw std::invalid_argument(std::string(source_name) +
                                    ": walls cannot overlap blocks or targets");
    }

    if (popcount(puzzle.start) != popcount(puzzle.targets)) {
        throw std::invalid_argument(std::string(source_name) +
                                    ": block count must equal target count");
    }

    return puzzle;
}

Puzzle parse_puzzle_file(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::invalid_argument(path + ": unable to open input file");
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(line);
    }
    return parse_puzzle_lines(lines, path);
}

std::vector<std::string> render_state(State state) {
    std::vector<std::string> lines(kBoardSize, std::string(kBoardSize, '.'));
    for (int id : set_bits(state)) {
        lines[row_of(id)][col_of(id)] = 'B';
    }
    return lines;
}

}  // namespace kesto
