#pragma once

#include <string>

#include "board.hpp"

u8 parseSquare(const std::string& text);
std::string squareToString(u8 square);

void getMove(std::string& curr, std::string& targ, const BoardState& board);
