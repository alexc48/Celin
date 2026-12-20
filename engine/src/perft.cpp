#include <string>
#include <iostream>
#include <bit>
#include <string_view>

#include "chess/types.hpp"
#include "chess/movegen.hpp"
#include "chess/input.hpp"

u64 perft(const BoardState& board, int depth) {

    if (depth <= 0) return 1ULL;

    MoveList moves;
    generateMoves(board, moves);

    u64 nodes = 0;
    for (std::size_t i = 0; i < moves.count; ++i) {
        BoardState copy = board;    // leave the original untouched
        move(copy, moves.moves[i]); // play the move on the copy

        if (isSquareAttacked(static_cast<u8>(std::countr_zero(copy.pieces[opposite(copy.sideToMove)][KING])), copy.sideToMove, copy)) continue; //move leads to own king in check?. if yes, skip
        nodes += perft(copy, depth-1);
    }
    return nodes;
}

void perftDivide(const BoardState& board, int depth) {
    u64 total_nodes = 0;
    MoveList moves;
    generateMoves(board, moves);

    for (std::size_t i = 0; i < moves.count; ++i) {
        BoardState copy = board;
        move(copy, moves.moves[i]);
        const Move& mv = moves.moves[i];
        if (isSquareAttacked(static_cast<u8>(std::countr_zero(copy.pieces[opposite(copy.sideToMove)][KING])), copy.sideToMove, copy)) continue; //move leads to own king in check?. if yes, skip
        std::cout << squareToString(mv.curr_square) << squareToString(mv.targ_square);

        constexpr std::string_view PIECE_CHARS = "pnbrqk";
        if (mv.promotion_piece != NONE) std::cout << PIECE_CHARS[mv.promotion_piece];

        u64 nodes = perft(copy, depth-1);
        std::cout << ": " << nodes << '\n';
        total_nodes += nodes;
    }
    std::cout << "Nodes searched: " << total_nodes << '\n';
}

int main() {
    std::string fen;
    std::getline(std::cin, fen);

    BoardState board(fen);
    int depth = 0;
    std::cin >> depth;
    
    for (int i = 0; i <= depth; ++i) {
        std::cout << "Depth " << i << ": " << perft(board, i) << " nodes\n";
    }

    int perftDivideDepth = 0;
    std::cin >> perftDivideDepth;
    perftDivide(board, perftDivideDepth);
}