// UnitTest_11_3.cpp
// Reva Maksym
// Multi-module unit test for Lab_11_3 (hotel_file module)

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstdio>
#include "../Lab_11_3/input_utils.h"
#include "../Lab_11_3/hotel_file.h"

TEST_SUITE("UnitTest_11_3")
{
    TEST_CASE("GetRoomCapacity and GetRoomType distinguish single (1..5) and double (6..15) rooms")
    {
        CHECK(GetRoomCapacity(1) == 1);
        CHECK(GetRoomCapacity(5) == 1);
        CHECK(GetRoomCapacity(6) == 2);
        CHECK(GetRoomCapacity(15) == 2);
        CHECK(GetRoomCapacity(16) == 0);

        CHECK(GetRoomType(1) == "Odnomisnyi");
        CHECK(GetRoomType(10) == "Dvomisnyi");
    }

    TEST_CASE("AppendGuestToFile enforces capacities and FindRoomBySurname locates guests")
    {
        const std::string path = "/tmp/lab11_ut_11_3.txt";
        std::remove(path.c_str());

        // Single room #2 accepts 1 guest, rejects 2nd
        CHECK(AppendGuestToFile(path, 2, "Ivanenko") == true);
        CHECK(CountOccupantsInRoom(path, 2) == 1);
        CHECK(AppendGuestToFile(path, 2, "Petrenko") == false);

        // Double room #7 accepts 2 guests, rejects 3rd
        CHECK(AppendGuestToFile(path, 7, "Kovalenko") == true);
        CHECK(AppendGuestToFile(path, 7, "Shevchenko") == true);
        CHECK(CountOccupantsInRoom(path, 7) == 2);
        CHECK(AppendGuestToFile(path, 7, "Bondar") == false);

        CHECK(FindRoomBySurname(path, "Ivanenko") == 2);
        CHECK(FindRoomBySurname(path, "Shevchenko") == 7);
        CHECK(FindRoomBySurname(path, "Nevidomyi") == -1);
        CHECK(FindRoomBySurname("/tmp/lab11_missing_11_3.txt", "Ivanenko") == -2);

        std::remove(path.c_str());
    }

    TEST_CASE("AutoCreateHotelFile writes valid room allocations within capacity")
    {
        srand(99);
        const std::string path = "/tmp/lab11_ut_11_3_auto.txt";
        CHECK(AutoCreateHotelFile(path) == true);
        for (int r = 1; r <= 15; r++)
        {
            int occ = CountOccupantsInRoom(path, r);
            CHECK(occ >= 0);
            CHECK(occ <= GetRoomCapacity(r));
        }
        std::remove(path.c_str());
    }
}
