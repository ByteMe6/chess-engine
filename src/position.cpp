#include "position.hpp"

void Position::removeCastleRight(char right) {
    int pos = static_cast<int>(castleRights.find(right));

    if (pos != -1) {
        castleRights.erase(pos, 1);
    }
}

void Position::removeRookRights(std::array<int, 2> coords) {
    if (coords[0] == 7) {
        removeCastleRight(static_cast<char>('A' + coords[1]));
    }

    if (coords[0] == 0) {
        removeCastleRight(static_cast<char>('a' + coords[1]));
    }
}
