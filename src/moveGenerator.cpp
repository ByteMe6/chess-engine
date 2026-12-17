#include "moveGenerator.hpp"

#include <stdexcept>

#include "attacks.hpp"

namespace {

int squareOf(std::array<int, 2> coords) {
    return coords[0] * 8 + coords[1];
}

int ctz(Bitboard bits) {
    return __builtin_ctzll(bits);
}

void emitMoves(Bitboard targets, std::array<int, 2> from, std::vector<Move>& possibleMoves) {
    while (targets != 0) {
        int toSquare = ctz(targets);
        targets &= targets - 1;

        Move move;
        move.from = from;
        move.to = {toSquare / 8, toSquare % 8};
        possibleMoves.push_back(move);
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
    int row = piece.color == PieceColor::White ? 7 : 0;
    PieceColor enemyColor = oppositeColor(piece.color);
    int kingCol = from[1];
    char base = piece.color == PieceColor::White ? 'A' : 'a';

    if (from[0] != row) return;
    if (isSquareAttacked(position.board, row, kingCol, enemyColor)) return;

    for (char right : position.castleRights) {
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

    if (piece.name == FigureName::Empty) return possibleMoves;

    const Board& board = position.board;
    Bitboard own = board.occupiedBy(piece.color);
    Bitboard occupancy = board.occupied();
    Bitboard enemy = occupancy & ~own;
    int fromSquare = squareOf(from);

    switch (piece.name) {
        case FigureName::King: {
            emitMoves(kingAttacks(fromSquare) & ~own, from, possibleMoves);

            if (withCastling) {
                addCastlingMoves(position, from, piece, possibleMoves);
            }
            break;
        }

        case FigureName::Queen: {
            emitMoves(queenAttacks(fromSquare, occupancy) & ~own, from, possibleMoves);
            break;
        }

        case FigureName::Rook: {
            emitMoves(rookAttacks(fromSquare, occupancy) & ~own, from, possibleMoves);
            break;
        }

        case FigureName::Bishop: {
            emitMoves(bishopAttacks(fromSquare, occupancy) & ~own, from, possibleMoves);
            break;
        }

        case FigureName::Knight: {
            emitMoves(knightAttacks(fromSquare) & ~own, from, possibleMoves);
            break;
        }

        case FigureName::Pawn: {
            int direction = piece.color == PieceColor::White ? -1 : 1;
            int startRow = piece.color == PieceColor::White ? 6 : 1;

            int oneForward = row + direction;
            if (board.isInsideBoard(oneForward, col)
                && board.at(oneForward, col).name == FigureName::Empty) {
                Move move;
                move.from = from;
                move.to = {oneForward, col};
                possibleMoves.push_back(move);

                // 2 squares forward (only from start row, both squares empty)
                int twoForward = row + direction * 2;
                if (row == startRow && board.at(twoForward, col).name == FigureName::Empty) {
                    Move doubleMove;
                    doubleMove.from = from;
                    doubleMove.to = {twoForward, col};
                    possibleMoves.push_back(doubleMove);
                }
            }

            // diagonal captures
            emitMoves(pawnAttacks(fromSquare, piece.color) & enemy, from, possibleMoves);

            // en passant
            if (position.enPassant[0] != -1) {
                int epSquare = position.enPassant[0] * 8 + position.enPassant[1];
                if ((pawnAttacks(fromSquare, piece.color) & (Bitboard(1) << epSquare)) != 0
                    && board.at(position.enPassant[0], position.enPassant[1]).name == FigureName::Empty) {
                    const Piece& jumpedPawn = board.at(row, position.enPassant[1]);
                    if (jumpedPawn.name == FigureName::Pawn && jumpedPawn.color != piece.color) {
                        Move move;
                        move.from = from;
                        move.to = position.enPassant;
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
        board.setPiece(fromRow, toCol, Piece());
    }

    board.setPiece(fromRow, fromCol, Piece());
    board.setPiece(toRow, toCol, moving);

    bool inCheck = isInCheck(board, moving.color);

    board.setPiece(toRow, toCol, captured);
    if (move.isEnPassant) board.setPiece(fromRow, toCol, enPassantCaptured);
    board.setPiece(fromRow, fromCol, moving);

    return inCheck;
}

bool hasAnyLegalMove(Position& position, PieceColor side) {
    Bitboard pieces = position.board.occupiedBy(side);

    while (pieces != 0) {
        int square = ctz(pieces);
        pieces &= pieces - 1;

        std::vector<Move> moves = getPossibleMoves(position, {square / 8, square % 8});
        for (const auto& move : moves) {
            // castling is only generated when the path is already safe
            if (move.isCastling) return true;
            if (!wouldBeInCheck(position, move)) {
                return true;
            }
        }
    }
    return false;
}
