#include "board.hpp"

#include <algorithm>
#include <bit>
#include <fstream>
#include <limits>
#include <ostream>
#include <stdexcept>

namespace kesto {

namespace {

int word_count_for_cells(int cell_count) {
    return (cell_count + 63) / 64;
}

void validate_cell_count(int rows, int cols, std::string_view source_name) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument(std::string(source_name) +
                                    ": map dimensions must be positive");
    }
    if (rows > std::numeric_limits<int>::max() / cols) {
        throw std::invalid_argument(std::string(source_name) + ": map is too large");
    }
}

}  // namespace

CellSet::CellSet(int cell_count) : words(word_count_for_cells(cell_count), 0) {}

int Puzzle::cell_count() const {
    validate_cell_count(rows, cols, "puzzle");
    return rows * cols;
}

int cell_id(const Puzzle& puzzle, int row, int col) {
    return row * puzzle.cols + col;
}

int row_of(const Puzzle& puzzle, int id) {
    return id / puzzle.cols;
}

int col_of(const Puzzle& puzzle, int id) {
    return id % puzzle.cols;
}

bool in_bounds(const Puzzle& puzzle, int row, int col) {
    return row >= 0 && row < puzzle.rows && col >= 0 && col < puzzle.cols;
}

Board cell_bit(const Puzzle& puzzle, int row, int col) {
    return cell_bit_id(puzzle, cell_id(puzzle, row, col));
}

Board cell_bit_id(const Puzzle& puzzle, int id) {
    Board cells(puzzle.cell_count());
    set_cell(cells, id);
    return cells;
}

bool contains_cell(const CellSet& cells, int id) {
    if (id < 0) {
        return false;
    }
    const int word = id / 64;
    if (word >= static_cast<int>(cells.words.size())) {
        return false;
    }
    return (cells.words[word] & (1ULL << (id % 64))) != 0;
}

void set_cell(CellSet& cells, int id) {
    if (id < 0 || id / 64 >= static_cast<int>(cells.words.size())) {
        throw std::out_of_range("cell id is outside the cell set");
    }
    cells.words[id / 64] |= 1ULL << (id % 64);
}

bool intersects(const CellSet& lhs, const CellSet& rhs) {
    const int words = static_cast<int>(std::min(lhs.words.size(), rhs.words.size()));
    for (int i = 0; i < words; ++i) {
        if ((lhs.words[i] & rhs.words[i]) != 0) {
            return true;
        }
    }
    return false;
}

int popcount(const CellSet& cells) {
    int count = 0;
    for (uint64_t word : cells.words) {
        count += std::popcount(word);
    }
    return count;
}

std::vector<int> set_bits(const CellSet& cells) {
    std::vector<int> ids;
    ids.reserve(popcount(cells));
    for (int word_index = 0; word_index < static_cast<int>(cells.words.size()); ++word_index) {
        uint64_t word = cells.words[word_index];
        while (word != 0) {
            const int bit = std::countr_zero(word);
            ids.push_back(word_index * 64 + bit);
            word &= word - 1;
        }
    }
    return ids;
}

int destination_id(const Puzzle& puzzle, int id, Direction dir) {
    const int row = row_of(puzzle, id);
    const int col = col_of(puzzle, id);
    switch (dir) {
        case Direction::Up:
            return row == 0 ? -1 : cell_id(puzzle, row - 1, col);
        case Direction::Down:
            return row == puzzle.rows - 1 ? -1 : cell_id(puzzle, row + 1, col);
        case Direction::Left:
            return col == 0 ? -1 : cell_id(puzzle, row, col - 1);
        case Direction::Right:
            return col == puzzle.cols - 1 ? -1 : cell_id(puzzle, row, col + 1);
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
    if (lines.empty()) {
        throw std::invalid_argument(std::string(source_name) + ": map must contain at least one row");
    }

    if (lines.front().empty()) {
        throw std::invalid_argument(std::string(source_name) + ": rows must be non-empty");
    }

    if (lines.size() > static_cast<size_t>(std::numeric_limits<int>::max()) ||
        lines.front().size() > static_cast<size_t>(std::numeric_limits<int>::max())) {
        throw std::invalid_argument(std::string(source_name) + ": map is too large");
    }

    const int rows = static_cast<int>(lines.size());
    const int cols = static_cast<int>(lines.front().size());
    validate_cell_count(rows, cols, source_name);

    Puzzle puzzle;
    puzzle.rows = rows;
    puzzle.cols = cols;
    puzzle.walls = Board(puzzle.cell_count());
    puzzle.targets = Board(puzzle.cell_count());
    puzzle.start = State(puzzle.cell_count());

    for (int row = 0; row < puzzle.rows; ++row) {
        const std::string& line = lines[row];
        if (line.empty()) {
            throw std::invalid_argument(std::string(source_name) +
                                        ": rows must be non-empty");
        }
        if (line.size() != static_cast<size_t>(puzzle.cols)) {
            throw std::invalid_argument(std::string(source_name) +
                                        ": each row must contain the same number of characters");
        }

        for (int col = 0; col < puzzle.cols; ++col) {
            const int id = cell_id(puzzle, row, col);
            switch (line[col]) {
                case '#':
                    set_cell(puzzle.walls, id);
                    break;
                case '.':
                    break;
                case 'B':
                    set_cell(puzzle.start, id);
                    break;
                case 'T':
                    set_cell(puzzle.targets, id);
                    break;
                case 'X':
                    set_cell(puzzle.start, id);
                    set_cell(puzzle.targets, id);
                    break;
                default:
                    throw std::invalid_argument(std::string(source_name) +
                                                ": invalid map character");
            }
        }
    }

    if (intersects(puzzle.walls, puzzle.start) || intersects(puzzle.walls, puzzle.targets)) {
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

std::vector<std::string> render_state(const Puzzle& puzzle, const State& state) {
    std::vector<std::string> lines(puzzle.rows, std::string(puzzle.cols, '.'));
    for (int id : set_bits(state)) {
        lines[row_of(puzzle, id)][col_of(puzzle, id)] = 'B';
    }
    return lines;
}

std::ostream& operator<<(std::ostream& out, const CellSet& cells) {
    out << "CellSet{";
    for (int i = 0; i < static_cast<int>(cells.words.size()); ++i) {
        if (i != 0) {
            out << ',';
        }
        out << cells.words[i];
    }
    out << '}';
    return out;
}

}  // namespace kesto
