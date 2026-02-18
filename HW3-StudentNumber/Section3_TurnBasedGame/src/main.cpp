#include "../include/UnitsDerived.h"
#include "../include/GameMap.h"
#include "../include/TurnManager.h"
#include "../include/CombatEngine.h"
#include "../include/GameState.h"
#include <iostream>

int main() {
    Warrior w(1, "Warrior", 120, 18, 8, Position(0,0));
    Archer  a(2, "Archer",  90, 16, 4, Position(2,0));

    GameMap map(5, 5);
    map.placeUnit(&w, w.getPosition());
    map.placeUnit(&a, a.getPosition());

    TurnManager tm;
    tm.setTurnOrder({&w, &a});

    GameState gs(map, tm, {&w, &a});
    gs.printState();

    try {
        w.move(Position(1,0));
        map.moveUnit(&w, w.getPosition());
        w >> a;
        tm.nextTurn();
        gs.printState();

        a >> w;
        tm.nextTurn();
        gs.printState();
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    return 0;
}
