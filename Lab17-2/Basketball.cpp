#include "Basketball.h"
#include <iostream>
#include <iomanip>

using namespace std;

Basketball::Basketball(const string& n, int p, int pop)
    : SportGame(n, p, pop) {
}

void Basketball::print() const {
    cout << left << setw(12) << "[Баскетбол]"
        << " Название: " << setw(22) << name
        << " Игроков: " << setw(5) << players
        << " Популярность: " << popularity << endl;
}

string Basketball::getType() const {
    return "Баскетбол";
}

string Basketball::serialize() const {
    return "Basketball|" + name + "|" +
        to_string(players) + "|" +
        to_string(popularity);
}