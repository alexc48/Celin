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

  while (pawns != 0) {
    u8 curr_square = static_cast<u8>(std::countr_zero(pawns));
    pawns &= pawns - 1;

    // single push
    u8 forward_square = static_cast<u8>((curr_square + single_push));
    if (forward_square < 64 && !(occ & index2bitboard(forward_square))) {
      moves.addMove(curr_square, forward_square);
    }

    // TODO: double push


    // TODO: captures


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
