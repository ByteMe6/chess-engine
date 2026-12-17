#pragma once

#include <array>
#include <cstdint>

#include "piece.hpp"

using Bitboard = std::uint64_t;

class Board {
private:
    std::array<Piece, 64> squares;
    Bitboard pieceBits[2][6]{};
    Bitboard colorBits[2]{};
    Bitboard allBits = 0;

public:
    Board();

    bool isInsideBoard(int row, int col) const;
    const Piece& at(int row, int col) const;
    void setPiece(int row, int col, const Piece& piece);
    std::array<int, 2> findKing(PieceColor color) const;

    Bitboard occupied() const;
    Bitboard occupiedBy(PieceColor color) const;
    Bitboard piecesOf(PieceColor color, FigureName name) const;
};
