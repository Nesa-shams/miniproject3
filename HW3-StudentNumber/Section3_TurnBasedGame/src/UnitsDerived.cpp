#include "../include/UnitsDerived.h"
#include <stdexcept>

void Warrior::move(Position target) {
    if (pos.distanceTo(target) > 1)
        throw std::runtime_error("Warrior can move max 1 step");
    pos = target;
}

void Warrior::attack(Unit& target) {
    if (!isAlive()) throw std::runtime_error("Dead unit cannot attack");
    if (!target.isAlive()) throw std::runtime_error("Cannot attack dead target");
    if (pos.distanceTo(target.getPosition()) > 1)
        throw std::runtime_error("Warrior attack range is 1");

    int dmg = attackPower - target.getDefensePower();
    if (dmg < 1) dmg = 1;
    target.receiveDamage(dmg);
}

void Archer::move(Position target) {
    if (pos.distanceTo(target) > 2)
        throw std::runtime_error("Archer can move max 2 steps");
    pos = target;
}

void Archer::attack(Unit& target) {
    if (!isAlive()) throw std::runtime_error("Dead unit cannot attack");
    if (!target.isAlive()) throw std::runtime_error("Cannot attack dead target");
    if (pos.distanceTo(target.getPosition()) > 3)
        throw std::runtime_error("Archer attack range is 3");

    int dmg = attackPower - (target.getDefensePower() / 2);
    if (dmg < 1) dmg = 1;
    target.receiveDamage(dmg);
}
