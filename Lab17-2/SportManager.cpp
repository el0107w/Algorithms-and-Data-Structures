#include "SportManager.h"
#include "SportFactory.h"
#include "Football.h"
#include "Basketball.h"
#include "Tennis.h"
#include "Utils.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

using namespace std;

void SportManager::addGame() {
    cout << "\n1 - Футбол\n2 - Баскетбол\n3 - Теннис\n";
    int type = readInt("Выберите вид спорта: ", 1, 3);

    string name = readLine("Название: ");
    int players = readInt("Количество игроков (1-100): ", 1, 100);
    int popularity = readInt("Популярность (0-100): ", 0, 100);

    if (type == 1) {
        games.push_back(make_unique<Football>(name, players, popularity));
    }
    else if (type == 2) {
        games.push_back(make_unique<Basketball>(name, players, popularity));
    }
    else {
        games.push_back(make_unique<Tennis>(name, players, popularity));
    }

    cout << "Вид спорта успешно добавлен.\n";
}

void SportManager::showAll() const {
    if (games.empty()) {
        throw logic_error("Коллекция пуста, выводить нечего.");
    }

    cout << "\n--- СПИСОК ВИДОВ СПОРТА ---\n";
    for (const auto& game : games) {
        game->print();
    }
    cout << "----------------------------\n";
}

void SportManager::sortByPlayers() {
    if (games.empty()) {
        throw logic_error("Нечего сортировать: коллекция пуста.");
    }

    sort(games.begin(), games.end(),
        [](const unique_ptr<SportGame>& a,
            const unique_ptr<SportGame>& b) {
                return a->getPlayers() < b->getPlayers();
        });

    cout << "Отсортировано по количеству игроков.\n";
    showAll();
}

void SportManager::sortByPopularity() {
    if (games.empty()) {
        throw logic_error("Нечего сортировать: коллекция пуста.");
    }

    sort(games.begin(), games.end(),
        [](const unique_ptr<SportGame>& a,
            const unique_ptr<SportGame>& b) {
                return a->getPopularity() < b->getPopularity();
        });

    cout << "Отсортировано по популярности.\n";
    showAll();
}

void SportManager::searchByName() const {
    if (games.empty()) {
        throw logic_error("Коллекция пуста, поиск невозможен.");
    }

    string name = readLine("Введите название для поиска: ");

    auto it = find_if(games.begin(), games.end(),
        [&name](const unique_ptr<SportGame>& game) {
            return game->getName() == name;
        });

    if (it == games.end()) {
        cout << "Вид спорта с названием \"" << name << "\" не найден.\n";
    }
    else {
        cout << "Найдено:\n";
        (*it)->print();
    }
}

void SportManager::searchByType() const {
    if (games.empty()) {
        throw logic_error("Коллекция пуста, поиск невозможен.");
    }

    string type = readLine("Введите вид (Футбол/Баскетбол/Теннис): ");

    bool found = false;
    for (const auto& game : games) {
        if (game->getType() == type) {
            game->print();
            found = true;
        }
    }

    if (!found) {
        cout << "Виды спорта \"" << type << "\" не найдены.\n";
    }
}

void SportManager::removeByName() {
    if (games.empty()) {
        throw logic_error("Коллекция пуста, удалять нечего.");
    }

    string name = readLine("Введите название для удаления: ");

    auto it = find_if(games.begin(), games.end(),
        [&name](const unique_ptr<SportGame>& game) {
            return game->getName() == name;
        });

    if (it == games.end()) {
        throw out_of_range("Вид спорта с названием \"" + name + "\" не найден.");
    }

    games.erase(it);
    cout << "Вид спорта \"" << name << "\" удалён.\n";
}

void SportManager::saveToFile(const string& filename) const {
    ofstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для записи: " + filename);
    }

    for (const auto& game : games) {
        file << game->serialize() << '\n';
    }

    if (!file.good()) {
        throw runtime_error("Ошибка записи в файл: " + filename);
    }

    cout << "Данные сохранены в файл " << filename << "\n";
}

void SportManager::loadFromFile(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для чтения: " + filename);
    }

    vector<unique_ptr<SportGame>> temp;
    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        ++lineNumber;

        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string type, name, sPlayers, sPopularity;

        if (!getline(ss, type, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, sPlayers, '|') ||
            !getline(ss, sPopularity, '|')) {
            throw runtime_error("Некорректный формат строки " + to_string(lineNumber));
        }

        int players;
        int popularity;

        try {
            players = stoi(sPlayers);
            popularity = stoi(sPopularity);
        }
        catch (...) {
            throw runtime_error("Некорректные числовые данные в строке " + to_string(lineNumber));
        }

        try {
            temp.push_back(SportFactory::create(type, name, players, popularity));
        }
        catch (const exception& e) {
            throw runtime_error("Ошибка в строке " + to_string(lineNumber) + ": " + e.what());
        }
    }

    games.swap(temp);
    cout << "Загружено видов спорта: " << games.size() << "\n";
}

void SportManager::clear() {
    games.clear();
    cout << "Коллекция очищена.\n";
}