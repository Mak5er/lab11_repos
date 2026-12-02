// input_utils.h (Lab_11_4)
// Reva Maksym, RI-13, Variant 23
// Module 1: Strict input validation helpers (without global variables)

#pragma once

#include <string>

int ReadInt(const std::string& prompt, int minVal, int maxVal);
std::string ReadLine(const std::string& prompt);
std::string ReadWord(const std::string& prompt);
