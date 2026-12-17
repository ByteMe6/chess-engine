#pragma once

#include <array>
#include <cstdint>

#include "piece.hpp"

using Bitboard = std::uint64_t;

// Index of the least/most significant set bit. Undefined for 0.
// Portable de Bruijn implementation: no compiler-specific intrinsics.
inline int lsbIndex(Bitboard bits) {
    static constexpr int table[64] = {
        0, 1, 48, 2, 57, 49, 28, 3, 61, 58, 50, 42, 38, 29, 17, 4,
        62, 55, 59, 36, 53, 51, 43, 22, 45, 39, 33, 30, 24, 18, 12, 5,
        63, 47, 56, 27, 60, 41, 37, 16, 54, 35, 52, 21, 44, 32, 23, 11,
        46, 26, 40, 15, 34, 20, 31, 10, 25, 14, 19, 9, 13, 8, 7, 6
    };
    Bitboard isolated = bits & (~bits + 1);
    return table[(isolated * 0x03f79d71b4cb0a89ULL) >> 58];
}

inline int msbIndex(Bitboard bits) {
    Bitboard reversed = bits;
    reversed = ((reversed >> 1) & 0x5555555555555555ULL) | ((reversed & 0x5555555555555555ULL) << 1);
    reversed = ((reversed >> 2) & 0x3333333333333333ULL) | ((reversed & 0x3333333333333333ULL) << 2);
    reversed = ((reversed >> 4) & 0x0F0F0F0F0F0F0F0FULL) | ((reversed & 0x0F0F0F0F0F0F0F0FULL) << 4);
    reversed = ((reversed >> 8) & 0x00FF00FF00FF00FFULL) | ((reversed & 0x00FF00FF00FF00FFULL) << 8);
    reversed = ((reversed >> 16) & 0x0000FFFF0000FFFFULL) | ((reversed & 0x0000FFFF0000FFFFULL) << 16);
    reversed = (reversed >> 32) | (reversed << 32);
    return 63 - lsbIndex(reversed);
}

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
