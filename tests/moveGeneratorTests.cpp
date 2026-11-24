#include "fen.hpp"
#include "moveGenerator.hpp"
#include "position.hpp"
#include "testUtils.hpp"

void runMoveGeneratorTests() {
    Position start;
    loadFen(start, "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    checkTrue("movegen: e2 pawn has 2 moves", (int)getPossibleMoves(start, {6, 4}).size() == 2);
    checkTrue("movegen: b1 knight has 2 moves", (int)getPossibleMoves(start, {7, 1}).size() == 2);

    Position noRights;
    loadFen(noRights, "r3k2r/pppppppp/8/8/8/8/PPPPPPPP/R3K2R w - - 0 1");
    int noCastles = 0;
    for (const auto& move : getPossibleMoves(noRights, {7, 4})) {
        if (move.isCastling) noCastles++;
    }
    checkTrue("movegen: no castling without rights", noCastles == 0);

    Position withRights;
    loadFen(withRights, "r3k2r/pppppppp/8/8/8/8/PPPPPPPP/R3K2R w KQkq - 0 1");
    int castles = 0;
    for (const auto& move : getPossibleMoves(withRights, {7, 4})) {
        if (move.isCastling) castles++;
    }
    checkTrue("movegen: castling generated with rights", castles > 0);

    Position enPassant;
    loadFen(enPassant, "rnbqkbnr/1pp1pppp/p7/3pP3/8/8/PPPP1PPP/RNBQKBNR w KQkq d6 0 3");
    bool hasEnPassant = false;
    for (const auto& move : getPossibleMoves(enPassant, {3, 4})) {
        if (move.isEnPassant) hasEnPassant = true;
    }
    checkTrue("movegen: en passant is flagged", hasEnPassant);
}
