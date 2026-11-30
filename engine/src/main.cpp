#include <iostream>
#include <string>
#include <random>

#include "chess/types.hpp"
#include "chess/bitboard.hpp"
#include "chess/display.hpp"
#include "chess/input.hpp"
#include "chess/board.hpp"
#include "chess/movegen.hpp"
#include "chess/move.hpp"

int main() {

  std::random_device rd;
  std::mt19937 gen(rd());

  initDisplay(); 

  BoardState board;

  while (true) {

  clear();

  MoveList moves;
  generateMoves(board, moves);

  Move random_move;
  if (moves.count > 0) {
    std::uniform_int_distribution<std::size_t> dist(0, moves.count - 1);
    random_move = moves.moves[dist(gen)];
    printRandomMove(random_move);
  }

  for (std::size_t i = 0; i < moves.count; ++i) {
    const Move& move = moves.moves[i];
    std::cout << "Move " << i << ": from " << squareToString(move.curr_square)
              << " to " << squareToString(move.targ_square) << "\n";
  }

  printBoard(board);
  std::string curr, targ;
  getMove(curr, targ, board);

  u8 from = parseSquare(curr);
  u8 to = parseSquare(targ);

  if (curr.empty()) {
    from = random_move.curr_square;
    to = random_move.targ_square;
  }

  if (from == NO_SQUARE || to == NO_SQUARE || from == to) {
    clear();
    printBoard(board);
    continue;
  }

  move(board, index2bitboard(from), index2bitboard(to));

  clear();
  printBoard(board);    

  }
}