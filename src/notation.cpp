#include "notation.hpp"

#include <stdexcept>

// "e2" -> {6, 4}, "a8" -> {0, 0}, "h1" -> {7, 7}
std::array<int, 2> translateCoords(const std::string& square) {
    if (square.size() < 2) {
        throw std::invalid_argument("Invalid square: " + square);
    }

    int col = square[0] - 'a';      // 'a' -> 0, 'h' -> 7
    int row = 8 - (square[1] - '0'); // '8' -> 0, '1' -> 7

    if (row < 0 || row > 7 || col < 0 || col > 7) {
        throw std::invalid_argument("Invalid square: " + square);
    }

    return {row, col};
}

// {6, 4} -> "e2"
std::string translateToNotation(std::array<int, 2> coords) {
    char letter = static_cast<char>('a' + coords[1]);
    int number = 8 - coords[0];
    return std::string(1, letter) + std::to_string(number);
}
