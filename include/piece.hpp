#pragma once

#include "types.hpp"

struct Piece {
    FigureName name;
    PieceColor color;

    constexpr Piece() : name(FigureName::Empty), color(PieceColor::None) {}
    constexpr Piece(FigureName name, PieceColor color) : name(name), color(color) {}
};
