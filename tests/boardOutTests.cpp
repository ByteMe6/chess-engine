#include "board.hpp"
#include "render/boardOut.hpp"
#include "testUtils.hpp"

#include <iostream>
#include <sstream>
#include <string>

void runBoardOutTests() {
    Board board;
    board.setPiece(7, 4, Piece(FigureName::King, PieceColor::White));
    board.setPiece(0, 4, Piece(FigureName::King, PieceColor::Black));

    std::ostringstream captured;
    std::streambuf* oldBuffer = std::cout.rdbuf(captured.rdbuf());
    printBoard(board);
    std::cout.rdbuf(oldBuffer);

    std::string output = captured.str();
    checkTrue("boardOut: prints the files", output.find("a b c d e f g h") != std::string::npos);
    checkTrue("boardOut: prints both kings", output.find("K") != std::string::npos && output.find("k") != std::string::npos);
    checkTrue("boardOut: prints all ranks", output.find("8 ") != std::string::npos && output.find("1 ") != std::string::npos);
}
