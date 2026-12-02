// input_utils.h (Lab_11_3)
// Reva Maksym, RI-13, Variant 23
// Module 1: Input validation helpers (without global variables)

#pragma once

#include <string>

int ReadInt(const std::string& prompt, int minVal, int maxVal);
std::string ReadLine(const std::string& prompt);
