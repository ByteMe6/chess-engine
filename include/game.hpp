#pragma once

#include <array>
#include <string>
#include <vector>

#include "board.hpp"
#include "move.hpp"
#include "position.hpp"

class Game {
private:
    Position currentPosition;
    bool gameOver = false;
    std::vector<std::string> positionHistory;
    std::array<int, 2> promotionPending = {-1, -1};

    void doAMove(const Move& move);

public:
    explicit Game(const std::string& fen);

    void loadFen(const std::string& fen);
    std::string toFen(bool withCounters = true) const;

    void makeMove(const std::string& from, const std::string& to);
    void promote(FigureName name);

    std::vector<Move> getPossibleMoves(std::array<int, 2> from, bool withCastling = true) const;
    Piece pieceAt(int row, int col) const;

    bool isMate(PieceColor side);
    bool isStalemate(PieceColor side);
    bool isGameOver() const;
    const Board& board() const;

    void checkGameOver();
};
