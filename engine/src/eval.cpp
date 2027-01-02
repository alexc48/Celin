#include <bit>

#include "chess/board.hpp"
#include "chess/eval.hpp"

int evaluate(const BoardState& board) {
    int eval = 0;

    for (int color = 0; color < 2; ++color) {
        int sign = (board.sideToMove == color) ? 1 : -1;

        for (int piece = 0; piece < 6; ++piece) {
            Bitboard bb = board.pieces[color][piece];

            while (bb) {
                int square = std::countr_zero(bb);
                bb &= bb-1;

                int idx = (color == WHITE) ? square ^ 56 : square;
                int bonus = pieceSquare[piece][idx];
                
                // TODO: king middle and end game
                if (piece == KING) bonus = 0;

                eval += sign * (pieceVal[piece]+bonus);
            }
        }
    }
    return eval;
}