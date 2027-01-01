#pragma once

#include "eval.hpp"
#include "board.hpp"

inline constexpr int pieceVal[6] = {100, 320, 330, 500, 900, 0};

int evaluate(const BoardState& board);