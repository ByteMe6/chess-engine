#include "attacks.hpp"

// Attacks are pure geometry and deliberately do NOT use the move generator.
// In particular a pawn's forward push is not an attack, only its diagonals are.

namespace {

constexpr int DR[8] = {-1, 1, 0, 0, -1, -1, 1, 1}; // N, S, E, W, NE, NW, SE, SW
constexpr int DC[8] = {0, 0, 1, -1, 1, -1, 1, -1};
constexpr bool NEGATIVE_RAY[8] = {true, false, false, true, true, true, false, false};

constexpr int KNIGHT_DR[8] = {-2, -2, 2, 2, -1, -1, 1, 1};
constexpr int KNIGHT_DC[8] = {-1, 1, -1, 1, -2, 2, -2, 2};

struct AttackTables {
    Bitboard knight[64]{};
    Bitboard king[64]{};
    Bitboard pawn[2][64]{};
    Bitboard rays[8][64]{};

    AttackTables() {
        for (int square = 0; square < 64; square++) {
            int row = square / 8;
            int col = square % 8;

            for (int i = 0; i < 8; i++) {
                int r = row + KNIGHT_DR[i];
                int c = col + KNIGHT_DC[i];
                if (r >= 0 && r < 8 && c >= 0 && c < 8) {
                    knight[square] |= Bitboard(1) << (r * 8 + c);
                }
            }

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;
                    int r = row + dr;
                    int c = col + dc;
                    if (r >= 0 && r < 8 && c >= 0 && c < 8) {
                        king[square] |= Bitboard(1) << (r * 8 + c);
                    }
                }
            }

            for (int color = 0; color < 2; color++) {
                int pawnDr = color == 0 ? -1 : 1; // white moves up, black moves down
                for (int dc = -1; dc <= 1; dc += 2) {
                    int r = row + pawnDr;
                    int c = col + dc;
                    if (r >= 0 && r < 8 && c >= 0 && c < 8) {
                        pawn[color][square] |= Bitboard(1) << (r * 8 + c);
                    }
                }
            }

            for (int d = 0; d < 8; d++) {
                int r = row + DR[d];
                int c = col + DC[d];
                while (r >= 0 && r < 8 && c >= 0 && c < 8) {
                    rays[d][square] |= Bitboard(1) << (r * 8 + c);
                    r += DR[d];
                    c += DC[d];
                }
            }
        }
    }
};

const AttackTables& tables() {
    static const AttackTables instance;
    return instance;
}

int ctz(Bitboard bits) {
    return __builtin_ctzll(bits);
}

int msb(Bitboard bits) {
    return 63 - __builtin_clzll(bits);
}

Bitboard slidingAttacks(int square, Bitboard occupancy, const int* directions, int count) {
    const AttackTables& t = tables();
    Bitboard attacks = 0;

    for (int i = 0; i < count; i++) {
        int d = directions[i];
        Bitboard ray = t.rays[d][square];
        Bitboard blockers = ray & occupancy;

        if (blockers == 0) {
            attacks |= ray;
        } else {
            int blocker = NEGATIVE_RAY[d] ? msb(blockers) : ctz(blockers);
            attacks |= ray ^ t.rays[d][blocker];
        }
    }

    return attacks;
}

} // namespace

Bitboard knightAttacks(int square) {
    return tables().knight[square];
}

Bitboard kingAttacks(int square) {
    return tables().king[square];
}

Bitboard pawnAttacks(int square, PieceColor color) {
    int index = color == PieceColor::Black ? 1 : 0;
    return tables().pawn[index][square];
}

Bitboard rookAttacks(int square, Bitboard occupancy) {
    static const int directions[4] = {0, 1, 2, 3};
    return slidingAttacks(square, occupancy, directions, 4);
}

Bitboard bishopAttacks(int square, Bitboard occupancy) {
    static const int directions[4] = {4, 5, 6, 7};
    return slidingAttacks(square, occupancy, directions, 4);
}

Bitboard queenAttacks(int square, Bitboard occupancy) {
    return rookAttacks(square, occupancy) | bishopAttacks(square, occupancy);
}

bool isSquareAttacked(const Board& board, int row, int col, PieceColor byColor) {
    int square = row * 8 + col;
    Bitboard occupancy = board.occupied();

    // Pawns attack diagonally. The attack pattern is symmetric:
    // squares from which a `byColor` pawn hits `square` are the squares an
    // opposite-colored pawn standing on `square` would attack.
    Bitboard pawns = board.piecesOf(byColor, FigureName::Pawn);
    if (pawnAttacks(square, oppositeColor(byColor)) & pawns) return true;

    // Knights jump.
    if (knightAttacks(square) & board.piecesOf(byColor, FigureName::Knight)) return true;

    // Kings attack adjacent squares.
    if (kingAttacks(square) & board.piecesOf(byColor, FigureName::King)) return true;

    // Sliding pieces.
    Bitboard bishopsQueens = board.piecesOf(byColor, FigureName::Bishop)
        | board.piecesOf(byColor, FigureName::Queen);
    if (bishopAttacks(square, occupancy) & bishopsQueens) return true;

    Bitboard rooksQueens = board.piecesOf(byColor, FigureName::Rook)
        | board.piecesOf(byColor, FigureName::Queen);
    if (rookAttacks(square, occupancy) & rooksQueens) return true;

    return false;
}

bool isInCheck(const Board& board, PieceColor side) {
    std::array<int, 2> king = board.findKing(side);
    if (king[0] == -1) return false; // no king - nothing to check

    return isSquareAttacked(board, king[0], king[1], oppositeColor(side));
}
