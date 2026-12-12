#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cassert>

#include "chess/bitboard.hpp"

#include "chess/board.hpp"
#include "chess/types.hpp"

BoardState::BoardState(std::string fen) {
  //e.g. r1bqkbnr/pppp1ppp/2n5/4p3/4P3/5N2/PPPP1PPP/RNBQKB1R w KQkq - 2 3

  std::istringstream iss(fen);
  std::vector<std::string> fields;
  std::string field;

  while (iss >> field) {
    fields.push_back(field);
  }

  //fields[0] pieces e.g. "r1bqkbnr/pppp1ppp/2n5/4p3/4P3/5N2/PPPP1PPP/RNBQKB1R"

  constexpr std::string_view PIECE_CHARS = "pnbrqk";
  u8 count = 56;
  for (char c : fields[0]) {
    if (c == '/') count -= 16;
    else if (std::isdigit(c)) count += c - '0';
    else {
      Color color = std::isupper(c) ? WHITE : BLACK;
      auto idx = PIECE_CHARS.find(static_cast<char>(std::tolower(c)));
      assert(idx != std::string_view::npos);
      PieceType type = static_cast<PieceType>(idx);
      pieces[color][type] |= index2bitboard(count);
      count++;
    }
  }

  //fields[1] who to move e.g. "b"
  sideToMove = (fields[1] == "w") ? WHITE : BLACK;

  //fields[2] castling rights e.g. "KQkq"
  for (char c : fields[2]) {
    switch (c) {
      case 'K': 
        blackCanCastleKingside = true;
        break;
      case 'Q':
        blackCanCastleQueenside = true;
        break ;
      case 'k':
        whiteCanCastleKingside = true;
        break;
      case 'q':
        whiteCanCastleQueenside = true;
        break;
      default:
        break;
    }
  }
  //fields[3] enpassant square e.g. "d6"
  if (fields[3] != "-") {
    int file = fields[3][0] - 'a';
    int rank = fields[3][1] - '1';
    enpassantSquare = sq(rank , file);
  }

  //fields[4] half moves e.g. "6"
  halfMoveCount = static_cast<u16>(std::stoi(fields[4]));

  //fields[5] full moves e.g. "23"
  fullMoveCount = static_cast<u16>(std::stoi(fields[5]));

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