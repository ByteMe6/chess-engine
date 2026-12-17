#include "game.hpp"

#include <cctype>

#include "fen.hpp"
#include "gameRules.hpp"
#include "moveGenerator.hpp"
#include "notation.hpp"

Game::Game(const std::string& fen) {
    loadFen(fen);
}

void Game::loadFen(const std::string& fen) {
    ::loadFen(currentPosition, fen);

    positionHistory.clear();
    promotionPending = {-1, -1};
    gameOver = false;
    positionHistory.push_back(toFen(false));
    checkGameOver();
}

std::string Game::toFen(bool withCounters) const {
    return ::toFen(currentPosition, withCounters);
}

std::vector<Move> Game::getPossibleMoves(std::array<int, 2> from, bool withCastling) const {
    return ::getPossibleMoves(currentPosition, from, withCastling);
}

Piece Game::pieceAt(int row, int col) const {
    return currentPosition.board.at(row, col);
}

const Board& Game::board() const {
    return currentPosition.board;
}

bool Game::isGameOver() const {
    return gameOver;
}

bool Game::isMate(PieceColor side) {
    return ::isMate(currentPosition, side);
}

bool Game::isStalemate(PieceColor side) {
    return ::isStalemate(currentPosition, side);
}

void Game::doAMove(const Move& move) {
    if (!move.isCastling && wouldBeInCheck(currentPosition, move)) return;

    int fromRow = move.from[0];
    int fromCol = move.from[1];
    int toRow = move.to[0];
    int toCol = move.to[1];

    const Piece piece = currentPosition.board.at(fromRow, fromCol);

    bool isCapture = !move.isCastling
        && (currentPosition.board.at(toRow, toCol).name != FigureName::Empty || move.isEnPassant);

    if (move.isEnPassant) {
        currentPosition.board.setPiece(fromRow, toCol, Piece());
    }

    if (move.isCastling) {
        int rookCol = move.castlingRookFrom[1];
        int kingTarget = rookCol > fromCol ? 6 : 2;
        int rookTarget = rookCol > fromCol ? 5 : 3;

        currentPosition.board.setPiece(fromRow, fromCol, Piece());
        currentPosition.board.setPiece(move.castlingRookFrom[0], move.castlingRookFrom[1], Piece());
        currentPosition.board.setPiece(fromRow, kingTarget, Piece(FigureName::King, piece.color));
        currentPosition.board.setPiece(fromRow, rookTarget, Piece(FigureName::Rook, piece.color));
    } else {
        currentPosition.board.setPiece(fromRow, fromCol, Piece());
        currentPosition.board.setPiece(toRow, toCol, piece);
    }

    currentPosition.enPassant = {-1, -1};
    if (piece.name == FigureName::Pawn && (fromRow - toRow == 2 || toRow - fromRow == 2)) {
        currentPosition.enPassant = {(fromRow + toRow) / 2, toCol};
    }

    if (piece.name == FigureName::King) {
        std::string keptRights = "";
        for (int i = 0; i < (int)currentPosition.castleRights.size(); i++) {
            bool isWhiteRight = std::isupper(currentPosition.castleRights[i]) != 0;
            if ((piece.color == PieceColor::White) != isWhiteRight) keptRights += currentPosition.castleRights[i];
        }
        currentPosition.castleRights = keptRights;
    }
    currentPosition.removeRookRights(move.from);
    currentPosition.removeRookRights(move.to);

    currentPosition.halfmoveClock = piece.name == FigureName::Pawn || isCapture
        ? 0
        : currentPosition.halfmoveClock + 1;
    if (piece.color == PieceColor::Black) currentPosition.fullmoveNumber++;

    currentPosition.currColor = currentPosition.currColor == PieceColor::White ? PieceColor::Black : PieceColor::White;

    if (piece.name == FigureName::Pawn && (toRow == 0 || toRow == 7)) {
        promotionPending = {toRow, toCol};
        return;
    }

    positionHistory.push_back(toFen(false));
    checkGameOver();
}

void Game::promote(FigureName name) {
    if (promotionPending[0] == -1) return;

    if (name != FigureName::Queen && name != FigureName::Rook && name != FigureName::Bishop && name != FigureName::Knight) {
        return;
    }

    PieceColor color = currentPosition.board.at(promotionPending[0], promotionPending[1]).color;
    currentPosition.board.setPiece(promotionPending[0], promotionPending[1], Piece(name, color));
    promotionPending = {-1, -1};

    positionHistory.push_back(toFen(false));
    checkGameOver();
}

void Game::checkGameOver() {
    if (::isMate(currentPosition, currentPosition.currColor)) {
        gameOver = true;
    } else if (::isStalemate(currentPosition, currentPosition.currColor)
               || ::isNotMaterial(currentPosition)
               || ::isThreefoldRepetition(toFen(false), positionHistory)
               || ::isFiftyMoveRule(currentPosition)) {
        gameOver = true;
    }
}

// takes a move in chess notation like ("e2", "e4") and applies it on the board
void Game::makeMove(const std::string& from, const std::string& to) {
    if (promotionPending[0] != -1) {
        promote(FigureName::Queen);
    }

    if (gameOver) return;

    std::array<int, 2> fromCoords = translateCoords(from);
    std::array<int, 2> toCoords = translateCoords(to);

    Piece piece = currentPosition.board.at(fromCoords[0], fromCoords[1]);

    if (piece.name == FigureName::Empty) return;
    if (piece.color != currentPosition.currColor) return;

    std::vector<Move> possibleMoves = getPossibleMoves(fromCoords);
    for (int i = 0; i < (int)possibleMoves.size(); i++) {
        if (possibleMoves[i].to[0] == toCoords[0] && possibleMoves[i].to[1] == toCoords[1]) {
            doAMove(possibleMoves[i]);
            return;
        }
    }
}
