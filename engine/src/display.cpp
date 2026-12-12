#include <iostream>
#include <string>

#include "chess/display.hpp"
#include "chess/board.hpp"
#include "chess/types.hpp"
#include "chess/bitboard.hpp"
#include "chess/move.hpp"
#include "chess/input.hpp"



#ifdef _WIN32
#include <windows.h>
#endif


const std::string SYMBOLS[2][6] = {
  {"♙", "♘", "♗", "♖", "♕", "♔"},  // white
  {"♟", "♞", "♝", "♜", "♛", "♚"}   // black
};


void initDisplay() {
  #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
  #endif
}

void printBoard(const BoardState& board) {
  for (int rank = 7; rank >= 0; --rank) {
    std::cout << '\n';
    std::cout << rank+1 << ' ';
    for (int file = 0; file < 8; ++file) {
      PieceInfo p = getPieceType(board, sq_bb(rank, file));
      std::cout << (p.type == NONE ? "·" : SYMBOLS[p.color][p.type]) << ' ';
    }
  }
  std::cout << '\n';
  std::cout << "  a b c d e f g h\n";
}

void printBoardState(const BoardState& board) {
  (board.sideToMove == WHITE) ? std::cout << "White To Move\n" : std::cout << "Black To Move\n";

  if (board.blackCanCastleKingside) std::cout << "Black Can Castle King Side\n";
  if (board.blackCanCastleQueenside) std::cout << "Black Can Castle queen Side\n";
  if (board.whiteCanCastleKingside) std::cout << "White Can Castle King Side\n";
  if (board.whiteCanCastleQueenside) std::cout << "White Can Castle queen Side\n";

  if (board.enpassantSquare != NO_SQUARE) std::cout << "enpassant square: " << squareToString(board.enpassantSquare) << '\n';
  std::cout << "Half Moves: " << board.halfMoveCount << '\n';
  std::cout << "Full Moves: " << board.fullMoveCount << '\n';
}

void printRandomMove(const Move& move) {
  std::cout << "Random move: " <<  squareToString(move.curr_square) << " to "
            << squareToString(move.targ_square) << "\n";
}

void printMoveList(const MoveList& moves) {
  for (std::size_t i = 0; i < moves.count; ++i) {
    const Move& move = moves.moves[i];
    std::cout << "Move " << i << ": from " << squareToString(move.curr_square)
              << " to " << squareToString(move.targ_square) << "\n";
  }
}