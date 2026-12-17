#pragma once

#include <array>
#include <string>

#include "board.hpp"

class Position {
public:
    Board board;
    PieceColor currColor = PieceColor::White;
    std::string castleRights = "HAha";
    std::array<int, 2> enPassant = {-1, -1};
    int halfmoveClock = 0;
    int fullmoveNumber = 1;

    void removeCastleRight(char right);
    void removeRookRights(std::array<int, 2> coords);
};
