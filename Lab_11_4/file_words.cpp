// file_words.cpp (Lab_11_4)
// Reva Maksym, RI-13, Variant 23
// Module 2 implementation: streaming text-file copy and word replacement (no full-file array)

#include "file_words.h"
#include "input_utils.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>

using namespace std;

bool IsWordChar(char ch)
{
    unsigned char uc = static_cast<unsigned char>(ch);
    return !isspace(uc) && !ispunct(uc) && !iscntrl(uc);
}

// Замінює в рядку лише цілі входження слова oldWord на newWord (без підрядків усередині інших слів)
string ReplaceWordInLine(const string& line, const string& oldWord,
                         const string& newWord, int& replacedCount)
{
    replacedCount = 0;
    if (oldWord.empty())
        return line;

    string res;
    res.reserve(line.size());
    size_t i = 0;
    while (i < line.size())
    {
        if (IsWordChar(line[i]))
        {
            size_t j = i;
            while (j < line.size() && IsWordChar(line[j]))
                j++;
            if (line.compare(i, j - i, oldWord) == 0)
            {
                res += newWord;
                replacedCount++;
            }
            else
            {
                res.append(line, i, j - i);
            }
            i = j;
        }
        else
        {
            res.push_back(line[i]);
            i++;
        }
    }
    return res;
}

bool AutoCreateTextFile(const string& filename)
{
    ofstream fout(filename);
    if (!fout)
        return false;

    const char* extraLines[] = {
        "Kozen student navchaie C++ ta robyt laboratorku.",
        "Studentskyi kvytok i student razom u teksty: student.",
        "Dlia zaminy slova student vykorystovuimo potokovu obrobku failiv!",
        "Algorytmizatsiia i programuvannia: robota z failamy bez masyviv."
    };

    fout << "Pershyi student vidkryv fail i zapysav student." << '\n';
    int nExtra = static_cast<int>(sizeof(extraLines) / sizeof(extraLines[0]));
    int start = rand() % nExtra;
    for (int k = 0; k < 3; k++)
        fout << extraLines[(start + k) % nExtra] << '\n';

    return true;
}

bool CreateTextFile(const string& filename)
{
    ofstream fout(filename);
    if (!fout)
        return false;

    int count = ReadInt("Skilky riadkiv zapysaty u fail (1..20): ", 1, 20);
    for (int i = 0; i < count; i++)
    {
        string line;
        cout << "  Riadok #" << i + 1 << ": ";
        if (!getline(cin, line))
            line = "";
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        fout << line << '\n';
    }
    return true;
}

bool PrintTextFile(const string& filename)
{
    ifstream fin(filename);
    if (!fin)
        return false;

    cout << "Vmist failu \"" << filename << "\":" << endl;
    cout << "----------------------------------------" << endl;
    string line;
    int lineNum = 0;
    while (getline(fin, line))
    {
        lineNum++;
        cout << "  " << lineNum << ": " << line << endl;
    }
    if (lineNum == 0)
        cout << "  (fail porozhnii)" << endl;
    cout << "----------------------------------------" << endl;
    return true;
}

bool CopyTextFile(const string& srcFilename, const string& dstFilename)
{
    if (srcFilename.empty() || dstFilename.empty() || srcFilename == dstFilename)
        return false;

    ifstream fin(srcFilename);
    if (!fin)
        return false;

    ofstream fout(dstFilename);
    if (!fout)
        return false;

    string line;
    while (getline(fin, line))
        fout << line << '\n';

    return static_cast<bool>(fout);
}

// Потоково замінює всі входження oldWord на newWord через тимчасовий файл; повертає кількість замін або -1
int ReplaceWordInFile(const string& filename, const string& oldWord, const string& newWord)
{
    if (filename.empty() || oldWord.empty())
        return -1;

    ifstream fin(filename);
    if (!fin)
        return -1;

    string tmpName = filename + ".tmp";
    ofstream fout(tmpName);
    if (!fout)
        return -1;

    int totalReplaced = 0;
    string line;
    while (getline(fin, line))
    {
        int lineCount = 0;
        fout << ReplaceWordInLine(line, oldWord, newWord, lineCount) << '\n';
        totalReplaced += lineCount;
    }

    bool writeOk = static_cast<bool>(fout);
    fin.close();
    fout.close();

    if (!writeOk || remove(filename.c_str()) != 0 || rename(tmpName.c_str(), filename.c_str()) != 0)
        return -1;

    return totalReplaced;
}
