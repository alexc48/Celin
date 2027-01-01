#include <bit>

#include "chess/board.hpp"
#include "chess/eval.hpp"

int evaluate(const BoardState& board) {
    int eval = 0;

    for (int color = 0; color < 2; ++color) {
        for (int piece = 0; piece < 6; ++piece) {
            int material = std::popcount(board.pieces[color][piece]) * pieceVal[piece];
            if (color == board.sideToMove) eval += material;
            else eval -= material;
        }
    }
    return eval;
}