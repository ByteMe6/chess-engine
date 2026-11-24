#pragma once

#include <array>
#include <vector>

#include "piece.hpp"

class Board {
private:
    std::vector<std::vector<Piece>> squares;

public:
    Board();

    bool isInsideBoard(int row, int col) const;
    const Piece& at(int row, int col) const;
    Piece& at(int row, int col);
    std::array<int, 2> findKing(PieceColor color) const;
};
