#include <bit>

#include "chess/movegen.hpp"

#include "chess/bitboard.hpp"
#include "chess/board.hpp"
#include "chess/move.hpp"
#include "chess/types.hpp"

// Each generator handles one piece type for either color.
// ---- Pawns ----

static void generatePawnMoves(const BoardState& board, Color color, MoveList& moves) {

  Bitboard own_occ = occupancy(board, color);
  Bitboard enemy_occ = occupancy(board, opposite(color));
  Bitboard occ = own_occ | enemy_occ;

  Bitboard pawns = board.pieces[color][PAWN];

  int single_push = (color == WHITE ? 8 : -8);
  int double_push = (color == WHITE ? 16 : -16);

  int start_rank = (color == WHITE ? 1 : 6);

  while (pawns != 0) {
    u8 curr_square = static_cast<u8>(std::countr_zero(pawns));
    u8 curr_file = file_of(curr_square);

    pawns &= pawns - 1;

    // single push
    u8 forward_square = static_cast<u8>((curr_square + single_push));
    if (forward_square < 64 && !(occ & index2bitboard(forward_square))) {
      moves.addMove(curr_square, forward_square);

      // double push
      if (rank_of(curr_square) == start_rank) {
        u8 double_forward_square = static_cast<u8>((curr_square + double_push));
        if (!(occ & index2bitboard(double_forward_square))) {
          moves.addMove(curr_square, double_forward_square, NONE, DOUBLE_PAWN_PUSH);
        }
      }
    }

    //captures
    if (curr_file != 0) {
      u8 left_capture_square = static_cast<u8>(forward_square-1);
      if (index2bitboard(left_capture_square) & enemy_occ)
        moves.addMove(curr_square, left_capture_square);
    }
    if (curr_file != 7) {
      u8 right_capture_square = static_cast<u8>(forward_square+1);
      if (index2bitboard(right_capture_square) & enemy_occ)
        moves.addMove(curr_square, right_capture_square);
    }


    // TODO: promotions (by push and by capture)


    // TODO: en passant
  }
}

// ---- Leapers ----

static void generateKnightMoves(const BoardState& /*board*/, Color /*color*/, MoveList& /*moves*/) {
  // TODO
}

static void generateKingMoves(const BoardState& /*board*/, Color /*color*/, MoveList& /*moves*/) {
  // TODO: normal moves
  // TODO: castling (needs isSquareAttacked, leave until later)
}

// ---- Sliders ----

static void generateBishopMoves(const BoardState& /*board*/, Color /*color*/, MoveList& /*moves*/) {
  // TODO
}

static void generateRookMoves(const BoardState& /*board*/, Color /*color*/, MoveList& /*moves*/) {
  // TODO
}

static void generateQueenMoves(const BoardState& /*board*/, Color /*color*/, MoveList& /*moves*/) {
  // TODO
}

// ---- Entry point ----

void generateMoves(const BoardState& board, MoveList& moves) {
  const Color color = board.sideToMove;

  generatePawnMoves(board, color, moves);
  generateKnightMoves(board, color, moves);
  generateBishopMoves(board, color, moves);
  generateRookMoves(board, color, moves);
  generateQueenMoves(board, color, moves);
  generateKingMoves(board, color, moves);
}
