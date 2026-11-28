#include <string>
#include <iostream>
#include <cstdlib>

#include "chess/input.hpp"
#include "chess/board.hpp"
#include "chess/bitboard.hpp"

u8 parseSquare(const std::string& text) {
  if (text.length() != 2) return NO_SQUARE;

  int file = text[0] - 'a';
  int rank = text[1] - '1';
  if (file < 0 || file > 7 || rank < 0 || rank > 7) return NO_SQUARE;

  return sq(rank, file);
}

void getMove(std::string& curr, std::string& targ, const BoardState& board) {
  std::cout << "Move #" << board.fullMoveCount<< '\n';
  std::cout << ((board.sideToMove == WHITE) ? "Whites Move: " : "Blacks Move: ") << std::endl;
  if (!(std::cin >> curr >> targ)) {
    std::exit(0); 
  }
}