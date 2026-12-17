#include "attacks.hpp"
#include "fen.hpp"
#include "position.hpp"
#include "testUtils.hpp"

void runAttacksTests() {
    Position pawns;
    loadFen(pawns, "4k3/8/8/8/8/8/4P3/4K3 w - - 0 1");
    checkTrue("attacks: pawn hits both diagonals",
              isSquareAttacked(pawns.board, 5, 3, PieceColor::White) && isSquareAttacked(pawns.board, 5, 5, PieceColor::White));
    checkTrue("attacks: pawn does not hit the square in front", !isSquareAttacked(pawns.board, 5, 4, PieceColor::White));

    Position knight;
    loadFen(knight, "4k3/8/8/8/8/8/8/4K1N1 w - - 0 1");
    checkTrue("attacks: knight jumps", isSquareAttacked(knight.board, 5, 5, PieceColor::White));

    Position rook;
    loadFen(rook, "4k3/8/8/8/8/8/8/R3K3 w - - 0 1");
    checkTrue("attacks: rook hits up a clear file", isSquareAttacked(rook.board, 0, 0, PieceColor::White));

    Position blocked;
    loadFen(blocked, "4k3/8/8/8/8/8/P7/R3K3 w - - 0 1");
    checkTrue("attacks: blocker stops the rook", !isSquareAttacked(blocked.board, 0, 0, PieceColor::White));

    Position check;
    loadFen(check, "4k3/8/8/8/8/8/4r3/4K3 w - - 0 1");
    checkTrue("attacks: rook gives check", isInCheck(check.board, PieceColor::White));
}
