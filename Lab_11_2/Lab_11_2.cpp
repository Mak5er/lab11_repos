// Lab_11_2.cpp
// Reva Maksym, RI-13, Variant 23
// Lab 11.2: Word search in a text file (length of the longest word)

#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>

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

bool IsWordChar(char ch)
{
    unsigned char uc = static_cast<unsigned char>(ch);
    return !isspace(uc) && !ispunct(uc) && !iscntrl(uc);
}

bool AutoCreateFile(const string& filename)
{
    ofstream fout(filename);
    if (!fout)
        return false;

    const char* samples[] = {
        "Algorytmizatsiia ta programuvannia: robota z failamy.",
        "Student vyvchaie tekstovi potoky, tsikly i funktsii!",
        "Bahatomodulna arkhitektura; chystyj kod bez pomylok.",
        "Naydovshe slovo tut: rozrakhunkovo-grafichnyi? Ni, okremo!",
        "Kyrylychnyi translit: Informatyka, Fizyka, Matematyka."
    };
    const int nSamples = static_cast<int>(sizeof(samples) / sizeof(samples[0]));

    int totalLines = 3 + rand() % 3;
    int offset = rand() % nSamples;
    for (int i = 0; i < totalLines; i++)
        fout << samples[(offset + i) % nSamples] << '\n';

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

// Повертає довжину найдовшого слова (>= 0) або -1, якщо файл не вдалося відкрити
int FindLongestWordLength(const string& filename)
{
    ifstream fin(filename);
    if (!fin)
        return -1;

    int maxLen = 0;
    string line;
    while (getline(fin, line))
    {
        int curLen = 0;
        for (size_t i = 0; i < line.size(); i++)
        {
            if (IsWordChar(line[i]))
            {
                curLen++;
                if (curLen > maxLen)
                    maxLen = curLen;
            }
            else
            {
                curLen = 0;
            }
        }
    }
    return maxLen;
}

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    cout << "Vyberit rezhym roboty z failom t:" << endl;
    cout << "  [1] - avtogeneruvaty fail i znaity dovzhynu naidovshoho slova" << endl;
    cout << "  [2] - stvoryty fail vruchnu i znaity dovzhynu naidovshoho slova" << endl;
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

    int longest = FindLongestWordLength(filename);
    if (longest >= 0)
        cout << "Dovzhyna naidovshoho slova u faili: " << longest << endl;
    else
        cout << "Pomylka chytannia failu \"" << filename << "\"." << endl;

    return 0;
}
