#include "SportFactory.h"
#include "Football.h"
#include "Basketball.h"
#include "Tennis.h"
#include <stdexcept>

using namespace std;

unique_ptr<SportGame> SportFactory::create(
    const string& type,
    const string& name,
    int players,
    int popularity
) {
    if (type == "Football") {
        return make_unique<Football>(name, players, popularity);
    }
    if (type == "Basketball") {
        return make_unique<Basketball>(name, players, popularity);
    }
    if (type == "Tennis") {
        return make_unique<Tennis>(name, players, popularity);
    }
    throw runtime_error("Неизвестный вид спорта в файле: " + type);
}