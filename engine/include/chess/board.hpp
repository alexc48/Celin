#pragma once

#include <string>

#include "chess/types.hpp"

struct BoardState {
  Bitboard pieces[2][6] = {};

  Color sideToMove = WHITE;
  u8 enpassantSquare = NO_SQUARE;
  bool whiteCanCastleKingside = false;
  bool whiteCanCastleQueenside = false;
  bool blackCanCastleKingside = false;
  bool blackCanCastleQueenside = false;
  u16 fullMoveCount = 0;
  u16 halfMoveCount = 0;
  BoardState(std::string fen);
};

PieceInfo getPieceType(const BoardState& board, Bitboard bit);
void move(BoardState& board, Bitboard curr_square, Bitboard targ_square);

Bitboard occupancy(const BoardState& board, Color color);