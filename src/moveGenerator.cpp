#include "moveGenerator.hpp"

#include <stdexcept>

#include "attacks.hpp"

namespace {

// for queen, rook and bishop we walk in each direction until we can't
void addSlidingMoves(
    const Position& position,
    std::array<int, 2> from,
    const Piece& piece,
    const std::vector<std::array<int, 2>>& directions,
    std::vector<Move>& possibleMoves) {
    int row = from[0];
    int col = from[1];

    for (const auto& direction : directions) {
        int rowStep = direction[0];
        int colStep = direction[1];
        int newRow = row + rowStep;
        int newCol = col + colStep;

        while (position.board.isInsideBoard(newRow, newCol)) {
            const Piece& targetPiece = position.board.at(newRow, newCol);

            if (targetPiece.name == FigureName::Empty) {
                // empty square - can move here, keep going
                Move move;
                move.from = from;
                move.to = {newRow, newCol};
                possibleMoves.push_back(move);
            } else if (targetPiece.color != piece.color) {
                // enemy piece - can capture, but can't go further
                Move move;
                move.from = from;
                move.to = {newRow, newCol};
                possibleMoves.push_back(move);
                break;
            } else {
                // our piece - blocked
                break;
            }

            newRow += rowStep;
            newCol += colStep;
        }
    }
}

bool isCastlingPathClear(
    const Board& board,
    int row,
    int kingCol,
    int rookCol,
    int kingTarget,
    int rookTarget,
    PieceColor enemyColor) {
    if (kingTarget != kingCol) {
        int kingStep = kingTarget > kingCol ? 1 : -1;
        for (int col = kingCol + kingStep; ; col += kingStep) {
            if (isSquareAttacked(board, row, col, enemyColor)) return false;
            if (col != rookCol && board.at(row, col).name != FigureName::Empty) return false;
            if (col == kingTarget) break;
        }
    }

    if (rookTarget != rookCol) {
        int rookStep = rookTarget > rookCol ? 1 : -1;
        for (int col = rookCol + rookStep; ; col += rookStep) {
            if (col != kingCol && board.at(row, col).name != FigureName::Empty) return false;
            if (col == rookTarget) break;
        }
    }

    return true;
}

void addCastlingMoves(
    const Position& position,
    std::array<int, 2> from,
    const Piece& piece,
    std::vector<Move>& possibleMoves) {
    int row = piece.color == "white" ? 7 : 0;
    PieceColor enemyColor = piece.color == "white" ? "black" : "white";
    int kingCol = from[1];
    char base = piece.color == "white" ? 'A' : 'a';

    if (from[0] != row) return;
    if (isSquareAttacked(position.board, row, kingCol, enemyColor)) return;

    for (int i = 0; i < (int)position.castleRights.size(); i++) {
        char right = position.castleRights[i];
        if (right < base || right > (char)(base + 7)) continue;

        int rookCol = right - base;
        const Piece& rook = position.board.at(row, rookCol);
        if (rook.name != FigureName::Rook || rook.color != piece.color) continue;

        int kingTarget = rookCol > kingCol ? 6 : 2;
        int rookTarget = rookCol > kingCol ? 5 : 3;

        if (!isCastlingPathClear(position.board, row, kingCol, rookCol, kingTarget, rookTarget, enemyColor)) continue;

        Move castle;
        castle.from = from;
        castle.isCastling = true;
        castle.castlingRookFrom = {row, rookCol};
        castle.castlingRookTo = {row, rookTarget};

        // chess960 also accepts "king takes its own rook" as a castle target
        castle.to = {row, rookCol};
        possibleMoves.push_back(castle);

        if (kingTarget != rookCol) {
            castle.to = {row, kingTarget};
            possibleMoves.push_back(castle);
        }
    }
}

} // namespace

std::vector<Move> getPossibleMoves(const Position& position, std::array<int, 2> from, bool withCastling) {
    int row = from[0];
    int col = from[1];
    const Piece piece = position.board.at(row, col);
    std::vector<Move> possibleMoves;

    switch (piece.name) {
        case FigureName::King: {
            for (int rowStep = -1; rowStep <= 1; rowStep++) {
                for (int colStep = -1; colStep <= 1; colStep++) {
                    if (rowStep == 0 && colStep == 0) continue; // skip own square

                    int newRow = row + rowStep;
                    int newCol = col + colStep;

                    if (!position.board.isInsideBoard(newRow, newCol)) continue;

                    const Piece& targetPiece = position.board.at(newRow, newCol);
                    if (targetPiece.color != piece.color) {
                        Move move;
                        move.from = from;
                        move.to = {newRow, newCol};
                        possibleMoves.push_back(move);
                    }
                }
            }

            if (withCastling) {
                addCastlingMoves(position, from, piece, possibleMoves);
            }
            break;
        }

        case FigureName::Queen: {
            std::vector<std::array<int, 2>> directions = {
                {-1, 0}, {1, 0}, {0, -1}, {0, 1}, // vertical + horizontal
                {-1, -1}, {-1, 1}, {1, -1}, {1, 1}// diagonals
            };
            addSlidingMoves(position, from, piece, directions, possibleMoves);
            break;
        }

        case FigureName::Rook: {
            std::vector<std::array<int, 2>> directions = {
                {-1, 0}, {1, 0}, {0, -1}, {0, 1}
            };
            addSlidingMoves(position, from, piece, directions, possibleMoves);
            break;
        }

        case FigureName::Bishop: {
            std::vector<std::array<int, 2>> directions = {
                {-1, -1}, {-1, 1}, {1, -1}, {1, 1}
            };
            addSlidingMoves(position, from, piece, directions, possibleMoves);
            break;
        }

        case FigureName::Knight: {
            std::vector<std::array<int, 2>> jumps = {
                {-2, -1}, {-2, 1}, {2, -1}, {2, 1},
                {-1, -2}, {-1, 2}, {1, -2}, {1, 2}
            };

            for (const auto& jump : jumps) {
                int newRow = row + jump[0];
                int newCol = col + jump[1];

                if (!position.board.isInsideBoard(newRow, newCol)) continue;

                const Piece& targetPiece = position.board.at(newRow, newCol);
                if (targetPiece.color != piece.color) {
                    Move move;
                    move.from = from;
                    move.to = {newRow, newCol};
                    possibleMoves.push_back(move);
                }
            }
            break;
        }

        case FigureName::Pawn: {
            int direction = piece.color == "white" ? -1 : 1;
            int startRow = piece.color == "white" ? 6 : 1;

            int oneForward = row + direction;
            if (position.board.isInsideBoard(oneForward, col)
                && position.board.at(oneForward, col).name == FigureName::Empty) {
                Move move;
                move.from = from;
                move.to = {oneForward, col};
                possibleMoves.push_back(move);

                // 2 squares forward (only from start row, both squares empty)
                int twoForward = row + direction * 2;
                if (row == startRow && position.board.at(twoForward, col).name == FigureName::Empty) {
                    Move doubleMove;
                    doubleMove.from = from;
                    doubleMove.to = {twoForward, col};
                    possibleMoves.push_back(doubleMove);
                }
            }

            // diagonal captures (only if enemy piece is there)
            for (int colStep : {-1, 1}) {
                int newRow = row + direction;
                int newCol = col + colStep;

                if (!position.board.isInsideBoard(newRow, newCol)) continue;

                const Piece& targetPiece = position.board.at(newRow, newCol);
                if (targetPiece.name != FigureName::Empty && targetPiece.color != piece.color) {
                    Move move;
                    move.from = from;
                    move.to = {newRow, newCol};
                    possibleMoves.push_back(move);
                } else if (targetPiece.name == FigureName::Empty
                           && newRow == position.enPassant[0] && newCol == position.enPassant[1]) {
                    const Piece& jumpedPawn = position.board.at(row, newCol);
                    if (jumpedPawn.name == FigureName::Pawn && jumpedPawn.color != piece.color) {
                        Move move;
                        move.from = from;
                        move.to = {newRow, newCol};
                        move.isEnPassant = true;
                        possibleMoves.push_back(move);
                    }
                }
            }
            break;
        }

        case FigureName::Empty:
            break;

        default:
            // unreachable - every FigureName is handled above
            throw std::runtime_error("Unhandled piece");
    }

    return possibleMoves;
}

// put the piece on the board, see if our king stays safe, then put everything back
bool wouldBeInCheck(Position& position, const Move& move) {
    Board& board = position.board;

    int fromRow = move.from[0];
    int fromCol = move.from[1];
    int toRow = move.to[0];
    int toCol = move.to[1];

    Piece moving = board.at(fromRow, fromCol);
    Piece captured = board.at(toRow, toCol);
    Piece enPassantCaptured;

    if (move.isEnPassant) {
        enPassantCaptured = board.at(fromRow, toCol);
        board.at(fromRow, toCol) = Piece();
    }

    board.at(fromRow, fromCol) = Piece();
    board.at(toRow, toCol) = moving;

    bool inCheck = isInCheck(board, moving.color);

    board.at(toRow, toCol) = captured;
    if (move.isEnPassant) board.at(fromRow, toCol) = enPassantCaptured;
    board.at(fromRow, fromCol) = moving;

    return inCheck;
}

bool hasAnyLegalMove(Position& position, PieceColor side) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            const Piece& piece = position.board.at(row, col);
            if (piece.color != side) continue;

            std::vector<Move> moves = getPossibleMoves(position, {row, col});
            for (const auto& move : moves) {
                // castling is only generated when the path is already safe
                if (move.isCastling) return true;
                if (!wouldBeInCheck(position, move)) {
                    return true;
                }
            }
        }
    }
    return false;
}
