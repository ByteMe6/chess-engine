#pragma once

#include <array>

#include "types.hpp"

struct Move {
    std::array<int, 2> from = {-1, -1};
    std::array<int, 2> to = {-1, -1};
    bool isCastling = false;
    std::array<int, 2> castlingRookFrom = {-1, -1};
    std::array<int, 2> castlingRookTo = {-1, -1};
    bool isEnPassant = false;
};
