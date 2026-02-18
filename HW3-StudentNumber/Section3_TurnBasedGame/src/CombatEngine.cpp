#include "../include/CombatEngine.h"

void CombatEngine::resolve(Unit& attacker, Unit& defender) {
    attacker.attack(defender);
}
