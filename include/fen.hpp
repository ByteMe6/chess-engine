#pragma once

#include <string>

#include "position.hpp"

// Fills the position only. History / game-over live in Game.
void loadFen(Position& position, const std::string& fen);

std::string toFen(const Position& position, bool withCounters = true);
