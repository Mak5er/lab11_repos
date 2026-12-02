// UnitTest_11_1.cpp
// Reva Maksym
// Unit test for Lab_11_1.cpp (finding the 3rd comma in a text file)

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstdio>
#define main lab_11_1_main
#include "../Lab_11_1/Lab_11_1.cpp"
#undef main

TEST_SUITE("UnitTest_11_1")
{
    TEST_CASE("FindThirdComma finds exact 1-based line and position across lines")
    {
        const std::string path = "/tmp/lab11_ut_11_1.txt";
        {
            std::ofstream fout(path);
            fout << "one, two\n"
                 << "no commas here\n"
                 << "three,four, five\n";
        }

        int lineNum = 0, posNum = 0;
        CHECK(FindThirdComma(path, lineNum, posNum) == true);
        CHECK(lineNum == 3);
        CHECK(posNum == 11); // "three,four," -> 11th char

        std::remove(path.c_str());
    }

    TEST_CASE("FindThirdComma finds 3rd comma on first line and rejects < 3 commas")
    {
        const std::string path3 = "/tmp/lab11_ut_11_1_same.txt";
        const std::string path2 = "/tmp/lab11_ut_11_1_few.txt";
        {
            std::ofstream fout(path3);
            fout << "a,b,c,d\n";
        }
        {
            std::ofstream fout(path2);
            fout << "only,two,\n";
        }

        int lineNum = 0, posNum = 0;
        CHECK(FindThirdComma(path3, lineNum, posNum) == true);
        CHECK(lineNum == 1);
        CHECK(posNum == 6);

        CHECK(FindThirdComma(path2, lineNum, posNum) == false);
        CHECK(lineNum == -1);
        CHECK(posNum == -1);
        CHECK(FindThirdComma("/tmp/lab11_nonexistent_11_1.txt", lineNum, posNum) == false);

        std::remove(path3.c_str());
        std::remove(path2.c_str());
    }

    TEST_CASE("AutoCreateFile always generates a file with at least 3 commas")
    {
        srand(42);
        const std::string path = "/tmp/lab11_ut_11_1_auto.txt";
        CHECK(AutoCreateFile(path) == true);
        int lineNum = 0, posNum = 0;
        CHECK(FindThirdComma(path, lineNum, posNum) == true);
        CHECK(lineNum >= 1);
        CHECK(posNum >= 1);
        std::remove(path.c_str());
    }
}
