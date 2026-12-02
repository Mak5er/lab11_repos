// Lab_11_4.cpp
// Reva Maksym, RI-13, Variant 23
// Main module (Lab 11.4): Menu and automated demo for copying and word replacement

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

#include "file_words.h"
#include "input_utils.h"

using namespace std;

void RunAllAuto(const string& filename)
{
    if (!AutoCreateTextFile(filename))
    {
        cout << "Pomylka stvorennia failu \"" << filename << "\"." << endl;
        return;
    }

    string copyName = "copy_" + filename;
    if (!CopyTextFile(filename, copyName))
    {
        cout << "Pomylka stvorennia kopii \"" << copyName << "\"." << endl;
        return;
    }

    cout << "=== 1. Avtogenerovanyi fail ta yoho kopia ===" << endl;
    PrintTextFile(filename);
    cout << "Kopia zberezhena u \"" << copyName << "\"." << endl << endl;

    const string oldWord = "student";
    const string newWord = "bakalavr";
    int replaced = ReplaceWordInFile(filename, oldWord, newWord);

    cout << "=== 2. Zamina slova \"" << oldWord << "\" -> \"" << newWord
         << "\" u vkhidnomu faili ===" << endl;
    if (replaced >= 0)
    {
        cout << "Vikonano zamin: " << replaced << endl;
        PrintTextFile(filename);
        cout << "Kopia \"" << copyName << "\" zalyshylasia bez zmin:" << endl;
        PrintTextFile(copyName);
    }
    else
    {
        cout << "Pomylka zaminy sliv u faili." << endl;
    }
}

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    string filename = ReadLine("Vvedit imia vkhidnoho tekstovoho failu (napr. text.txt): ");

    int menuItem = 0;
    do
    {
        cout << endl << "Vyberit diiu (vkhidnyi fail: " << filename << "):" << endl;
        cout << "  [1] - vykonaty vsi dii avtomatychno (stvoryty + kopia + zamina slova)" << endl;
        cout << "  [2] - stvoryty vkhidnyi fail vruchnu" << endl;
        cout << "  [3] - perehlianuty vmist failu" << endl;
        cout << "  [4] - otrymaty kopiiu failu" << endl;
        cout << "  [5] - zaminyty vsi vkhodzhennia odnoho slova na inshe" << endl;
        cout << "  [6] - zminyty imia vkhidnoho failu" << endl;
        cout << "  [0] - vykhid" << endl;

        menuItem = ReadInt("Vvedit znachennia: ", 0, 6);
        cout << endl;

        switch (menuItem)
        {
        case 1:
            RunAllAuto(filename);
            break;
        case 2:
            if (CreateTextFile(filename))
                PrintTextFile(filename);
            else
                cout << "Pomylka stvorennia failu." << endl;
            break;
        case 3:
            if (!PrintTextFile(filename))
                cout << "Fail \"" << filename << "\" ne znaiideno. Spochatku stvorit yoho ([1] abo [2])." << endl;
            break;
        case 4:
        {
            string copyName = ReadLine("Vvedit imia failu-kopii (napr. copy_text.txt): ");
            if (CopyTextFile(filename, copyName))
            {
                cout << "Kopiiu stvoreno u \"" << copyName << "\"." << endl << endl;
                PrintTextFile(copyName);
            }
            else
            {
                cout << "Pomylka kopiiuvannia (perevirte isnuvannia failu ta vidminnist imen)." << endl;
            }
            break;
        }
        case 5:
        {
            string oldWord = ReadWord("Vvedit slovo, yake treba zaminyty: ");
            string newWord = ReadWord("Vvedit nove slovo: ");
            int count = ReplaceWordInFile(filename, oldWord, newWord);
            if (count >= 0)
            {
                cout << "Kilkist zamin: " << count << endl << endl;
                PrintTextFile(filename);
            }
            else
            {
                cout << "Pomylka obrobky failu \"" << filename << "\"." << endl;
            }
            break;
        }
        case 6:
            filename = ReadLine("Vvedit nove imia vkhidnoho failu: ");
            break;
        case 0:
            break;
        }
    } while (menuItem != 0);

    return 0;
}
