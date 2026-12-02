// Lab_11_3.cpp
// Reva Maksym, RI-13, Variant 23
// Main module (Lab 11.3): Menu and automated demo for hotel text file

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

#include "hotel_file.h"
#include "input_utils.h"

using namespace std;

void RunAllAuto(const string& filename)
{
    if (!AutoCreateHotelFile(filename))
    {
        cout << "Pomylka stvorennia failu \"" << filename << "\"." << endl;
        return;
    }
    cout << "=== 1. Avtogenerovanyi fail goteliu ===" << endl;
    PrintHotelFile(filename);

    // Знаходимо перший вільний номер для демонстрації поповнення
    int targetRoom = -1;
    for (int r = 1; r <= 15; r++)
    {
        if (CountOccupantsInRoom(filename, r) < GetRoomCapacity(r))
        {
            targetRoom = r;
            break;
        }
    }
    if (targetRoom != -1)
    {
        AppendGuestToFile(filename, targetRoom, "Novak");
        cout << "=== 2. Popovnennia (dodano Novak u nomer #" << targetRoom << ") ===" << endl;
        PrintHotelFile(filename);
    }

    int existingRoom = FindRoomBySurname(filename, "Novak");
    int absentRoom = FindRoomBySurname(filename, "Nevidomyi");

    cout << "=== 3. Poshuk meshkantsia za prizvyshchem ===" << endl;
    cout << "  Poshuk \"Novak\":     "
         << (existingRoom > 0 ? "prozhyvaie u nomeri #" + to_string(existingRoom) + " (" + GetRoomType(existingRoom) + ")." : "ne znaiideno.")
         << endl;
    cout << "  Poshuk \"Nevidomyi\": "
         << (absentRoom > 0 ? "prozhyvaie u nomeri #" + to_string(absentRoom) + "." : "meshkantsia ne znaiideno.")
         << endl;
}

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    string filename = ReadLine("Vvedit imia tekstovoho failu (napr. hotel.txt): ");

    int menuItem = 0;
    do
    {
        cout << endl << "Vyberit diiu (fail: " << filename << "):" << endl;
        cout << "  [1] - vykonaty vsi dii avtomatychno (generatsiia + popovnennia + poshuk)" << endl;
        cout << "  [2] - stvoryty fail i zapovnyty vruchnu" << endl;
        cout << "  [3] - perehlianuty vmist failu" << endl;
        cout << "  [4] - popovnyty fail novym meshkantsem" << endl;
        cout << "  [5] - znaity nomer kimnaty za prizvyshchem" << endl;
        cout << "  [6] - zminyty imia failu" << endl;
        cout << "  [0] - vykhid" << endl;

        menuItem = ReadInt("Vvedit znachennia: ", 0, 6);
        cout << endl;

        switch (menuItem)
        {
        case 1:
            RunAllAuto(filename);
            break;
        case 2:
            if (CreateHotelFile(filename))
                PrintHotelFile(filename);
            else
                cout << "Pomylka stvorennia failu." << endl;
            break;
        case 3:
            if (!PrintHotelFile(filename))
                cout << "Fail \"" << filename << "\" ne znaiideno. Spochatku stvorit yoho ([1] abo [2])." << endl;
            break;
        case 4:
        {
            int room = ReadInt("  nomer kimnaty (1..5 odnomisni, 6..15 dvomisni): ", 1, 15);
            int occ = CountOccupantsInRoom(filename, room);
            int cap = GetRoomCapacity(room);
            if (occ != -1 && occ >= cap)
            {
                cout << "Nomer #" << room << " (" << GetRoomType(room) << ") vzhe povnyi (" << occ << "/" << cap << ")." << endl;
                break;
            }
            string prizv = ReadLine("  prizvyshche meshkantsia: ");
            if (AppendGuestToFile(filename, room, prizv))
            {
                cout << "Zapys dodano." << endl << endl;
                PrintHotelFile(filename);
            }
            else
            {
                cout << "Pomylka zapysu u fail." << endl;
            }
            break;
        }
        case 5:
        {
            string prizv = ReadLine("  Vvedit prizvyshche meshkantsia: ");
            int room = FindRoomBySurname(filename, prizv);
            if (room == -2)
                cout << "Pomylka vidkryttia failu \"" << filename << "\"." << endl;
            else if (room == -1)
                cout << "Meshkantsia \"" << prizv << "\" ne znaiideno." << endl;
            else
                cout << "Meshkanets \"" << prizv << "\" prozhyvaie u nomeri #" << room
                     << " (" << GetRoomType(room) << ")." << endl;
            break;
        }
        case 6:
            filename = ReadLine("Vvedit nove imia failu: ");
            break;
        case 0:
            break;
        }
    } while (menuItem != 0);

    return 0;
}
