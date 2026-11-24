#pragma once

#include <string>

enum class FigureName : char {
    King = 'K',
    Queen = 'Q',
    Rook = 'R',
    Bishop = 'B',
    Knight = 'N',
    Pawn = 'P',
    Empty = ' '
};

using PieceColor = std::string; // "white" | "black" | " "
