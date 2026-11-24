#include "game.hpp"
#include "testUtils.hpp"

#include <stdexcept>
#include <string>

void runFenTests() {
    const std::string startFen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

    Game b1(startFen);
    check("fen: start position round-trip", b1.toFen(), startFen);

    b1.makeMove("e2", "e4");
    check("fen: after e4 with ep square", b1.toFen(), "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1");

    Game b20("8/8/8/4k3/8/8/4K3/4R3 w - - 12 34");
    check("fen: counters round-trip", b20.toFen(), "8/8/8/4k3/8/8/4K3/4R3 w - - 12 34");

    bool threw = false;
    try {
        Game b21("rnbqkbnr/ppXppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w - - 0 1");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    checkTrue("fen: invalid symbol throws", threw);

    Game b22(startFen);
    b22.makeMove("e2", "e4");
    b22.loadFen("8/8/8/4k3/8/8/8/4KQ2 w - - 0 1");
    check("fen: loadFen resets the board", b22.toFen(), "8/8/8/4k3/8/8/8/4KQ2 w - - 0 1");

    Game b28("rk5r/pppppppp/8/8/8/8/PPPPPPPP/RK5R w HAha - 0 1");
    check("fen: 960 rights survive the round-trip", b28.toFen(), "rk5r/pppppppp/8/8/8/8/PPPPPPPP/RK5R w HAha - 0 1");
}
