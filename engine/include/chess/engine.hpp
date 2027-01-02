#pragma once

#include <optional>

#include "board.hpp"

int negaMax(const BoardState& board, int depth);

std::optional<Move> rootNegaMax(const BoardState& board, int depth);

int alphaBeta(const BoardState& board, int depth, int alpha, int beta, int& ABcalls);

std::optional<Move> rootAlphaBeta(const BoardState& board, int depth, int& ABcalls);

int quisce(const BoardState& board, int alpha, int beta, int& ABcalls);