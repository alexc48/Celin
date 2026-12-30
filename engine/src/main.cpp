#include <iostream>
#include <string>

#include "chess/display.hpp"
#include "chess/board.hpp"
#include "chess/movegen.hpp"
#include "chess/move.hpp"
#include "chess/eval.hpp"
#include "chess/engine.hpp"
#include "chess/input.hpp"

int main() {

  initDisplay();

  std::string fen;
  std::getline(std::cin, fen);

  BoardState board(fen);
  
  printBoard(board);

  MoveList moves;
  generateMoves(board, moves);

  /* DEBUGGING
  printBoardState(board);
  std::cout << "Available moves: " << moves.count << "\n";
  printMoveList(moves);
  std::cout << "State Eval: " << evaluate(board) << '\n';
  */

  auto BestMove = rootNegaMax(board, 5);
  if (BestMove) {
    std::cout << "Best Move: " << squareToString(BestMove->curr_square) << squareToString(BestMove->targ_square) << '\n';
  }
}