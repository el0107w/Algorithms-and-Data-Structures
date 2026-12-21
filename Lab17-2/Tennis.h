#pragma once
#include "SportGame.h"

class Tennis : public SportGame {
public:
    Tennis(const std::string& n, int p, int pop);

    void print() const override;
    std::string getType() const override;
    std::string serialize() const override;
};