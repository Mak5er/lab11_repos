// file_words.h (Lab_11_4)
// Reva Maksym, RI-13, Variant 23
// Module 2: Streaming text file creation, copy, display, and whole-word replacement

#pragma once

#include <string>

bool IsWordChar(char ch);
std::string ReplaceWordInLine(const std::string& line, const std::string& oldWord,
                              const std::string& newWord, int& replacedCount);

bool AutoCreateTextFile(const std::string& filename);
bool CreateTextFile(const std::string& filename);
bool PrintTextFile(const std::string& filename);
bool CopyTextFile(const std::string& srcFilename, const std::string& dstFilename);
int ReplaceWordInFile(const std::string& filename, const std::string& oldWord, const std::string& newWord);
