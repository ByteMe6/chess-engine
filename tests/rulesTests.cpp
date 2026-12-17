#include "game.hpp"
#include "testUtils.hpp"

#include <string>

void runRulesTests() {
    const std::string startFen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

    Game b5("6k1/5ppp/8/8/8/8/8/R3K3 w - - 0 1");
    b5.makeMove("a1", "a8");
    checkTrue("mate: back rank mate ends the game", b5.isGameOver() && b5.isMate(PieceColor::Black));

    Game b6("rnb1kbnr/pppp1ppp/8/4p3/6Pq/5P2/PPPPP2P/RNBQKBNR w KQkq - 1 3");
    checkTrue("mate: fool's mate detected on load", b6.isGameOver());
    std::string foolsMate = b6.toFen();
    b6.makeMove("a2", "a3");
    check("mate: moves blocked after game over", b6.toFen(), foolsMate);

    Game b7("k7/2Q5/8/8/8/8/8/1K6 b - - 0 1");
    checkTrue("stalemate: detected on load", b7.isGameOver() && b7.isStalemate(PieceColor::Black));

    Game b15("8/8/8/4k3/8/8/8/R3K3 w - - 99 80");
    b15.makeMove("a1", "b1");
    checkTrue("draw: fifty-move rule", b15.isGameOver());
    check("draw: halfmove clock hits 100", b15.toFen(), "8/8/8/4k3/8/8/8/1R2K3 b - - 100 80");

    Game b16("8/8/8/4k3/8/8/P7/4K3 w - - 99 80");
    b16.makeMove("a2", "a3");
    check("draw: pawn move resets the clock", b16.toFen(), "8/8/8/4k3/8/P7/8/4K3 b - - 0 80");

    Game b17(startFen);
    b17.makeMove("g1", "f3");
    b17.makeMove("g8", "f6");
    b17.makeMove("f3", "g1");
    b17.makeMove("f6", "g8");
    b17.makeMove("g1", "f3");
    b17.makeMove("g8", "f6");
    b17.makeMove("f3", "g1");
    b17.makeMove("f6", "g8");
    checkTrue("draw: threefold repetition", b17.isGameOver());

    Game b18("8/8/8/4k3/8/8/4K3/4N3 w - - 0 1");
    checkTrue("draw: insufficient material on load", b18.isGameOver());

    Game b19("1r2k3/8/8/8/8/8/8/KR6 b - - 0 1");
    b19.makeMove("b8", "b1");
    b19.makeMove("a1", "b1");
    checkTrue("draw: capture down to bare kings", b19.isGameOver());
}
