#include "chess/movegen.hpp"

#include "chess/bitboard.hpp"
#include "chess/board.hpp"
#include "chess/move.hpp"
#include "chess/types.hpp"

// Each generator handles one piece type for either color.
// ---- Pawns ----

static void generatePawnMoves(const BoardState& board, Color color, MoveList& moves) {

  // TODO: use known pawn bitboards to iterate over pawns instead of iterating over all squares

  for (u8 curr_square = 0; curr_square < 64; ++curr_square) {
    PieceInfo piece = getPieceType(board, index2bitboard(curr_square));
    if (piece.type == PAWN) {

      // TODO: single push

      u8 forward_square = curr_square + static_cast<u8>(piece.color == WHITE ? 8 : -8);
      if (forward_square < 64 && getPieceType(board, index2bitboard(forward_square)).type == NONE && (color == piece.color)) {
        moves.addMove(curr_square, forward_square);
      }

      // TODO: double push



      // TODO: captures


      // TODO: promotions (by push and by capture)


      // TODO: en passant
    }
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
