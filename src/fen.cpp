#include "fen.hpp"

#include <cctype>
#include <stdexcept>
#include <vector>

#include "notation.hpp"

// "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
// Fills the position only; history and game-over belong to Game.
void loadFen(Position& position, const std::string& fen) {
    for (int emptyRow = 0; emptyRow < 8; emptyRow++) {
        for (int emptyCol = 0; emptyCol < 8; emptyCol++) {
            position.board.setPiece(emptyRow, emptyCol, Piece());
        }
    }

    std::vector<std::string> fields;
    std::string current = "";

    for (int i = 0; i < (int)fen.size(); i++) {
        if (fen[i] == ' ') {
            fields.push_back(current);
            current = "";
        } else {
            current += fen[i];
        }
    }
    fields.push_back(current);

    std::string pieces = fields[0];
    int row = 0;
    int col = 0;

    for (int i = 0; i < (int)pieces.size(); i++) {
        char symbol = pieces[i];

        if (symbol == '/') {
            row++;
            col = 0;
        } else if (symbol >= '1' && symbol <= '8') {
            col += symbol - '0'; // a digit skips empty squares
        } else {
            char name = (char)std::toupper(symbol);

            if (std::string("KQRBNP").find(name) == std::string::npos || !position.board.isInsideBoard(row, col)) {
                throw std::invalid_argument("Invalid FEN symbol: " + std::string(1, symbol));
            }

            PieceColor color = std::isupper(symbol) ? PieceColor::White : PieceColor::Black;
            position.board.setPiece(row, col, Piece((FigureName)name, color));
            col++;
        }
    }

    position.currColor = fields.size() > 1 && fields[1] == "b" ? PieceColor::Black : PieceColor::White;

    position.castleRights = "";
    if (fields.size() > 2 && fields[2] != "-") {
        for (int i = 0; i < (int)fields[2].size(); i++) {
            char right = fields[2][i];
            char upper = (char)std::toupper(right);
            PieceColor rightColor = std::isupper(right) ? PieceColor::White : PieceColor::Black;
            int rightRow = rightColor == PieceColor::White ? 7 : 0;
            char base = rightColor == PieceColor::White ? 'A' : 'a';
            std::array<int, 2> king = position.board.findKing(rightColor);

            if (king[0] != rightRow) continue;

            if (upper == 'K' || upper == 'Q') {
                if (king[1] != 4) continue;

                if (upper == 'K') {
                    for (int castlingCol = 7; castlingCol > king[1]; castlingCol--) {
                        if (position.board.at(rightRow, castlingCol).name == FigureName::Rook
                            && position.board.at(rightRow, castlingCol).color == rightColor) {
                            position.castleRights += (char)(base + castlingCol);
                            break;
                        }
                    }
                } else {
                    for (int castlingCol = 0; castlingCol < king[1]; castlingCol++) {
                        if (position.board.at(rightRow, castlingCol).name == FigureName::Rook
                            && position.board.at(rightRow, castlingCol).color == rightColor) {
                            position.castleRights += (char)(base + castlingCol);
                            break;
                        }
                    }
                }
            } else if (upper >= 'A' && upper <= 'H') {
                int castlingCol = upper - 'A';
                if (position.board.at(rightRow, castlingCol).name == FigureName::Rook
                    && position.board.at(rightRow, castlingCol).color == rightColor) {
                    position.castleRights += right;
                }
            }
        }
    }

    position.enPassant = {-1, -1};
    if (fields.size() > 3 && fields[3] != "-") {
        position.enPassant = translateCoords(fields[3]);
    }

    position.halfmoveClock = 0;
    if (fields.size() > 4 && fields[4] != "-") {
        position.halfmoveClock = std::stoi(fields[4]);
    }

    position.fullmoveNumber = 1;
    if (fields.size() > 5 && fields[5] != "-") {
        position.fullmoveNumber = std::stoi(fields[5]);
    }
}

std::string toFen(const Position& position, bool withCounters) {
    std::string fen = "";

    for (int row = 0; row < 8; row++) {
        int emptyCount = 0;

        for (int col = 0; col < 8; col++) {
            const Piece& piece = position.board.at(row, col);

            if (piece.name == FigureName::Empty) {
                emptyCount++;
                continue;
            }

            if (emptyCount > 0) {
                fen += std::to_string(emptyCount);
                emptyCount = 0;
            }

            char letter = (char)piece.name;
            fen += piece.color == PieceColor::White ? (char)std::toupper(letter) : (char)std::tolower(letter);
        }

        if (emptyCount > 0) fen += std::to_string(emptyCount);
        if (row < 7) fen += '/';
    }

    std::string rights = "";
    for (int i = 0; i < (int)position.castleRights.size(); i++) {
        char right = position.castleRights[i];
        PieceColor rightColor = std::isupper(right) ? PieceColor::White : PieceColor::Black;
        std::array<int, 2> king = position.board.findKing(rightColor);

        if (king[1] == 4) {
            if (right == 'H') { rights += 'K'; continue; }
            if (right == 'A') { rights += 'Q'; continue; }
            if (right == 'h') { rights += 'k'; continue; }
            if (right == 'a') { rights += 'q'; continue; }
        }

        rights += right;
    }

    fen += position.currColor == PieceColor::White ? " w" : " b";
    fen += rights == "" ? " -" : " " + rights;
    fen += position.enPassant[0] == -1 ? " -" : " " + translateToNotation(position.enPassant);

    if (withCounters) {
        fen += " " + std::to_string(position.halfmoveClock) + " " + std::to_string(position.fullmoveNumber);
    }

    return fen;
}
