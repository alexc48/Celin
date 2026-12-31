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

  int depth;
  std::cout << "Engine Depth: ";
  std::cin >> depth;
  std::cin.ignore();

  while (true) {
    std::string fen;
    std::cout << "FEN: ";
    std::getline(std::cin, fen);

    BoardState board(fen);
    
    MoveList moves;
    generateLegalMoves(board, moves);

    /*
    printBoard(board);
    printBoardState(board);
    std::cout << "Available moves: " << moves.count << "\n";
    printMoveList(moves);
    std::cout << "State Eval: " << evaluate(board) << '\n';
    */

    auto BestMove = rootAlphaBeta(board, depth);
    if (BestMove) {
      std::cout << "Engines Move: " << squareToString(BestMove->curr_square) << squareToString(BestMove->targ_square) << '\n';
    }
  }
}