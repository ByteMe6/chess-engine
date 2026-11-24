#pragma once

#include <array>
#include <string>

// "e2" -> {6, 4}
std::array<int, 2> translateCoords(const std::string& square);

// {6, 4} -> "e2"
std::string translateToNotation(std::array<int, 2> coords);
