#pragma once
#include <vector>
#include <memory>
#include <string>
#include "SportGame.h"

class SportManager {
private:
    std::vector<std::unique_ptr<SportGame>> games;

public:
    void addGame();
    void showAll() const;
    void sortByPlayers();
    void sortByPopularity();
    void searchByName() const;
    void searchByType() const;
    void removeByName();
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void clear();
};