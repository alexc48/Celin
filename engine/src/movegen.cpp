#include <bit>
#include <cstdlib>

#include "chess/movegen.hpp"

#include "chess/bitboard.hpp"
#include "chess/board.hpp"
#include "chess/move.hpp"
#include "chess/types.hpp"

static u8 firstBlocker(u8 from, int offset, Bitboard occ) {
  int prev = from;

  while (true) {
    int targ = prev + offset;
    if (targ < 0 || targ >= 64) break;
    if (std::abs(int(file_of(static_cast<u8>(prev))) - int(file_of(static_cast<u8>(targ)))) > 1) break;
    if (index2bitboard(static_cast<u8>(targ)) & occ) return static_cast<u8>(targ);
    prev = targ;
  }
  return NO_SQUARE;
}

bool isSquareAttacked(u8 sq, Color by, const BoardState& board) {

  Bitboard occ = occupancy(board, by) | occupancy(board, opposite(by));

  const int rank = rank_of(sq);
  const int file = file_of(sq);

  //pawns
  if (by == WHITE) {
    if (rank != 0) { 
      if (file != 0) { 
        if (board.pieces[WHITE][PAWN] & index2bitboard(sq - 9)) return true;
      } 
      if (file != 7) { 
        if (board.pieces[WHITE][PAWN] & index2bitboard(sq - 7)) return true;  
      }
    } 
  }
  else { 
    if (rank != 7) {
      if (file != 0) {
        if (board.pieces[BLACK][PAWN] & index2bitboard(sq + 7)) return true;
      } 
      if (file != 7) {
        if (board.pieces[BLACK][PAWN] & index2bitboard(sq + 9)) return true;  
      }
    }
  }

  //knights
  constexpr int KNIGHT_ATTACKS[8][2] = {
    {2,1}, {1,2}, {-1,2}, {-2,1}, 
    {-2,-1}, {-1, -2}, {1, -2}, {2, -1}
  };

  for (int i = 0; i < 8; ++i) {
    u8 targ_square = sq + static_cast<u8>((KNIGHT_ATTACKS[i][0]*8) + KNIGHT_ATTACKS[i][1]);
    u8 targ_file = file_of(targ_square);
    if (targ_square < 64 && std::abs(int(targ_file) - int(file)) <= 2){
      if (index2bitboard(targ_square) & board.pieces[by][KNIGHT]) return true;
    }
  }

  //king
  constexpr int KING_OFFSETS[8] = {-9, -8, -7, 1, -1, 9, 8, 7 };
  for (int off : KING_OFFSETS) {
    int targ_square = sq + off;
    if (targ_square < 0 || targ_square >= 64) continue;
    if (std::abs(int(file) - int(file_of(static_cast<u8>(targ_square)))) > 1) continue;
    if (index2bitboard(static_cast<u8>(targ_square)) & board.pieces[by][KING]) return true;
  }


  //bishops

  constexpr int BISHOP_DIRECTIONS[4] = {-9, 7, 9, -7}; // BL, TL, TR, BR

  for (auto dir : BISHOP_DIRECTIONS) {
    u8 blocker = firstBlocker(sq, dir, occ);
    if (blocker != NO_SQUARE) {
      PieceInfo info = getPieceType(board, index2bitboard(blocker));
      if (info.type == BISHOP && info.color == by) return true;
    }
  }

  //rook

  constexpr int ROOK_DIRECTIONS[4] = {-1, 1,8,-8}; // L,R,U,D
  for (auto dir : ROOK_DIRECTIONS) {
    u8 blocker = firstBlocker(sq,dir,occ);
    if (blocker != NO_SQUARE) {
      PieceInfo info = getPieceType(board, index2bitboard(blocker));
      if (info.type == ROOK && info.color == by) return true;
    }
  }

  constexpr int QUEEN_DIRECTIONS[8] = {-1, 1, 8, -8, -9, 7, 9, -7}; // L,R,U,D,BL,TL,TR,BR
  for (auto dir : QUEEN_DIRECTIONS) {
    u8 blocker = firstBlocker(sq, dir, occ);
    if (blocker != NO_SQUARE) {
      PieceInfo info = getPieceType(board, index2bitboard(blocker));
      if (info.type == QUEEN && info.color == by) return true;
    }
  }

  return false;
}

bool isKingInCheck(const BoardState& board, Color color) {
  return (isSquareAttacked(static_cast<u8>(std::countr_zero(board.pieces[color][KING])), opposite(color), board));
}

// Each generator handles one piece type for either color.
// ---- Pawns ----

static void addPawnMove(u8 from, u8 to, MoveList& moves) {
  if (rank_of(to) == 0 || rank_of(to) == 7) {
    moves.addMove(from, to, QUEEN);
    moves.addMove(from, to, ROOK);
    moves.addMove(from, to, BISHOP);
    moves.addMove(from, to, KNIGHT);
  }
  else moves.addMove(from, to);
}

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
      addPawnMove(curr_square, forward_square, moves);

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
      if ((index2bitboard(left_capture_square) & enemy_occ))
        addPawnMove(curr_square, left_capture_square, moves);
      else if (left_capture_square == board.enpassantSquare) 
        moves.addMove(curr_square, left_capture_square, NONE, EN_PASSANT);
    }
    if (curr_file != 7) {
      u8 right_capture_square = static_cast<u8>(forward_square+1);
      if ((index2bitboard(right_capture_square) & enemy_occ))
        addPawnMove(curr_square, right_capture_square, moves);
      else if (right_capture_square == board.enpassantSquare)
        moves.addMove(curr_square, right_capture_square, NONE, EN_PASSANT);
    }
  }
}

// ---- Leapers ----

static void generateKnightMoves(const BoardState& board, Color color, MoveList& moves) {

  Bitboard own_occ = occupancy(board, color);

  Bitboard knights = board.pieces[color][KNIGHT];

  constexpr int KNIGHT_ATTACKS[8][2] = {
    {2,1}, {1,2}, {-1,2}, {-2,1}, 
    {-2,-1}, {-1, -2}, {1, -2}, {2, -1}
  };

  while (knights != 0) {

    u8 curr_square = static_cast<u8>(std::countr_zero(knights));
    knights &= knights - 1;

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
  Bitboard occ = own_occ | occupancy(board, opposite(color));

  Bitboard king = board.pieces[color][KING];

  if (!king) return;
  u8 curr_square = static_cast<u8>(std::countr_zero(king));

  for (int off : KING_OFFSETS) {
    int targ_square = curr_square + off;
    if (targ_square < 0 || targ_square >= 64) continue;
    if (std::abs(int(file_of(curr_square)) - int(file_of(static_cast<u8>(targ_square)))) > 1) continue;
    if (own_occ & index2bitboard(static_cast<u8>(targ_square))) continue;
    if (isSquareAttacked(static_cast<u8>(targ_square), opposite(color), board)) continue;

    moves.addMove(curr_square, static_cast<u8>(targ_square)); 
  }

  if (color == WHITE) {
    if (board.whiteCanCastleKingside) { // f1, g1 must be empty
      if (!(index2bitboard(F1) & occ) && !(index2bitboard(G1) & occ)) { // e1,f1,g1 must not be attacked
        if (!isSquareAttacked(E1, BLACK, board) && !isSquareAttacked(F1, BLACK, board) && !isSquareAttacked(G1, BLACK, board)) 
          moves.addMove(E1, G1, NONE, CASTLE);
      }
    }
    if (board.whiteCanCastleQueenside) { // b1, c1, d1 must be empty
      if (!(index2bitboard(B1) & occ) && !(index2bitboard(C1) & occ) && !(index2bitboard(D1) & occ))  { // e1, d1, c1 must not be attacked
        if (!isSquareAttacked(E1, BLACK, board) && !isSquareAttacked(D1, BLACK, board) && !isSquareAttacked(C1, BLACK, board)) 
          moves.addMove(E1, C1, NONE, CASTLE);
      }
    }
  } else { // BLACK
      if (board.blackCanCastleKingside) { // f8, g8 must be empty
        if (!(index2bitboard(F8) & occ) && !(index2bitboard(G8) & occ)) { // e8,f8,g8 must not be attacked
          if (!isSquareAttacked(E8, WHITE, board) && !isSquareAttacked(F8, WHITE, board) && !isSquareAttacked(G8, WHITE, board)) 
            moves.addMove(E8, G8, NONE, CASTLE);       
        }
      }
      if (board.blackCanCastleQueenside) { // b8, c8, d8 must be empty
        if (!(index2bitboard(B8) & occ) && !(index2bitboard(C8) & occ) && !(index2bitboard(D8) & occ))  { // e8, d8, c8 must not be attacked
          if (!isSquareAttacked(E8, WHITE, board) && !isSquareAttacked(D8, WHITE, board) && !isSquareAttacked(C8, WHITE, board)) 
            moves.addMove(E8, C8, NONE, CASTLE);
        }
      }
  }
}

// ---- Sliders ----

static void slide(u8 from, int offset, Bitboard own_occ, Bitboard enemy_occ, MoveList& moves) {
  int prev = from;

  while (true) {
    int targ = prev + offset;

    if (targ < 0 || targ >= 64) break;
    if (std::abs(int(file_of(static_cast<u8>(prev))) - int(file_of(static_cast<u8>(targ)))) > 1) break;

    Bitboard targ_bb = index2bitboard(static_cast<u8>(targ));
    if (targ_bb & own_occ) break;

    moves.addMove(from, static_cast<u8>(targ));
    if (targ_bb & enemy_occ) break;

    prev = targ;
  }
}

static void generateBishopMoves(const BoardState& board, Color color, MoveList& moves) {

  constexpr int BISHOP_DIRECTIONS[4] = {-9, 7, 9, -7}; // BL, TL, TR, BR

  Bitboard enemy_occ = occupancy(board, opposite(color));
  Bitboard own_occ = occupancy(board, color);

  Bitboard bishops = board.pieces[color][BISHOP];

  while (bishops != 0) {
    u8 init = static_cast<u8>(std::countr_zero(bishops));
    bishops &= bishops-1;

    for (int dir : BISHOP_DIRECTIONS) {
      slide(init, dir, own_occ, enemy_occ, moves);
    }
  }
}

static void generateRookMoves(const BoardState& board, Color color, MoveList& moves) {
  
  constexpr int ROOK_DIRECTIONS[4] = {-1, 1, 8, -8}; //L, R, U, D

  Bitboard enemy_occ = occupancy(board, opposite(color));
  Bitboard own_occ = occupancy(board, color);

  Bitboard rooks = board.pieces[color][ROOK];

  while (rooks != 0) {
    u8 init = static_cast<u8>(std::countr_zero(rooks));
    rooks &= rooks-1;

    for (int dir : ROOK_DIRECTIONS) {
      slide(init, dir, own_occ, enemy_occ, moves);
    }
  }
}

static void generateQueenMoves(const BoardState& board, Color color, MoveList& moves) {
  
  constexpr int QUEEN_DIRECTIONS[8] = {-1, 1, 8, -8, -9, 7, 9, -7}; // L,R,U,D,BL,TL,TR,BR

  Bitboard enemy_occ = occupancy(board, opposite(color));
  Bitboard own_occ = occupancy(board, color);

  Bitboard queens = board.pieces[color][QUEEN];

  while (queens != 0) {
    u8 init = static_cast<u8>(std::countr_zero(queens));
    queens &= queens-1;

    for (int dir : QUEEN_DIRECTIONS) {
      slide(init, dir, own_occ, enemy_occ, moves);
    }
  }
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

void generateLegalMoves(const BoardState& board, MoveList& legal) {
    MoveList pseudo;
    generateMoves(board, pseudo);

    legal.count = 0;
    for (std::size_t i = 0; i < pseudo.count; ++i) {
        BoardState copy = board;
        move(copy, pseudo.moves[i]);
        if (!isKingInCheck(copy, board.sideToMove))   // the side that just moved
            legal.moves[legal.count++] = pseudo.moves[i];
    }
}