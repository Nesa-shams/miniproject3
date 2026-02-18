#pragma once
#include "Unit.h"

class CombatEngine {
public:
    static void resolve(Unit& attacker, Unit& defender);
};

inline Unit& operator>>(Unit& attacker, Unit& defender) {
    CombatEngine::resolve(attacker, defender);
    return attacker;
}
