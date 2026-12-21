#include <iostream>
#include <clocale>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

#include "SportManager.h"
#include "Utils.h"

using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    setlocale(LC_ALL, "ru");

    SportManager manager;
    const string filename = "sport_games.txt";
    int choice;

    do {
        cout << " ÑÈÑÒÅÌÀ Ó×¨ÒÀ ÂÈÄÎÂ ÑÏÎÐÒÀ (âàð. 11)\n";
        cout << "1. Äîáàâèòü âèä ñïîðòà\n";
        cout << "2. Ïîêàçàòü âñå\n";
        cout << "3. Ñîðòèðîâàòü ïî êîëè÷åñòâó èãðîêîâ\n";
        cout << "4. Ñîðòèðîâàòü ïî ïîïóëÿðíîñòè\n";
        cout << "5. Íàéòè ïî íàçâàíèþ\n";
        cout << "6. Íàéòè ïî âèäó\n";
        cout << "7. Óäàëèòü ïî íàçâàíèþ\n";
        cout << "8. Ñîõðàíèòü â ôàéë\n";
        cout << "9. Çàãðóçèòü èç ôàéëà\n";
        cout << "10. Î÷èñòèòü êîëëåêöèþ\n";
        cout << "0. Âûõîä\n";

        choice = readInt("Âûáåðèòå äåéñòâèå: ", 0, 10);

        try {
            switch (choice) {
            case 1: manager.addGame(); break;
            case 2: manager.showAll(); break;
            case 3: manager.sortByPlayers(); break;
            case 4: manager.sortByPopularity(); break;
            case 5: manager.searchByName(); break;
            case 6: manager.searchByType(); break;
            case 7: manager.removeByName(); break;
            case 8: manager.saveToFile(filename); break;
            case 9: manager.loadFromFile(filename); break;
            case 10: manager.clear(); break;
            case 0: cout << "Âûõîä èç ïðîãðàììû.\n"; break;
            }
        }
        catch (const invalid_argument& e) {
            cerr << "\n[ÎØÈÁÊÀ ÂÂÎÄÀ] " << e.what() << "\n";
        }
        catch (const out_of_range& e) {
            cerr << "\n[ÎØÈÁÊÀ ÄÈÀÏÀÇÎÍÀ] " << e.what() << "\n";
        }
        catch (const logic_error& e) {
            cerr << "\n[ËÎÃÈ×ÅÑÊÀß ÎØÈÁÊÀ] " << e.what() << "\n";
        }
        catch (const runtime_error& e) {
            cerr << "\n[ÎØÈÁÊÀ ÔÀÉËÀ/ÄÀÍÍÛÕ] " << e.what() << "\n";
        }
        catch (const exception& e) {
            cerr << "\n[ÍÅÈÇÂÅÑÒÍÀß ÎØÈÁÊÀ] " << e.what() << "\n";
        }

    } while (choice != 0);

    return 0;
}
