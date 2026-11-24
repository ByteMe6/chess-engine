#pragma once

#include "board.hpp"

// Does any piece of byColor attack the square (row, col)?
bool isSquareAttacked(const Board& board, int row, int col, PieceColor byColor);

// Is the king of `side` currently in check?
bool isInCheck(const Board& board, PieceColor side);
