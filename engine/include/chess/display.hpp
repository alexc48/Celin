#pragma once

#include "chess/board.hpp"
#include "chess/move.hpp"

void initDisplay();
void printBoard(const BoardState& board);
void printBoardState(const BoardState& board);
void printRandomMove(const Move& move);
void printMoveList(const MoveList& moves);