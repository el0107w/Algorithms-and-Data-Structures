#pragma once
#include "SportGame.h"

class Basketball : public SportGame {
public:
    Basketball(const std::string& n, int p, int pop);

    void print() const override;
    std::string getType() const override;
    std::string serialize() const override;
};
