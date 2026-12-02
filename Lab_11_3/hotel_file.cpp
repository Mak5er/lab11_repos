// hotel_file.cpp (Lab_11_3)
// Reva Maksym, RI-13, Variant 23
// Module 2 implementation: streaming hotel text file management

#include "hotel_file.h"
#include "input_utils.h"

#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

using namespace std;

int GetRoomCapacity(int roomNum)
{
    if (roomNum >= 1 && roomNum <= 5)
        return 1;
    if (roomNum >= 6 && roomNum <= 15)
        return 2;
    return 0;
}

string GetRoomType(int roomNum)
{
    if (roomNum >= 1 && roomNum <= 5)
        return "Odnomisnyi";
    if (roomNum >= 6 && roomNum <= 15)
        return "Dvomisnyi";
    return "Invalid";
}

// Потоково підраховує кількість мешканців у заданому номері без завантаження файлу в масив
int CountOccupantsInRoom(const string& filename, int roomNum)
{
    ifstream fin(filename);
    if (!fin)
        return -1;

    int count = 0;
    string line;
    while (getline(fin, line))
    {
        istringstream iss(line);
        int r = 0;
        string prizv;
        if (iss >> r)
        {
            getline(iss >> ws, prizv);
            if (!prizv.empty() && r == roomNum)
                count++;
        }
    }
    return count;
}

bool AutoCreateHotelFile(const string& filename)
{
    ofstream fout(filename);
    if (!fout)
        return false;

    const char* surnames[] = {
        "Ivanenko", "Petrenko", "Kovalenko", "Melnyk", "Shevchenko",
        "Bondar", "Tkachenko", "Kravchenko", "Oliinyk", "Savchenko",
        "Hnatiuk", "Boiko", "Yakovenko", "Lysenko", "Pavlenko",
        "Romanenko", "Polishchuk", "Marchenko", "Dmytruk", "Sydorenko"
    };
    const int pool = static_cast<int>(sizeof(surnames) / sizeof(surnames[0]));

    int perm[20];
    for (int i = 0; i < pool; i++)
        perm[i] = i;
    for (int i = pool - 1; i > 0; i--)
        swap(perm[i], perm[rand() % (i + 1)]);

    int idx = 0;
    // Заселяємо частину номерів 1..15 напряму у файл, дотримуючись місткості кожного номера
    for (int room = 1; room <= 15 && idx < pool; room++)
    {
        int cap = GetRoomCapacity(room);
        int guests = (room == 1 || room == 6 || room == 12) ? cap : (rand() % (cap + 1));
        for (int g = 0; g < guests && idx < pool; g++)
            fout << room << ' ' << surnames[perm[idx++]] << '\n';
    }
    return true;
}

bool CreateHotelFile(const string& filename)
{
    ofstream fout(filename);
    if (!fout)
        return false;
    fout.close();

    int count = ReadInt("Skilky zapysiv pro meshkantsiv dodaty (1..25): ", 1, 25);
    for (int i = 0; i < count; i++)
    {
        cout << "Zapys #" << i + 1 << ":" << endl;
        while (true)
        {
            int room = ReadInt("  nomer kimnaty (1..5 odnomisni, 6..15 dvomisni): ", 1, 15);
            int occ = CountOccupantsInRoom(filename, room);
            int cap = GetRoomCapacity(room);
            if (occ >= 0 && occ < cap)
            {
                string prizv = ReadLine("  prizvyshche meshkantsia: ");
                AppendGuestToFile(filename, room, prizv);
                break;
            }
            cout << "Nomer " << room << " (" << GetRoomType(room) << ") vzhe zapovnenyi! Vyberit inshyi." << endl;
        }
    }
    return true;
}

bool AppendGuestToFile(const string& filename, int roomNum, const string& prizv)
{
    int cap = GetRoomCapacity(roomNum);
    if (cap == 0 || prizv.empty())
        return false;

    int occ = CountOccupantsInRoom(filename, roomNum);
    if (occ == -1)
        occ = 0; // якщо файл ще не існує, буде створений нижче
    if (occ >= cap)
        return false;

    ofstream fout(filename, ios::app);
    if (!fout)
        return false;

    fout << roomNum << ' ' << prizv << '\n';
    return true;
}

bool PrintHotelFile(const string& filename)
{
    ifstream fin(filename);
    if (!fin)
        return false;

    cout << "Spysok meshkantsiv goteliu (fail \"" << filename << "\"):" << endl;
    cout << "+----+-------+-------------+------------------+" << endl;
    cout << "| #  | Nomer | Typ nomera  | Prizvyshche      |" << endl;
    cout << "+----+-------+-------------+------------------+" << endl;

    string line;
    int idx = 0;
    while (getline(fin, line))
    {
        istringstream iss(line);
        int room = 0;
        string prizv;
        if (iss >> room)
        {
            getline(iss >> ws, prizv);
            if (!prizv.empty())
            {
                idx++;
                cout << "| " << setw(2) << right << idx << " "
                     << "| " << setw(5) << right << room << " "
                     << "| " << setw(11) << left << GetRoomType(room) << " "
                     << "| " << setw(16) << left << prizv << " |" << endl;
            }
        }
    }
    if (idx == 0)
        cout << "|              (fail porozhnii)                |" << endl;
    cout << "+----+-------+-------------+------------------+" << endl << endl;
    return true;
}

// Потоково шукає перше поселення вказаного мешканця; повертає номер 1..15, -1 або -2 (помилка файлу)
int FindRoomBySurname(const string& filename, const string& prizv)
{
    ifstream fin(filename);
    if (!fin)
        return -2;

    string line;
    while (getline(fin, line))
    {
        istringstream iss(line);
        int room = 0;
        string currentPrizv;
        if (iss >> room)
        {
            getline(iss >> ws, currentPrizv);
            if (!currentPrizv.empty() && currentPrizv == prizv)
                return room;
        }
    }
    return -1;
}
