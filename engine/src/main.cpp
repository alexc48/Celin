#include <iostream>
#include <string>

#include "chess/display.hpp"
#include "chess/board.hpp"
#include "chess/movegen.hpp"
#include "chess/move.hpp"
#include "chess/eval.hpp"

int main() {

  initDisplay();

  std::string fen;
  std::getline(std::cin, fen);

  BoardState board(fen);
  
  printBoard(board);
  printBoardState(board);

  MoveList moves;
  generateMoves(board, moves);

  std::cout << "Available moves: " << moves.count << "\n";
  printMoveList(moves);

  std::cout << "State Eval: " << evaluate(board) << '\n';

  if (moves.count == 0) return 0;
}