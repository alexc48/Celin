#include <optional>
#include <algorithm>

#include "chess/board.hpp"
#include "chess/move.hpp"
#include "chess/movegen.hpp"
#include "chess/eval.hpp"
#include "chess/types.hpp"
#include "chess/eval.hpp"
#include "chess/bitboard.hpp"

constexpr int MATE = 100000;
constexpr int INF = 1000000;

struct ScoredMove {
    Move move;
    int score;
};

void orderMoves(const BoardState& board, MoveList& moves) {

    const int flip = (board.sideToMove == WHITE) ? 56 : 0;
    ScoredMove scoredMoves[MoveList::MAX_MOVES];

    for (std::size_t i = 0; i < moves.count; ++i) {

        PieceInfo attacker = getPieceType(board, index2bitboard(moves.moves[i].curr_square));
        PieceInfo victim = getPieceType(board, index2bitboard(moves.moves[i].targ_square));

        int attackerVal = (attacker.type==KING) ? 1000 : pieceVal[attacker.type];
        int victimVal = (victim.type == NONE) ? 0 : pieceVal[victim.type];
        int promotionVal = (moves.moves[i].promotion_piece == NONE) ? 0 : pieceVal[moves.moves[i].promotion_piece];

        if (victim.type != NONE) {
            int diff = victimVal*10 - attackerVal;
            diff += promotionVal*10;
            scoredMoves[i] = {moves.moves[i], diff};
        }
        else if (moves.moves[i].promotion_piece != NONE) {
            int diff = promotionVal*10;
            scoredMoves[i] = {moves.moves[i], diff};
        }
        else {
            int diff = pieceSquare[attacker.type][moves.moves[i].targ_square ^ flip] - pieceSquare[attacker.type][moves.moves[i].curr_square ^ flip];
            scoredMoves[i] = {moves.moves[i], diff};
        }
    }

    std::sort(scoredMoves, scoredMoves+moves.count, [](const auto& l, const auto& r) {return l.score > r.score;});
    for (std::size_t i = 0; i < moves.count; ++i) {
        moves.moves[i] = std::move(scoredMoves[i].move);
    }
}

int quisce(const BoardState& board, int alpha, int beta, int& ABcalls) {
    int static_eval = evaluate(board);

    // Stand Pat
    int best_value = static_eval;
    if (best_value >= beta) return best_value;
    if (best_value > alpha) alpha = best_value;

    MoveList moves;
    generateLegalMoves(board, moves);
    orderMoves(board, moves);

    // only check captures, promotions, and en passant
    for (size_t i = 0; i < moves.count; ++i) {

        PieceInfo victim = getPieceType(board, index2bitboard(moves.moves[i].targ_square));

        if (victim.type != NONE || moves.moves[i].promotion_piece != NONE || moves.moves[i].move_type == EN_PASSANT) {
            BoardState copy = board;
            move(copy, moves.moves[i]);
            int score = -quisce(copy, -beta, -alpha, ABcalls);
            ABcalls++;

            if (score >= beta) return score;
            if (score > best_value) best_value = score;
            if (score > alpha) alpha = score;
        }
    }
    return best_value;
}

int negaMax(const BoardState& board, int depth) {
    if (depth <= 0) return evaluate(board);
    int max = -INF;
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

    int max = -INF;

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

int alphaBeta(const BoardState& board, int depth, int alpha, int beta, int& ABcalls) {

    if (depth <= 0) return quisce(board, alpha, beta, ABcalls);

    int max = -INF;
    MoveList moves;
    generateLegalMoves(board, moves);

    if (moves.count == 0) {
        if (!isKingInCheck(board, board.sideToMove)) return 0;
        else return -(MATE + depth);
    }

    orderMoves(board, moves);

    for (std::size_t i = 0; i < moves.count; ++i) {
        BoardState copy = board;
        move(copy, moves.moves[i]);
        int score = -alphaBeta(copy, depth-1, -beta, -alpha, ABcalls);
        ABcalls++;
        if (score > alpha) alpha = score; // raise the guarentee
        if ( score > max) {
            max = score; // track the best score
        }
        
        if (alpha >= beta) return max; // cutoff
    }
    return max;
}

std::optional<Move> rootAlphaBeta(const BoardState& board, int depth, int& ABcalls) {

    int max = -INF;
    int alpha = -INF;
    int beta = INF;

    MoveList moves;
    generateLegalMoves(board,moves); 

    if (moves.count == 0) return std::nullopt;

    orderMoves(board, moves);

    Move bestMove;

    for (std::size_t i = 0; i < moves.count; ++i) {
        BoardState copy = board;
        move(copy, moves.moves[i]);
        int score = -alphaBeta(copy, depth-1, -beta, -alpha, ABcalls);
        ABcalls++;
        if (score > alpha) alpha = score; // raise the guarentee
        if ( score > max) {
            max = score; // track the best score
            bestMove = moves.moves[i];
        }
    }
    return bestMove;
}