#include <iostream>
#include <string>

#include "chess/types.hpp"
#include "chess/bitboard.hpp"
#include "chess/display.hpp"
#include "chess/input.hpp"
#include "chess/board.hpp"

int main() {

  initDisplay(); 
  clear();
  BoardState board;
  printBoard(board);

  while (true) {
    std::string curr, targ;
    getMove(curr, targ, board);

    u8 from = parseSquare(curr);
    u8 to = parseSquare(targ);

    if (from == NO_SQUARE || to == NO_SQUARE || from == to) {
      clear();
      printBoard(board);
      std::cout << "invalid input: expected two different squares, e.g. e2 e4\n";
      continue;
    }

    // TODO: once generateMoves works, only play moves found in its MoveList
    move(board, index2bitboard(from), index2bitboard(to));
    
    clear();
    printBoard(board);
  }
}