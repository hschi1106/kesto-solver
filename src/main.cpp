#include "board.hpp"
#include "heuristic.hpp"
#include "solver.hpp"

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

namespace {

struct Options {
    std::string input;
    std::string algo;
    bool prune = false;
    bool parallel = false;
    bool benchmark = false;
    kesto::HeuristicMode heuristic = kesto::HeuristicMode::Auto;
};

bool parse_on_off(const std::string& value, bool& out) {
    if (value == "on") {
        out = true;
        return true;
    }
    if (value == "off") {
        out = false;
        return true;
    }
    return false;
}

std::string require_value(int& index, int argc, char** argv, const std::string& flag) {
    if (index + 1 >= argc) {
        throw std::invalid_argument(flag + " requires a value");
    }
    ++index;
    return argv[index];
}

Options parse_args(int argc, char** argv) {
    Options options;
    bool saw_input = false;
    bool saw_algo = false;
    bool saw_prune = false;
    bool saw_parallel = false;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--input") {
            options.input = require_value(i, argc, argv, arg);
            saw_input = true;
        } else if (arg == "--algo") {
            options.algo = require_value(i, argc, argv, arg);
            if (options.algo != "bfs" && options.algo != "astar") {
                throw std::invalid_argument("--algo must be bfs or astar");
            }
            saw_algo = true;
        } else if (arg == "--prune") {
            const std::string value = require_value(i, argc, argv, arg);
            if (!parse_on_off(value, options.prune)) {
                throw std::invalid_argument("--prune must be on or off");
            }
            saw_prune = true;
        } else if (arg == "--parallel") {
            const std::string value = require_value(i, argc, argv, arg);
            if (!parse_on_off(value, options.parallel)) {
                throw std::invalid_argument("--parallel must be on or off");
            }
            saw_parallel = true;
        } else if (arg == "--heuristic") {
            const std::string value = require_value(i, argc, argv, arg);
            const auto parsed = kesto::parse_heuristic_mode(value);
            if (!parsed) {
                throw std::invalid_argument("--heuristic must be zero, nearest, max_matching, "
                                            "sum_matching, combined, or auto");
            }
            options.heuristic = *parsed;
        } else if (arg == "--benchmark") {
            options.benchmark = true;
        } else {
            throw std::invalid_argument("unknown argument: " + arg);
        }
    }

    if (!saw_input) {
        throw std::invalid_argument("--input is required");
    }
    if (!saw_algo) {
        throw std::invalid_argument("--algo is required");
    }
    if (!saw_prune) {
        throw std::invalid_argument("--prune is required");
    }
    if (!saw_parallel) {
        throw std::invalid_argument("--parallel is required");
    }

    return options;
}

void print_benchmark(const Options& options, const kesto::SolveResult& result) {
    const std::string map_name = std::filesystem::path(options.input).filename().string();
    const std::string heuristic =
        options.algo == "astar" ? kesto::heuristic_mode_name(result.heuristic_mode) : "none";
    const int path_length = result.solved ? static_cast<int>(result.path.size()) : -1;

    std::cerr << "map_name,algo,heuristic,prune,solved,path_length,expanded_nodes,"
                 "generated_nodes,duplicate_nodes,elapsed_ms\n";
    std::cerr << map_name << ','
              << options.algo << ','
              << heuristic << ','
              << (options.prune ? "on" : "off") << ','
              << (result.solved ? "true" : "false") << ','
              << path_length << ','
              << result.stats.expanded_nodes << ','
              << result.stats.generated_nodes << ','
              << result.stats.duplicate_nodes << ','
              << std::fixed << std::setprecision(3) << result.stats.elapsed_ms << '\n';
}

}  // namespace

int main(int argc, char** argv) {
    Options options;
    try {
        options = parse_args(argc, argv);
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    if (options.parallel) {
        std::cerr << "Warning: parallelization is not implemented yet; running single-threaded.\n";
    }

    kesto::Puzzle puzzle;
    try {
        puzzle = kesto::parse_puzzle_file(options.input);
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    kesto::SolveResult result;
    if (options.algo == "bfs") {
        result = kesto::solve_bfs(puzzle, options.prune);
    } else {
        result = kesto::solve_astar(puzzle, options.prune, options.heuristic);
    }

    if (options.benchmark) {
        print_benchmark(options, result);
    }

    if (!result.solved) {
        std::cout << "UNSOLVABLE\n";
        return 2;
    }

    std::cout << result.path << '\n';
    return 0;
}
