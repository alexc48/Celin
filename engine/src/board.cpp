#include <iostream>
#include <sstream>
#include <vector>
#include <string>

#include "chess/bitboard.hpp"
#include "chess/board.hpp"
#include "chess/types.hpp"

BoardState::BoardState(std::string fen) {
  //eg. r1bqkbnr/pppp1ppp/2n5/4p3/4P3/5N2/PPPP1PPP/RNBQKB1R w KQkq - 2 3

  std::istringstream iss(fen);
  std::vector<std::string> fields;
  std::string field;

  while (iss >> field) {
    fields.push_back(field);
  }

  //fields[0] pieces

  //fields[1] who to move
  sideToMove = (fields[1] == "w") ? WHITE : BLACK;

  //fields[2] castling rights

  //field[3] enpassant square

  //field[4] half moves

  //field[5] full moves

}

PieceInfo getPieceType(const BoardState& board, Bitboard bit) {

  for (int color = 0; color < 2; ++color) {
    for (int piece = 0; piece < 6; ++piece) {
      if (board.pieces[color][piece] & bit) {
        return { (Color)color, (PieceType)piece};
      }
    }
  }
  return {WHITE, NONE};
}

void move(BoardState& board, Bitboard curr_square, Bitboard targ_square) {

  PieceInfo mover = getPieceType(board, curr_square);
  PieceInfo victim = getPieceType(board, targ_square);


  if (victim.type != NONE) board.pieces[victim.color][victim.type] &= ~targ_square;

  PieceType original_type = mover.type;

  if (mover.type == PAWN) {
    int promotion_rank = (mover.color == WHITE ? 7 : 0);  
    if (rank_of_bb(targ_square) == promotion_rank) mover.type = QUEEN;
  }

   board.pieces[mover.color][original_type] &= ~curr_square;
   board.pieces[mover.color][mover.type] |= targ_square;

   if (board.sideToMove == BLACK) board.fullMoveCount++;
   board.sideToMove = opposite(board.sideToMove);
}

Bitboard occupancy(const BoardState& board, Color color) {
  Bitboard occ = 0;
  for (int piece = 0; piece < 6; ++piece) {
    occ |= board.pieces[color][piece];
  }
  return occ;
}