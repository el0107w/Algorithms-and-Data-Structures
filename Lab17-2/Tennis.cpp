#include "Tennis.h"
#include <iostream>
#include <iomanip>

using namespace std;

Tennis::Tennis(const string& n, int p, int pop)
    : SportGame(n, p, pop) {
}

void Tennis::print() const {
    cout << left << setw(12) << "[Теннис]"
        << " Название: " << setw(22) << name
        << " Игроков: " << setw(5) << players
        << " Популярность: " << popularity << endl;
}

string Tennis::getType() const {
    return "Теннис";
}

string Tennis::serialize() const {
    return "Tennis|" + name + "|" +
        to_string(players) + "|" +
        to_string(popularity);
}