#include "gameRules.hpp"

#include "attacks.hpp"
#include "moveGenerator.hpp"

bool isMate(Position& position, PieceColor side) {
    return isInCheck(position.board, side) && !hasAnyLegalMove(position, side);
}

// stalemate - not in check, but every move would put the king in check
bool isStalemate(Position& position, PieceColor side) {
    return !isInCheck(position.board, side) && !hasAnyLegalMove(position, side);
}

bool isFiftyMoveRule(const Position& position) {
    return position.halfmoveClock >= 100;
}

bool isNotMaterial(const Position& position) {
    std::vector<FigureName> pieces;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            const Piece& piece = position.board.at(row, col);
            if (piece.name != FigureName::Empty && piece.name != FigureName::King) {
                pieces.push_back(piece.name);
            }
        }
    }

    if ((int)pieces.size() == 0) return true;
    if ((int)pieces.size() == 1 && (pieces[0] == FigureName::Bishop || pieces[0] == FigureName::Knight)) return true;
    return false;
}

bool isThreefoldRepetition(const std::string& currentFen, const std::vector<std::string>& history) {
    int count = 0;

    for (int i = 0; i < (int)history.size(); i++) {
        if (history[i] == currentFen) count++;
    }

    return count >= 3;
}
