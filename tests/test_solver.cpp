#include "test_common.hpp"

#include "board.hpp"
#include "heuristic.hpp"
#include "replay.hpp"
#include "solver.hpp"

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct MapCase {
    std::string name;
    int optimal_length;
};

std::filesystem::path map_path(const std::string& name) {
    return std::filesystem::path(TEST_MAP_DIR) / name;
}

void expect_solution_replays(const kesto::Puzzle& puzzle, const kesto::SolveResult& result) {
    EXPECT_TRUE(result.solved);
    const kesto::ReplayResult replay = kesto::replay_path(puzzle, result.path);
    EXPECT_TRUE(replay.valid);
    EXPECT_EQ(replay.final_state, puzzle.targets);
}

void print_benchmark_row(const std::string& map_name,
                         const std::string& algo,
                         const std::string& heuristic,
                         const std::string& prune,
                         const kesto::SolveResult& result) {
    std::cerr << map_name << ','
              << algo << ','
              << heuristic << ','
              << prune << ','
              << (result.solved ? "true" : "false") << ','
              << (result.solved ? static_cast<int>(result.path.size()) : -1) << ','
              << result.stats.expanded_nodes << ','
              << result.stats.generated_nodes << ','
              << result.stats.duplicate_nodes << ','
              << std::fixed << std::setprecision(3) << result.stats.elapsed_ms << '\n';
}

}  // namespace

int main() {
    try {
        run_parser_tests();
        run_transition_tests();

        const std::vector<MapCase> maps{
            {"map01.txt", 0},
            {"map02.txt", 1},
            {"map03.txt", 1},
            {"map04.txt", 1},
            {"map05.txt", 1},
            {"map06.txt", 2},
            {"map07.txt", 4},
            {"map08.txt", 6},
            {"map09.txt", 3},
            {"map10.txt", 1},
        };

        std::cerr << "map_name,algo,heuristic,prune,solved,path_length,expanded_nodes,"
                     "generated_nodes,duplicate_nodes,elapsed_ms\n";

        for (const MapCase& map : maps) {
            const kesto::Puzzle puzzle = kesto::parse_puzzle_file(map_path(map.name).string());

            const kesto::SolveResult bfs = kesto::solve_bfs(puzzle, false);
            expect_solution_replays(puzzle, bfs);
            EXPECT_EQ(static_cast<int>(bfs.path.size()), map.optimal_length);
            print_benchmark_row(map.name, "bfs", "none", "off", bfs);

            const kesto::SolveResult bfs_pruned = kesto::solve_bfs(puzzle, true);
            expect_solution_replays(puzzle, bfs_pruned);
            EXPECT_EQ(bfs_pruned.path.size(), bfs.path.size());
            print_benchmark_row(map.name, "bfs", "none", "on", bfs_pruned);

            const std::vector<kesto::HeuristicMode> modes{
                kesto::HeuristicMode::Zero,
                kesto::HeuristicMode::Nearest,
                kesto::HeuristicMode::MaxMatching,
                kesto::HeuristicMode::SumMatching,
                kesto::HeuristicMode::Combined,
                kesto::HeuristicMode::Auto,
            };

            for (kesto::HeuristicMode mode : modes) {
                const kesto::SolveResult astar = kesto::solve_astar(puzzle, false, mode);
                expect_solution_replays(puzzle, astar);
                EXPECT_EQ(astar.path.size(), bfs.path.size());
                print_benchmark_row(map.name,
                                    "astar",
                                    kesto::heuristic_mode_name(astar.heuristic_mode),
                                    "off",
                                    astar);

                const kesto::SolveResult astar_pruned = kesto::solve_astar(puzzle, true, mode);
                expect_solution_replays(puzzle, astar_pruned);
                EXPECT_EQ(astar_pruned.path.size(), bfs.path.size());
                print_benchmark_row(map.name,
                                    "astar",
                                    kesto::heuristic_mode_name(astar_pruned.heuristic_mode),
                                    "on",
                                    astar_pruned);
            }
        }

        const kesto::Puzzle rectangular = kesto::parse_puzzle_lines({
            "BT........",
            "..........",
            "..........",
            "..........",
            "..........",
            "..........",
            "..........",
        }, "rectangular");
        EXPECT_EQ(rectangular.rows, 7);
        EXPECT_EQ(rectangular.cols, 10);
        EXPECT_EQ(rectangular.cell_count(), 70);

        const kesto::SolveResult rectangular_bfs = kesto::solve_bfs(rectangular, true);
        expect_solution_replays(rectangular, rectangular_bfs);
        EXPECT_EQ(rectangular_bfs.path.size(), 1);

        const kesto::SolveResult rectangular_astar =
            kesto::solve_astar(rectangular, true, kesto::HeuristicMode::Auto);
        expect_solution_replays(rectangular, rectangular_astar);
        EXPECT_EQ(rectangular_astar.path.size(), 1);

        const kesto::Puzzle unsolvable = kesto::parse_puzzle_lines({
            "B#######",
            "########",
            "########",
            "########",
            "########",
            "########",
            "########",
            "#######T",
        }, "unsolvable");
        EXPECT_FALSE(kesto::solve_bfs(unsolvable, false).solved);
        EXPECT_FALSE(kesto::solve_bfs(unsolvable, true).solved);
        EXPECT_FALSE(kesto::solve_astar(unsolvable, false, kesto::HeuristicMode::Auto).solved);
        EXPECT_FALSE(kesto::solve_astar(unsolvable, true, kesto::HeuristicMode::Auto).solved);
    } catch (const std::exception& ex) {
        std::cerr << "TEST FAILURE: " << ex.what() << '\n';
        return 1;
    }

    std::cerr << "All tests passed.\n";
    return 0;
}
