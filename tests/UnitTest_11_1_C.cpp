// UnitTest_11_1_C.cpp
// Reva Maksym
// Unit test for Lab_11_1_C.c (compiled as C17, tested with doctest)

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstdio>
#include <cstdlib>

extern "C" {
int AutoCreateFile(const char *filename);
int FindThirdComma(const char *filename, int *lineNum, int *posNum);
}

TEST_SUITE("UnitTest_11_1_C")
{
    TEST_CASE("FindThirdComma finds exact 1-based line and position across lines")
    {
        const char *path = "/tmp/lab11_ut_11_1_c.txt";
        FILE *fout = fopen(path, "w");
        REQUIRE(fout != nullptr);
        fputs("one, two\nno commas here\nthree,four, five\n", fout);
        fclose(fout);

        int lineNum = 0, posNum = 0;
        CHECK(FindThirdComma(path, &lineNum, &posNum) == 1);
        CHECK(lineNum == 3);
        CHECK(posNum == 11);

        remove(path);
    }

    TEST_CASE("FindThirdComma handles single line and rejects fewer than 3 commas")
    {
        const char *path3 = "/tmp/lab11_ut_11_1_c_same.txt";
        const char *path2 = "/tmp/lab11_ut_11_1_c_few.txt";

        FILE *f3 = fopen(path3, "w");
        REQUIRE(f3 != nullptr);
        fputs("a,b,c,d\n", f3);
        fclose(f3);

        FILE *f2 = fopen(path2, "w");
        REQUIRE(f2 != nullptr);
        fputs("only,two,\n", f2);
        fclose(f2);

        int lineNum = 0, posNum = 0;
        CHECK(FindThirdComma(path3, &lineNum, &posNum) == 1);
        CHECK(lineNum == 1);
        CHECK(posNum == 6);

        CHECK(FindThirdComma(path2, &lineNum, &posNum) == 0);
        CHECK(lineNum == -1);
        CHECK(posNum == -1);
        CHECK(FindThirdComma("/tmp/lab11_missing_c.txt", &lineNum, &posNum) == 0);

        remove(path3);
        remove(path2);
    }

    TEST_CASE("AutoCreateFile always generates at least 3 commas")
    {
        srand(42);
        const char *path = "/tmp/lab11_ut_11_1_c_auto.txt";
        CHECK(AutoCreateFile(path) == 1);

        int lineNum = 0, posNum = 0;
        CHECK(FindThirdComma(path, &lineNum, &posNum) == 1);
        CHECK(lineNum >= 1);
        CHECK(posNum >= 1);

        remove(path);
    }
}
