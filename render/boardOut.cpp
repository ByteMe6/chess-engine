#include "render/boardOut.hpp"

#include <cctype>
#include <iostream>
#include <string>

void printBoard(const Board& board) {
    std::cout << "\n  a b c d e f g h" << std::endl;
    for (int row = 0; row < 8; row++) {
        std::string line = std::to_string(8 - row) + " ";
        for (int col = 0; col < 8; col++) {
            const Piece& piece = board.at(row, col);
            char symbol = piece.color == PieceColor::White
                ? (char)std::toupper((char)piece.name)
                : (char)std::tolower((char)piece.name);
            line += symbol;
            line += ' ';
        }
        std::cout << line + std::to_string(8 - row) << std::endl;
    }
    std::cout << "  a b c d e f g h\n" << std::endl;
}
