#include "board.hpp"

namespace {

int colorIndex(PieceColor color) {
    return color == PieceColor::Black ? 1 : 0;
}

int pieceIndex(FigureName name) {
    switch (name) {
        case FigureName::Pawn: return 0;
        case FigureName::Knight: return 1;
        case FigureName::Bishop: return 2;
        case FigureName::Rook: return 3;
        case FigureName::Queen: return 4;
        case FigureName::King: return 5;
        case FigureName::Empty: break;
    }
    return -1;
}

} // namespace

Board::Board()
    : squares{} {}

bool Board::isInsideBoard(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

const Piece& Board::at(int row, int col) const {
    return squares[row * 8 + col];
}

void Board::setPiece(int row, int col, const Piece& piece) {
    int square = row * 8 + col;
    Bitboard bit = Bitboard(1) << square;

    const Piece& old = squares[square];
    if (old.name != FigureName::Empty) {
        int oldColor = colorIndex(old.color);
        int oldPiece = pieceIndex(old.name);
        pieceBits[oldColor][oldPiece] &= ~bit;
        colorBits[oldColor] &= ~bit;
        allBits &= ~bit;
    }

    squares[square] = piece;

    if (piece.name != FigureName::Empty) {
        int newColor = colorIndex(piece.color);
        int newPiece = pieceIndex(piece.name);
        pieceBits[newColor][newPiece] |= bit;
        colorBits[newColor] |= bit;
        allBits |= bit;
    }
}

// where the king of this color stands
std::array<int, 2> Board::findKing(PieceColor color) const {
    Bitboard kings = piecesOf(color, FigureName::King);
    if (kings == 0) return {-1, -1}; // no king on the board

    int square = __builtin_ctzll(kings);
    return {square / 8, square % 8};
}

Bitboard Board::occupied() const {
    return allBits;
}

Bitboard Board::occupiedBy(PieceColor color) const {
    if (color == PieceColor::None) return 0;
    return colorBits[colorIndex(color)];
}

Bitboard Board::piecesOf(PieceColor color, FigureName name) const {
    if (color == PieceColor::None || name == FigureName::Empty) return 0;
    return pieceBits[colorIndex(color)][pieceIndex(name)];
}
