#pragma once

#include "chess/board.hpp"
#include "chess/move.hpp"

// Appends every pseudo-legal move for board.sideToMove to `moves`.
// Pseudo-legal: follows piece movement rules, but may leave own king in check.
void generateMoves(const BoardState& board, MoveList& moves);

void generateLegalMoves(const BoardState& board, MoveList& moves);

bool isSquareAttacked(u8 sq, Color by, const BoardState& board);

bool isKingInCheck(const BoardState& board, Color color); 