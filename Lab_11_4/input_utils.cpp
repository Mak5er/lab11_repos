// input_utils.cpp (Lab_11_4)
// Reva Maksym, RI-13, Variant 23
// Module 1 implementation: line and single-word validation

#include "input_utils.h"

#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <iostream>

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

string ReadWord(const string& prompt)
{
    while (true)
    {
        string s = ReadLine(prompt);
        if (s.empty())
            return "";

        bool valid = true;
        for (size_t i = 0; i < s.size(); i++)
        {
            unsigned char uc = static_cast<unsigned char>(s[i]);
            if (isspace(uc) || ispunct(uc) || iscntrl(uc))
            {
                valid = false;
                break;
            }
        }
        if (valid)
            return s;
        cout << "Error! Enter a single word without spaces or punctuation." << endl;
    }
}
