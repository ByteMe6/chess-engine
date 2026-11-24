#include "attacks.hpp"

// Attacks are pure geometry and deliberately do NOT use the move generator.
// In particular a pawn's forward push is not an attack, only its diagonals are.

namespace {

PieceColor oppositeColor(PieceColor color) {
    return color == "white" ? "black" : "white";
}

bool isSlidingPieceThatMatches(FigureName name, int rowStep, int colStep) {
    bool orthogonal = rowStep == 0 || colStep == 0;
    bool diagonal = rowStep != 0 && colStep != 0;

    if (name == FigureName::Queen) return true;
    if (name == FigureName::Rook) return orthogonal;
    if (name == FigureName::Bishop) return diagonal;
    return false;
}

} // namespace

bool isSquareAttacked(const Board& board, int row, int col, PieceColor byColor) {
    // Pawns attack diagonally.
    int pawnDir = byColor == "white" ? -1 : 1;
    int pawnRow = row - pawnDir;
    for (int pawnCol : {col - 1, col + 1}) {
        if (!board.isInsideBoard(pawnRow, pawnCol)) continue;
        const Piece& piece = board.at(pawnRow, pawnCol);
        if (piece.name == FigureName::Pawn && piece.color == byColor) return true;
    }

    // Knights jump.
    const std::array<std::array<int, 2>, 8> knightJumps = {{
        {-2, -1}, {-2, 1}, {2, -1}, {2, 1},
        {-1, -2}, {-1, 2}, {1, -2}, {1, 2},
    }};
    for (const auto& jump : knightJumps) {
        int r = row + jump[0];
        int c = col + jump[1];
        if (!board.isInsideBoard(r, c)) continue;
        const Piece& piece = board.at(r, c);
        if (piece.name == FigureName::Knight && piece.color == byColor) return true;
    }

    // Kings attack adjacent squares.
    for (int rowStep = -1; rowStep <= 1; rowStep++) {
        for (int colStep = -1; colStep <= 1; colStep++) {
            if (rowStep == 0 && colStep == 0) continue;
            int r = row + rowStep;
            int c = col + colStep;
            if (!board.isInsideBoard(r, c)) continue;
            const Piece& piece = board.at(r, c);
            if (piece.name == FigureName::King && piece.color == byColor) return true;
        }
    }

    // Sliding pieces: walk each ray until something blocks it.
    const std::array<std::array<int, 2>, 8> directions = {{
        {-1, 0}, {1, 0}, {0, -1}, {0, 1},
        {-1, -1}, {-1, 1}, {1, -1}, {1, 1},
    }};
    for (const auto& direction : directions) {
        int rowStep = direction[0];
        int colStep = direction[1];
        int r = row + rowStep;
        int c = col + colStep;

        while (board.isInsideBoard(r, c)) {
            const Piece& piece = board.at(r, c);
            if (piece.name != FigureName::Empty) {
                if (piece.color == byColor && isSlidingPieceThatMatches(piece.name, rowStep, colStep)) {
                    return true;
                }
                break; // any piece, friend or foe, blocks the ray
            }
            r += rowStep;
            c += colStep;
        }
    }

    return false;
}

bool isInCheck(const Board& board, PieceColor side) {
    std::array<int, 2> king = board.findKing(side);
    if (king[0] == -1) return false; // no king - nothing to check

    return isSquareAttacked(board, king[0], king[1], oppositeColor(side));
}
