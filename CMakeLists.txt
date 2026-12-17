cmake_minimum_required(VERSION 3.16)
project(chess-engine VERSION 1.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

add_library(chessEngine STATIC
    src/attacks.cpp
    src/board.cpp
    src/fen.cpp
    src/game.cpp
    src/gameRules.cpp
    src/moveGenerator.cpp
    src/notation.cpp
    src/position.cpp)
add_library(chess-engine::chessEngine ALIAS chessEngine)
target_compile_features(chessEngine PUBLIC cxx_std_17)
target_include_directories(chessEngine PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)

add_library(boardOut STATIC render/boardOut.cpp)
target_include_directories(boardOut PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(boardOut PUBLIC chessEngine)

include(GNUInstallDirs)
install(TARGETS chessEngine EXPORT chess-engine-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT chess-engine-targets
    FILE chess-engine-config.cmake
    NAMESPACE chess-engine::
    DESTINATION ${CMAKE_INSTALL_DATADIR}/chess-engine)

if (CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    add_executable(chess-engine app/main.cpp)
    target_link_libraries(chess-engine PRIVATE boardOut)

    enable_testing()
    add_executable(chess-tests
        tests/attacksTests.cpp
        tests/boardOutTests.cpp
        tests/fenTests.cpp
        tests/main.cpp
        tests/moveGeneratorTests.cpp
        tests/movesTests.cpp
        tests/notationTests.cpp
        tests/perftTests.cpp
        tests/rulesTests.cpp)
    target_link_libraries(chess-tests PRIVATE boardOut)
    add_test(NAME tests COMMAND chess-tests)
endif()