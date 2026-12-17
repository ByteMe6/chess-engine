#pragma once

#include <cstdint>

enum class FigureName : char {
    King = 'K',
    Queen = 'Q',
    Rook = 'R',
    Bishop = 'B',
    Knight = 'N',
    Pawn = 'P',
    Empty = ' '
};

enum class PieceColor : std::uint8_t {
    White,
    Black,
    None
};

constexpr PieceColor oppositeColor(PieceColor color) {
    return color == PieceColor::White ? PieceColor::Black : PieceColor::White;
}
