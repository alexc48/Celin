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
      if ((index2bitboard(left_capture_square) & enemy_occ) || (index2bitboard(left_capture_square) & index2bitboard(board.enpassantSquare)))
        moves.addMove(curr_square, left_capture_square);
    }
    if (curr_file != 7) {
      u8 right_capture_square = static_cast<u8>(forward_square+1);
      if ((index2bitboard(right_capture_square) & enemy_occ) || (index2bitboard(right_capture_square) & index2bitboard(board.enpassantSquare)))
        moves.addMove(curr_square, right_capture_square);
    }

    // TODO: promotions (by push and by capture)

  }
}

// ---- Leapers ----

static void generateKnightMoves(const BoardState& board, Color color, MoveList& moves) {

  Bitboard own_occ = occupancy(board, color);

  Bitboard Knights = board.pieces[color][KNIGHT];

  constexpr int KNIGHT_ATTACKS[8][2] = {
    {2,1}, {1,2}, {-1,2}, {-2,1}, 
    {-2,-1}, {-1, -2}, {1, -2}, {2, -1}
  };

  while (Knights != 0) {

    u8 curr_square = static_cast<u8>(std::countr_zero(Knights));
    Knights &= Knights - 1;

    u8 curr_file = file_of(curr_square);

    for (int i = 0; i < 8; ++i) {
      u8 targ_square = curr_square + static_cast<u8>((KNIGHT_ATTACKS[i][0]*8) + KNIGHT_ATTACKS[i][1]);
      u8 targ_file = file_of(targ_square);
      if (targ_square < 64 && std::abs(int(targ_file) - int(curr_file)) <= 2){
        if ((index2bitboard(targ_square) & own_occ) == 0) moves.addMove(curr_square, targ_square);
      }
    }
  }

}

static void generateKingMoves(const BoardState& board, Color color, MoveList& moves) {

  constexpr int KING_OFFSETS[8] = {-9, -8, -7, 1, -1, 9, 8, 7 };

  //normal moves
  Bitboard own_occ = occupancy(board, color);
  Bitboard King = board.pieces[color][KING];

  if (!King) return;
  u8 curr_square = static_cast<u8>(std::countr_zero(King));

  for (int off : KING_OFFSETS) {
    int targ_square = curr_square + off;
    if (targ_square < 0 || targ_square >= 64) continue;
    if (std::abs(int(file_of(curr_square)) - int(file_of(static_cast<u8>(targ_square)))) > 1) continue;
    if (own_occ & index2bitboard(static_cast<u8>(targ_square))) continue;

    // TODO: needs isSquareAttacked
    moves.addMove(curr_square, static_cast<u8>(targ_square)); 
  }

  // TODO: castling (needs isSquareAttacked, leave until later)
}

// ---- Sliders ----

static void generateBishopMoves(const BoardState& board, Color color, MoveList& moves) {

  Bitboard enemy_occ = occupancy(board, opposite(color));
  Bitboard own_occ = occupancy(board, color);

  Bitboard Bishop = board.pieces[color][BISHOP];

  while (Bishop != 0) {
    u8 init = static_cast<u8>(std::countr_zero(Bishop));
    u8 walk = init;
    Bishop &= Bishop-1;

    // TODO: function to combine these
    //BL
    for (u8 count = 1; count < 9; ++count) {
      u8 targ_square = init - 9*count;
      u8 curr_file = file_of(walk);
      u8 targ_file = file_of(targ_square);

      if (targ_square < 64 && std::abs(int(curr_file) - int(targ_file)) < 2) {
        // valid square now check if there is a piece there
        if (index2bitboard(targ_square) & own_occ) break;
        else if (index2bitboard(targ_square) & enemy_occ) {
          moves.addMove(init, targ_square);
          break;
        } else {
            moves.addMove(init, targ_square);
            walk = targ_square;
        }
      }
      else break; 
    }
    walk = init;
    //TL
    for (u8 count = 1; count < 9; ++count) {
      u8 targ_square = init + 7*count;
      u8 curr_file = file_of(walk);
      u8 targ_file = file_of(targ_square);

      if (targ_square < 64 && std::abs(int(curr_file) - int(targ_file)) < 2) {
        // valid square now check if there is a piece there
        if (index2bitboard(targ_square) & own_occ) break;
        else if (index2bitboard(targ_square) & enemy_occ) {
          moves.addMove(init, targ_square);
          break;
        } else {
            moves.addMove(init, targ_square);
            walk = targ_square;
        }
      }
      else break; 
    }
    walk = init;
    //TR
    for (u8 count = 1; count < 9; ++count) {
      u8 targ_square = init + 9*count;
      u8 curr_file = file_of(walk);
      u8 targ_file = file_of(targ_square);

      if (targ_square < 64 && std::abs(int(curr_file) - int(targ_file)) < 2) {
        // valid square now check if there is a piece there
        if (index2bitboard(targ_square) & own_occ) break;
        else if (index2bitboard(targ_square) & enemy_occ) {
          moves.addMove(init, targ_square);
          break;
        } else {
            moves.addMove(init, targ_square);
            walk = targ_square;
        }
      }
      else break; 
    }
    walk = init;
    //BR
    for (u8 count = 1; count < 9; ++count) {
      u8 targ_square = init - 7*count;
      u8 curr_file = file_of(walk);
      u8 targ_file = file_of(targ_square);

      if (targ_square < 64 && std::abs(int(curr_file) - int(targ_file)) < 2) {
        // valid square now check if there is a piece there
        if (index2bitboard(targ_square) & own_occ) break;
        else if (index2bitboard(targ_square) & enemy_occ) {
          moves.addMove(init, targ_square);
          break;
        } else {
            moves.addMove(init, targ_square);
            walk = targ_square;
        }
      }
      else break; 
    }
  }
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
