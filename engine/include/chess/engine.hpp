#pragma once

#include <optional>

#include "board.hpp"

int negaMax(const BoardState& board, int depth);

std::optional<Move> rootNegaMax(const BoardState& board, int depth);