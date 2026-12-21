#include "Football.h"
#include <iostream>
#include <iomanip>

using namespace std;

Football::Football(const string& n, int p, int pop)
    : SportGame(n, p, pop) {
}

void Football::print() const {
    cout << left << setw(12) << "[Футбол]"
        << " Название: " << setw(22) << name
        << " Игроков: " << setw(5) << players
        << " Популярность: " << popularity << endl;
}

string Football::getType() const {
    return "Футбол";
}

string Football::serialize() const {
    return "Football|" + name + "|" +
        to_string(players) + "|" +
        to_string(popularity);
}