#include "game.hpp"
#include "render/boardOut.hpp"

int main() {
    Game game("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

    game.makeMove("e2", "e4");
    printBoard(game.board());

    game.loadFen("2k1r2b/p2p3R/6p1/2P1p3/8/1bP1Q3/1N4q1/B1K5 w k - 1 23");
    printBoard(game.board());

    return 0;
}
