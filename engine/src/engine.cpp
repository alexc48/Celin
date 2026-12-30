#include <climits>
#include <optional>

#include "chess/board.hpp"
#include "chess/move.hpp"
#include "chess/movegen.hpp"
#include "chess/eval.hpp"

constexpr int MATE = 100000;

int negaMax(const BoardState& board, int depth) {
    if (depth <= 0) return evaluate(board);
    int max = INT_MIN;
    MoveList moves;
    generateLegalMoves(board, moves);

    if (moves.count == 0) {
        if (!isKingInCheck(board, board.sideToMove)) return 0;
        else return -(MATE + depth);
    }
    for (std::size_t i = 0; i < moves.count; ++i) {
        BoardState copy = board;
        move(copy, moves.moves[i]);
        int score = -negaMax(copy, depth-1);
        if ( score > max) max = score;
    }
    return max;
}

std::optional<Move> rootNegaMax(const BoardState& board, int depth) {

    int max = INT_MIN;

    MoveList moves;
    generateLegalMoves(board, moves);

    Move bestMove;

    if (moves.count == 0) return std::nullopt;

    for (std::size_t i = 0; i < moves.count; ++i) {
        BoardState copy = board;
        move(copy, moves.moves[i]);
        int score = -negaMax(copy, depth-1);
        if ( score > max) {
            max = score;
            bestMove = moves.moves[i];
        }
    }
    return bestMove;
}