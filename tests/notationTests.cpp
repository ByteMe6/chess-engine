#include "notation.hpp"
#include "testUtils.hpp"

#include <array>
#include <stdexcept>

void runNotationTests() {
    std::array<int, 2> e2 = translateCoords("e2");
    checkTrue("notation: e2 -> {6, 4}", e2[0] == 6 && e2[1] == 4);

    check("notation: {0, 0} -> a8", translateToNotation({0, 0}), "a8");
    check("notation: {7, 7} -> h1", translateToNotation({7, 7}), "h1");

    bool threw = false;
    try {
        translateCoords("z9");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    checkTrue("notation: bad square throws", threw);
}
