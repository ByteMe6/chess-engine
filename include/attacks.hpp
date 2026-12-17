#pragma once

#include <cstdint>

#include "board.hpp"

// Precomputed / bitboard attack helpers.
Bitboard knightAttacks(int square);
Bitboard kingAttacks(int square);
Bitboard pawnAttacks(int square, PieceColor color);
Bitboard rookAttacks(int square, Bitboard occupancy);
Bitboard bishopAttacks(int square, Bitboard occupancy);
Bitboard queenAttacks(int square, Bitboard occupancy);

// Does any piece of byColor attack the square (row, col)?
bool isSquareAttacked(const Board& board, int row, int col, PieceColor byColor);

// Is the king of `side` currently in check?
bool isInCheck(const Board& board, PieceColor side);
