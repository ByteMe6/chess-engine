#pragma once

#include <string>
#include <vector>

#include "position.hpp"

bool isMate(Position& position, PieceColor side);
bool isStalemate(Position& position, PieceColor side);
bool isFiftyMoveRule(const Position& position);
bool isNotMaterial(const Position& position);
bool isThreefoldRepetition(const std::string& currentFen, const std::vector<std::string>& history);
