// Lab_11_1.cpp
// Reva Maksym, RI-13, Variant 23
// Lab 11.1: Character search in a text file (locate line i and position j of the 3rd comma)

#include <cerrno>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>

using namespace std;

int ReadInt(const string& prompt, int minVal, int maxVal)
{
    string s;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, s))
            return minVal;

        const char* start = s.c_str();
        while (*start == ' ' || *start == '\t' || *start == '\r')
            start++;

        if (*start != '\0')
        {
            char* end = nullptr;
            errno = 0;
            long val = strtol(start, &end, 10);
            while (end && (*end == ' ' || *end == '\t' || *end == '\r'))
                end++;
            if (errno == 0 && end && *end == '\0' && val >= minVal && val <= maxVal)
                return static_cast<int>(val);
        }
        cout << "Error! Enter integer [" << minVal << ".." << maxVal << "]." << endl;
    }
}

string ReadLine(const string& prompt)
{
    string s;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, s))
            return "";
        size_t first = s.find_first_not_of(" \t\r");
        if (first != string::npos)
        {
            size_t last = s.find_last_not_of(" \t\r");
            return s.substr(first, last - first + 1);
        }
        cout << "Error! String cannot be empty." << endl;
    }
}

bool AutoCreateFile(const string& filename)
{
    ofstream fout(filename);
    if (!fout)
        return false;

    const char* linesWithCommas[] = {
        "Pershyi riadok, de ye odna koma",
        "Tut, napryklad, ye vzhe dvi komy v teksti",
        "Student, yakyi vchyt C++, pyshe kod shvydko, ale uvazhno",
        "Lvivska politekhnika, korpus 5, audytoriia 302",
        "Algorytmizatsiia, struktury danykh, faily ta testy"
    };
    const char* fillerLines[] = {
        "Zvy chainyi riadok bez rozdilovykh znakiv",
        "Druhyi tekstovyi riadok dlia perevirky pozitsii",
        "Potochna obrobka failu bez zavantazhennia u masyv"
    };

    int nCom = static_cast<int>(sizeof(linesWithCommas) / sizeof(linesWithCommas[0]));
    int nFil = static_cast<int>(sizeof(fillerLines) / sizeof(fillerLines[0]));

    int totalLines = 4 + rand() % 3;
    int commaLine1 = rand() % totalLines;
    int commaLine2 = (commaLine1 + 1 + rand() % (totalLines - 1)) % totalLines;

    // Генеруємо мікс рядків і гарантуємо наявність щонайменше 3 ком у файлі
    for (int i = 0; i < totalLines; i++)
    {
        if (i == commaLine1 || i == commaLine2)
            fout << linesWithCommas[1 + rand() % (nCom - 1)] << '\n';
        else if (rand() % 2 == 0)
            fout << linesWithCommas[rand() % nCom] << '\n';
        else
            fout << fillerLines[rand() % nFil] << '\n';
    }
    return true;
}

bool CreateFileManual(const string& filename)
{
    ofstream fout(filename);
    if (!fout)
        return false;

    int count = ReadInt("Skilky riadkiv zapysaty u fail (1..20): ", 1, 20);
    for (int i = 0; i < count; i++)
    {
        string prompt = "  Riadok #" + to_string(i + 1) + ": ";
        string line;
        cout << prompt;
        if (!getline(cin, line))
            line = "";
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        fout << line << '\n';
    }
    return true;
}

bool PrintFile(const string& filename)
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

// Знаходить 1-based номер рядка lineNum та позицію у рядку posNum для 3-ї коми
bool FindThirdComma(const string& filename, int& lineNum, int& posNum)
{
    lineNum = -1;
    posNum = -1;

    ifstream fin(filename);
    if (!fin)
        return false;

    string line;
    int currentLine = 0;
    int commaCount = 0;

    while (getline(fin, line))
    {
        currentLine++;
        for (size_t j = 0; j < line.size(); j++)
        {
            if (line[j] == ',')
            {
                commaCount++;
                if (commaCount == 3)
                {
                    lineNum = currentLine;
                    posNum = static_cast<int>(j) + 1;
                    return true;
                }
            }
        }
    }
    return false;
}

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    cout << "Vyberit rezhym roboty z failom t:" << endl;
    cout << "  [1] - avtogeneruvaty fail i znaity 3-tiu komu" << endl;
    cout << "  [2] - stvoryty fail vruchnu i znaity 3-tiu komu" << endl;
    cout << "  [3] - vidkryty isnuiuchyi fail (vvesty imia failu)" << endl;

    int mode = ReadInt("Vvedit znachennia (1..3): ", 1, 3);
    string filename = "t.txt";

    if (mode == 3)
    {
        filename = ReadLine("Vvedit imia failu (napryklad t.txt): ");
    }
    else if (mode == 1)
    {
        filename = ReadLine("Imia failu dlia avtogeneratsii (napr. t.txt): ");
        if (!AutoCreateFile(filename))
        {
            cout << "Pomylka stvorennia failu \"" << filename << "\"." << endl;
            return 1;
        }
    }
    else
    {
        filename = ReadLine("Imia novoho failu (napr. t.txt): ");
        if (!CreateFileManual(filename))
        {
            cout << "Pomylka stvorennia failu \"" << filename << "\"." << endl;
            return 1;
        }
    }

    cout << endl;
    if (!PrintFile(filename))
    {
        cout << "Pomylka vidkryttia failu \"" << filename << "\"." << endl;
        return 1;
    }

    int row = -1;
    int col = -1;
    if (FindThirdComma(filename, row, col))
    {
        cout << "Tretia koma s(i, j) znaiidena:" << endl;
        cout << "  i (nomer riadka) = " << row << endl;
        cout << "  j (pozytsiia)    = " << col << endl;
    }
    else
    {
        cout << "U faili menshe trokh kom abo fail ne vdalosia prochytaty." << endl;
    }

    return 0;
}
