// hotel_file.h (Lab_11_3)
// Reva Maksym, RI-13, Variant 23
// Module 2: Streaming text-file operations for a 15-room hotel (no full-file arrays)

#pragma once

#include <string>

int GetRoomCapacity(int roomNum);
std::string GetRoomType(int roomNum);
int CountOccupantsInRoom(const std::string& filename, int roomNum);

bool AutoCreateHotelFile(const std::string& filename);
bool CreateHotelFile(const std::string& filename);
bool AppendGuestToFile(const std::string& filename, int roomNum, const std::string& prizv);
bool PrintHotelFile(const std::string& filename);
int FindRoomBySurname(const std::string& filename, const std::string& prizv);
