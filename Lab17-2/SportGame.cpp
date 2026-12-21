#include "SportGame.h"
#include <stdexcept>

using namespace std;

SportGame::SportGame(const string& n, int p, int pop)
    : name(n), players(p), popularity(pop) {
    if (n.empty()) {
        throw invalid_argument("Название не может быть пустым");
    }
    if (p < 1 || p > 100) {
        throw out_of_range("Количество игроков должно быть от 1 до 100");
    }
    if (pop < 0 || pop > 100) {
        throw out_of_range("Популярность должна быть от 0 до 100");
    }
}

string SportGame::getName() const { return name; }
int SportGame::getPlayers() const { return players; }
int SportGame::getPopularity() const { return popularity; }