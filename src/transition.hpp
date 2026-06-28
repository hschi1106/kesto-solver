#pragma once

#include "board.hpp"

namespace kesto {

State move_state(const State& state, Direction dir, const Puzzle& puzzle);

}  // namespace kesto
