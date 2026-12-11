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

  std::string FEN_pieces, FEN_to_move, FEN_castling_rights,
              FEN_enpassant_square, FEN_half_move, FEN_full_move;
  std::cin >> FEN_pieces >> FEN_to_move >> FEN_castling_rights
           >> FEN_enpassant_square >> FEN_half_move >> FEN_full_move;

  std::cout << "Pieces: " << FEN_pieces << '\n'
            << "Side to move: " << FEN_to_move << '\n'
            << "Castling Rights: " << FEN_castling_rights << '\n'
            << "Enpassant square: " << FEN_enpassant_square << '\n'
            << "Half Moves: " << FEN_full_move << '\n'
            << "Full Moves: " << FEN_half_move << '\n';

  BoardState board;
  printBoard(board);

  MoveList moves;
  generateMoves(board, moves);

  std::cout << "Available moves: " << moves.count << "\n";
  printMoveList(moves);

  if (moves.count == 0) return 0;

  std::uniform_int_distribution<std::size_t> dist(0, moves.count - 1);
  printRandomMove(moves.moves[dist(gen)]);
}
