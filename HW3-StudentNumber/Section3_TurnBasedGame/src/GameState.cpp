#include "../include/GameState.h"
#include <iostream>

GameState::GameState(GameMap& m, TurnManager& t, std::vector<Unit*> u)
    : map(m), tm(t), units(std::move(u)) {}

void GameState::printState() {
    std::cout << "=== GameState ===\n";
    tm.printTurnInfo();
    map.printMap();
    std::cout << "Units:\n";
    for (auto* u : units) if (u) u->printStatus();
}
