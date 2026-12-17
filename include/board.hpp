#pragma once

#include <array>
#include <cstdint>

#if defined(_MSC_VER)
#include <intrin.h>
#endif

#include "piece.hpp"

using Bitboard = std::uint64_t;

// Index of the least/most significant set bit. Undefined for 0.
inline int lsbIndex(Bitboard bits) {
#if defined(_MSC_VER)
    unsigned long index;
    _BitScanForward64(&index, bits);
    return static_cast<int>(index);
#else
    return __builtin_ctzll(bits);
#endif
}

inline int msbIndex(Bitboard bits) {
#if defined(_MSC_VER)
    unsigned long index;
    _BitScanReverse64(&index, bits);
    return static_cast<int>(index);
#else
    return 63 - __builtin_clzll(bits);
#endif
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
