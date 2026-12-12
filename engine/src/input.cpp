#include <string>

#include "chess/input.hpp"

#include "chess/bitboard.hpp"

u8 parseSquare(const std::string& text) {
  if (text.length() != 2) return NO_SQUARE;

  int file = text[0] - 'a';
  int rank = text[1] - '1';
  if (file < 0 || file > 7 || rank < 0 || rank > 7) return NO_SQUARE;

  return sq(rank, file);
}

std::string squareToString(u8 square) {
  if (square >= 64) return "??";
  int rank = rank_of(square);
  int file = file_of(square);
  return std::string(1, static_cast<char>('a' + file)) + std::to_string(rank + 1);
}
