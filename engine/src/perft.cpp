#include <string>
#include <iostream>
#include <bit>

#include "chess/types.hpp"
#include "chess/movegen.hpp"

u64 perft(const BoardState& board, int depth) {

    if (depth == 0) return 1ULL;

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

int main() {
    std::string fen;
    std::getline(std::cin, fen);

    BoardState board(fen);
    int depth = 0;
    std::cin >> depth;
    
    for (int i = 0; i <= depth; ++i) {
        std::cout << "Depth " << i << ": " << perft(board, i) << " nodes\n";
    }
}