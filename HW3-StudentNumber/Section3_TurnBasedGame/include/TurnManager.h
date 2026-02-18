#pragma once
#include <vector>
#include <iostream>
#include "Unit.h"

class TurnManager {
private:
    std::vector<Unit*> turnOrder;
    size_t idx{0};

public:
    static int currentTurn;

    void setTurnOrder(const std::vector<Unit*>& order);
    Unit* getCurrentUnit();
    void nextTurn();

    bool isGameOver() const;
    void printTurnInfo();
};
