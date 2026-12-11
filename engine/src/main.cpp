#include <iostream>
#include <random>
#include <string>

#include "chess/types.hpp"
#include "chess/display.hpp"
#include "chess/board.hpp"
#include "chess/movegen.hpp"
#include "chess/move.hpp"

int main() {

  std::random_device rd;
  std::mt19937 gen(rd());

  initDisplay();

  std::string fen;
  std::getline(std::cin, fen);

  BoardState board(fen);
  
  (board.sideToMove == WHITE) ? std::cout << "White To Move\n" : std::cout << "Black To Move\n";
  printBoard(board);

  MoveList moves;
  generateMoves(board, moves);

  std::cout << "Available moves: " << moves.count << "\n";
  printMoveList(moves);

  if (moves.count == 0) return 0;

  std::uniform_int_distribution<std::size_t> dist(0, moves.count - 1);
  printRandomMove(moves.moves[dist(gen)]);
}
