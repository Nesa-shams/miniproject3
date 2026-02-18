#pragma once
#include <vector>
#include "GameMap.h"
#include "TurnManager.h"

class GameState {
private:
    GameMap& map;
    TurnManager& tm;
    std::vector<Unit*> units;

public:
    GameState(GameMap& map, TurnManager& tm, std::vector<Unit*> units);

    void printState();
};
