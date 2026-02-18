#pragma once
#include <vector>
#include <iostream>
#include "Unit.h"

class GameMap {
private:
    int width{0};
    int height{0};

public:
    std::vector<std::vector<Unit*>> grid;

    GameMap(int w, int h);

    bool inBounds(Position p) const;
    bool isFree(Position p) const;

    void placeUnit(Unit* u, Position p);
    void moveUnit(Unit* u, Position to);

    void printMap();
};
