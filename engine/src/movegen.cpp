#include "chess/movegen.hpp"

#include "chess/bitboard.hpp"
#include "chess/board.hpp"
#include "chess/move.hpp"
#include "chess/types.hpp"

// Each generator handles one piece type for either color.
// ---- Pawns ----

static void generatePawnMoves(const BoardState& /*board*/, Color /*color*/, MoveList& /*moves*/) {
  // TODO: single push
  // TODO: double push
  // TODO: captures
  // TODO: promotions (by push and by capture)
  // TODO: en passant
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
