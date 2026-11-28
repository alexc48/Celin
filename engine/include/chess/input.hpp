#pragma once

#include <string>

#include "board.hpp"

u8 parseSquare(const std::string& text);

void getMove(std::string& curr, std::string& targ, const BoardState& board);
