#include <cctype>
#include <cstdint>
#include <string>

#include "fen.hpp"
#include "moveGenerator.hpp"
#include "position.hpp"
#include "testUtils.hpp"

namespace {

// Applies a pseudo-legal move to `position` the same way Game::doAMove does.
// Returns true when the move is a pawn reaching the last rank (promotion).
bool applyMove(Position& position, const Move& move) {
    int fromRow = move.from[0];
    int fromCol = move.from[1];
    int toRow = move.to[0];
    int toCol = move.to[1];

    const Piece piece = position.board.at(fromRow, fromCol);
    bool isCapture = !move.isCastling
        && (position.board.at(toRow, toCol).name != FigureName::Empty || move.isEnPassant);

    if (move.isEnPassant) {
        position.board.setPiece(fromRow, toCol, Piece());
    }

    if (move.isCastling) {
        int rookCol = move.castlingRookFrom[1];
        int kingTarget = rookCol > fromCol ? 6 : 2;
        int rookTarget = rookCol > fromCol ? 5 : 3;

        position.board.setPiece(fromRow, fromCol, Piece());
        position.board.setPiece(move.castlingRookFrom[0], move.castlingRookFrom[1], Piece());
        position.board.setPiece(fromRow, kingTarget, Piece(FigureName::King, piece.color));
        position.board.setPiece(fromRow, rookTarget, Piece(FigureName::Rook, piece.color));
    } else {
        position.board.setPiece(fromRow, fromCol, Piece());
        position.board.setPiece(toRow, toCol, piece);
    }

    position.enPassant = {-1, -1};
    if (piece.name == FigureName::Pawn && (fromRow - toRow == 2 || toRow - fromRow == 2)) {
        position.enPassant = {(fromRow + toRow) / 2, toCol};
    }

    if (piece.name == FigureName::King) {
        std::string keptRights;
        for (char right : position.castleRights) {
            bool isWhiteRight = std::isupper(static_cast<unsigned char>(right)) != 0;
            if ((piece.color == PieceColor::White) != isWhiteRight) keptRights += right;
        }
        position.castleRights = keptRights;
    }
    position.removeRookRights(move.from);
    position.removeRookRights(move.to);

    position.halfmoveClock = piece.name == FigureName::Pawn || isCapture
        ? 0
        : position.halfmoveClock + 1;
    if (piece.color == PieceColor::Black) position.fullmoveNumber++;

    position.currColor = oppositeColor(position.currColor);

    return piece.name == FigureName::Pawn && (toRow == 0 || toRow == 7);
}

uint64_t perft(Position& position, int depth) {
    if (depth == 0) return 1;

    uint64_t nodes = 0;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            const Piece piece = position.board.at(row, col);
            if (piece.name == FigureName::Empty || piece.color != position.currColor) continue;

            std::vector<Move> moves = getPossibleMoves(position, {row, col});
            for (const Move& move : moves) {
                if (move.isCastling) {
                    // Chess960 generation also emits "king takes own rook";
                    // count each castle once via its canonical king target.
                    int rookCol = move.castlingRookFrom[1];
                    int kingTarget = rookCol > col ? 6 : 2;
                    if (move.to[1] != kingTarget) continue;
                } else if (wouldBeInCheck(position, move)) {
                    continue;
                }

                Position next = position;
                bool promotes = applyMove(next, move);

                if (promotes) {
                    const PieceColor color = next.board.at(move.to[0], move.to[1]).color;
                    for (FigureName promoted : {FigureName::Queen, FigureName::Rook,
                                                FigureName::Bishop, FigureName::Knight}) {
                        Position promotedPosition = next;
                        promotedPosition.board.setPiece(move.to[0], move.to[1], Piece(promoted, color));
                        nodes += perft(promotedPosition, depth - 1);
                    }
                } else {
                    nodes += perft(next, depth - 1);
                }
            }
        }
    }

    return nodes;
}

} // namespace

void runPerftTests() {
    Position start;
    loadFen(start, "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    checkTrue("perft: startpos depth 1 = 20", perft(start, 1) == 20);
    checkTrue("perft: startpos depth 2 = 400", perft(start, 2) == 400);
    checkTrue("perft: startpos depth 3 = 8902", perft(start, 3) == 8902);
    checkTrue("perft: startpos depth 4 = 197281", perft(start, 4) == 197281);

    Position kiwipete;
    loadFen(kiwipete, "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
    checkTrue("perft: kiwipete depth 1 = 48", perft(kiwipete, 1) == 48);
    checkTrue("perft: kiwipete depth 2 = 2039", perft(kiwipete, 2) == 2039);
    checkTrue("perft: kiwipete depth 3 = 97862", perft(kiwipete, 3) == 97862);

    Position position3;
    loadFen(position3, "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1");
    checkTrue("perft: position3 depth 1 = 14", perft(position3, 1) == 14);
    checkTrue("perft: position3 depth 2 = 191", perft(position3, 2) == 191);
    checkTrue("perft: position3 depth 3 = 2812", perft(position3, 3) == 2812);
    checkTrue("perft: position3 depth 4 = 43238", perft(position3, 4) == 43238);
    checkTrue("perft: position3 depth 5 = 674624", perft(position3, 5) == 674624);
}
