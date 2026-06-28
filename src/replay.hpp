#pragma once

#include "board.hpp"

#include <string>
#include <string_view>

namespace kesto {

struct ReplayResult {
    bool valid = false;
    State final_state = 0;
    int steps = 0;
    std::string error;
};

ReplayResult replay_path(const Puzzle& puzzle, std::string_view path);

}  // namespace kesto
