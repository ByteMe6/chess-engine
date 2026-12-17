#include "testUtils.hpp"

void runAttacksTests();
void runBoardOutTests();
void runFenTests();
void runMoveGeneratorTests();
void runMovesTests();
void runNotationTests();
void runPerftTests();
void runRulesTests();

int failedCount = 0;

int main() {
    runAttacksTests();
    runBoardOutTests();
    runFenTests();
    runMoveGeneratorTests();
    runMovesTests();
    runNotationTests();
    runPerftTests();
    runRulesTests();

    if (failedCount == 0) {
        std::cout << "\nAll tests passed" << std::endl;
    } else {
        std::cout << "\n" << failedCount << " tests failed" << std::endl;
    }

    return failedCount == 0 ? 0 : 1;
}
