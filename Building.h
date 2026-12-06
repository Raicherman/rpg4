#pragma once
#include <string>

struct Building {
    int id;
    std::string type;
    int x, y;
    int resources;

    Building(int i, std::string t, int x, int y)
        : id(i), type(t), x(x), y(y), resources(0) {
    }
};
