#include "board.hpp"

Board::Board()
    : squares(8, std::vector<Piece>(8, Piece())) {}

bool Board::isInsideBoard(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

const Piece& Board::at(int row, int col) const {
    return squares[row][col];
}

Piece& Board::at(int row, int col) {
    return squares[row][col];
}

// where the king of this color stands
std::array<int, 2> Board::findKing(PieceColor color) const {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            const Piece& piece = squares[row][col];
            if (piece.name == FigureName::King && piece.color == color) {
                return {row, col};
            }
        }
    }
    return {-1, -1}; // no king on the board
}
