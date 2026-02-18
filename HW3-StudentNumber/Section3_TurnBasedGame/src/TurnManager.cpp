#include "../include/TurnManager.h"

int TurnManager::currentTurn = 1;

void TurnManager::setTurnOrder(const std::vector<Unit*>& order) {
    turnOrder = order;
    idx = 0;
    currentTurn = 1;
}

Unit* TurnManager::getCurrentUnit() {
    if (turnOrder.empty()) return nullptr;
    return turnOrder[idx % turnOrder.size()];
}

void TurnManager::nextTurn() {
    if (turnOrder.empty()) return;
    idx = (idx + 1) % turnOrder.size();
    ++currentTurn;
}

bool TurnManager::isGameOver() const {
    int alive = 0;
    for (auto* u : turnOrder) if (u && u->isAlive()) ++alive;
    return alive <= 1;
}

void TurnManager::printTurnInfo() {
    std::cout << "Turn #" << currentTurn << " | Current: ";
    if (auto* u = getCurrentUnit()) std::cout << u->getName() << "\n";
    else std::cout << "(none)\n";
}
