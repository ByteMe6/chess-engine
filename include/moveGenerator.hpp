#pragma once

#include <array>
#include <vector>

#include "move.hpp"
#include "position.hpp"

// Pseudo-legal moves for the piece standing on `from`.
// Castling is included unless withCastling is false.
std::vector<Move> getPossibleMoves(const Position& position, std::array<int, 2> from, bool withCastling = true);

// Would this move leave the moving side's king in check?
// Puts the piece on the board, checks, then puts everything back.
bool wouldBeInCheck(Position& position, const Move& move);

bool hasAnyLegalMove(Position& position, PieceColor side);
