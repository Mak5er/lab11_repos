// UnitTest_11_4.cpp
// Reva Maksym
// Multi-module unit test for Lab_11_4 (file_words module)

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstdio>
#include <fstream>
#include "../Lab_11_4/input_utils.h"
#include "../Lab_11_4/file_words.h"

TEST_SUITE("UnitTest_11_4")
{
    TEST_CASE("ReplaceWordInLine replaces whole words only and preserves boundaries")
    {
        int count = 0;
        std::string out = ReplaceWordInLine("student, studentskyi, student!", "student", "bakalavr", count);
        CHECK(count == 2);
        CHECK(out == "bakalavr, studentskyi, bakalavr!");

        // Even when newWord contains oldWord, single-pass replacement never loops infinitely
        std::string out2 = ReplaceWordInLine("cat scatter cat", "cat", "cat_v2", count);
        CHECK(count == 2);
        CHECK(out2 == "cat_v2 scatter cat_v2");
    }

    TEST_CASE("CopyTextFile copies lines and rejects copying file onto itself")
    {
        const std::string src = "/tmp/lab11_ut_11_4_src.txt";
        const std::string dst = "/tmp/lab11_ut_11_4_dst.txt";
        {
            std::ofstream fout(src);
            fout << "line one student\n"
                 << "line two code\n";
        }

        CHECK(CopyTextFile(src, src) == false);
        CHECK(CopyTextFile(src, dst) == true);

        std::ifstream fdst(dst);
        std::string l1, l2;
        CHECK(static_cast<bool>(std::getline(fdst, l1)));
        CHECK(static_cast<bool>(std::getline(fdst, l2)));
        CHECK(l1 == "line one student");
        CHECK(l2 == "line two code");

        std::remove(src.c_str());
        std::remove(dst.c_str());
    }

    TEST_CASE("ReplaceWordInFile keeps copy unchanged while updating input file")
    {
        const std::string src = "/tmp/lab11_ut_11_4_rep.txt";
        const std::string copy = "/tmp/lab11_ut_11_4_rep_copy.txt";
        CHECK(AutoCreateTextFile(src) == true);
        CHECK(CopyTextFile(src, copy) == true);

        int replaced = ReplaceWordInFile(src, "student", "bakalavr");
        CHECK(replaced >= 2);
        CHECK(ReplaceWordInFile(src, "bakalavr", "magistr") == replaced);
        CHECK(ReplaceWordInFile("/tmp/lab11_missing_11_4.txt", "a", "b") == -1);

        // Original copy still contains "student"
        int unchangedCheck = ReplaceWordInFile(copy, "student", "test");
        CHECK(unchangedCheck == replaced);

        std::remove(src.c_str());
        std::remove(copy.c_str());
    }
}
