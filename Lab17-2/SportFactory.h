#pragma once
#include <memory>
#include <string>
#include "SportGame.h"

class SportFactory {
public:
    static std::unique_ptr<SportGame> create(
        const std::string& type,
        const std::string& name,
        int players,
        int popularity
    );
};