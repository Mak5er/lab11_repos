// UnitTest_11_2.cpp
// Reva Maksym
// Unit test for Lab_11_2.cpp (longest word length in a text file)

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstdio>
#define main lab_11_2_main
#include "../Lab_11_2/Lab_11_2.cpp"
#undef main

TEST_SUITE("UnitTest_11_2")
{
    TEST_CASE("IsWordChar distinguishes word characters from spaces and punctuation")
    {
        CHECK(IsWordChar('a') == true);
        CHECK(IsWordChar('Z') == true);
        CHECK(IsWordChar('5') == true);
        CHECK(IsWordChar(' ') == false);
        CHECK(IsWordChar('\t') == false);
        CHECK(IsWordChar(',') == false);
        CHECK(IsWordChar('.') == false);
        CHECK(IsWordChar('-') == false);
        CHECK(IsWordChar('!') == false);
    }

    TEST_CASE("FindLongestWordLength ignores punctuation, spaces, and line breaks")
    {
        const std::string path = "/tmp/lab11_ut_11_2.txt";
        {
            std::ofstream fout(path);
            fout << "hi, word!\n"
                 << "super-duper? programuvannia.\n"
                 << "abcde\n";
        }
        // Hyphen separates "super" (5) and "duper" (5); "programuvannia" is 14
        CHECK(FindLongestWordLength(path) == 14);

        const std::string emptyPath = "/tmp/lab11_ut_11_2_empty.txt";
        {
            std::ofstream fout(emptyPath);
            fout << "   ... !!!   \n";
        }
        CHECK(FindLongestWordLength(emptyPath) == 0);
        CHECK(FindLongestWordLength("/tmp/lab11_nonexistent_11_2.txt") == -1);

        std::remove(path.c_str());
        std::remove(emptyPath.c_str());
    }

    TEST_CASE("AutoCreateFile produces non-empty readable words")
    {
        srand(77);
        const std::string path = "/tmp/lab11_ut_11_2_auto.txt";
        CHECK(AutoCreateFile(path) == true);
        CHECK(FindLongestWordLength(path) >= 10);
        std::remove(path.c_str());
    }
}
