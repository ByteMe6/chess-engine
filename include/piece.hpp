#pragma once

#include "types.hpp"

struct Piece {
    FigureName name;
    PieceColor color;

    Piece() : name(FigureName::Empty), color(" ") {}
    Piece(FigureName name, PieceColor color) : name(name), color(color) {}
};
