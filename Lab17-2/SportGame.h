#pragma once
#include <string>

class SportGame {
protected:
    std::string name;
    int players;
    int popularity;

public:
    SportGame(const std::string& n, int p, int pop);
    virtual ~SportGame() = default;

    virtual void print() const = 0;
    virtual std::string getType() const = 0;
    virtual std::string serialize() const = 0;

    std::string getName() const;
    int getPlayers() const;
    int getPopularity() const;
};