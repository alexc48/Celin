#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cassert>

#include "chess/bitboard.hpp"

#include "chess/board.hpp"
#include "chess/types.hpp"
#include "chess/move.hpp"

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
      case 'k': 
        blackCanCastleKingside = true;
        break;
      case 'q':
        blackCanCastleQueenside = true;
        break ;
      case 'K':
        whiteCanCastleKingside = true;
        break;
      case 'Q':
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

void move(BoardState& board, Move move) {
  PieceInfo mover = getPieceType(board, index2bitboard(move.curr_square));
  PieceInfo victim = getPieceType(board, index2bitboard(move.targ_square));

  board.enpassantSquare = NO_SQUARE;
  if (mover.type == PAWN || victim.type != NONE) board.halfMoveCount = 0;
  else board.halfMoveCount++;
  if (board.sideToMove == BLACK) board.fullMoveCount++;

  //move pieces
  board.pieces[board.sideToMove][mover.type] &= ~index2bitboard(move.curr_square); // clear mover square bitboard
  if (victim.type != NONE) board.pieces[victim.color][victim.type] &= ~index2bitboard(move.targ_square); // clear victims bitboard at targ square
  if (move.promotion_piece != NONE) mover.type = move.promotion_piece; // change mover to promotion piece
  board.pieces[board.sideToMove][mover.type] |= index2bitboard(move.targ_square); // move mover to targ square

  if (move.move_type == DOUBLE_PAWN_PUSH) {
    board.enpassantSquare = (board.sideToMove == WHITE) ? (move.targ_square-8) : (move.targ_square+8);
  }

  else if (move.move_type == EN_PASSANT) {
    u8 victim_sq = (board.sideToMove == WHITE) ? (move.targ_square-8) : (move.targ_square+8);
    board.pieces[opposite(board.sideToMove)][PAWN] &= ~index2bitboard(victim_sq); 
  }

  else if (move.move_type == CASTLE) {
    switch (move.targ_square) {
      case G1:
        // move rook from H1 -> F1
        board.pieces[board.sideToMove][ROOK] &= ~index2bitboard(H1); //clear H1 sq
        board.pieces[board.sideToMove][ROOK] |= index2bitboard(F1); //sets F1 sq
        break;
      case C1:
        // move rook from A1 -> D1
        board.pieces[board.sideToMove][ROOK] &= ~index2bitboard(A1); //clear A1 sq
        board.pieces[board.sideToMove][ROOK] |= index2bitboard(D1); //sets D1 sq
        break;
      case G8:
        // move rook from H8 -> F8
        board.pieces[board.sideToMove][ROOK] &= ~index2bitboard(H8); //clear H8 sq
        board.pieces[board.sideToMove][ROOK] |= index2bitboard(F8); //sets F8 sq
        break;
      case C8:
        // move rook from A8 -> D8
        board.pieces[board.sideToMove][ROOK] &= ~index2bitboard(A8); //clears A8 sq
        board.pieces[board.sideToMove][ROOK] |= index2bitboard(D8); //sets D8 sq
        break;
   }
  } 
  //update castling rights
  // check if the king or rook has moved


  if (move.curr_square == E1) {
    board.whiteCanCastleKingside = false;
    board.whiteCanCastleQueenside = false; 
  }
   if (move.curr_square == H1 || move.targ_square == H1) {
    board.whiteCanCastleKingside = false;
  } 
  if (move.curr_square == A1 || move.targ_square == A1) {
    board.whiteCanCastleQueenside = false; 
  }

  if (move.curr_square == E8) {
    board.blackCanCastleKingside = false;
    board.blackCanCastleQueenside = false;
  }
  if (move.curr_square == H8 || move.targ_square == H8) {
    board.blackCanCastleKingside = false;
  }
  if (move.curr_square == A8 || move.targ_square == A8) {
    board.blackCanCastleQueenside = false;
  }


  board.sideToMove = opposite(board.sideToMove);
}

Bitboard occupancy(const BoardState& board, Color color) {
  Bitboard occ = 0;
  for (int piece = 0; piece < 6; ++piece) {
    occ |= board.pieces[color][piece];
  }
  return occ;
}