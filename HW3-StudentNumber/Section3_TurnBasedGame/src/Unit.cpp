#include "../include/Unit.h"
#include <stdexcept>
#include <algorithm>

Unit::Unit(int id_, std::string name_, int hp_, int atk, int def, Position p)
    : id(id_), name(std::move(name_)), hp(hp_), attackPower(atk), defensePower(def), pos(p) {
    if (id <= 0) throw std::invalid_argument("Unit id must be positive");
    if (hp <= 0) throw std::invalid_argument("Unit hp must be positive");
}

bool Unit::isAlive() const {
    return hp > 0;
}

void Unit::receiveDamage(int dmg) {
    if (dmg < 0) dmg = 0;
    hp = std::max(0, hp - dmg);
}

void Unit::printStatus() {
    std::cout << "Unit#" << id << " " << name
              << " HP=" << hp
              << " ATK=" << attackPower
              << " DEF=" << defensePower
              << " POS=" << pos
              << (isAlive() ? "" : " [DEAD]")
              << "\n";
}

bool Unit::operator>(const Unit& other) const {
    int s1 = hp + attackPower + defensePower;
    int s2 = other.hp + other.attackPower + other.defensePower;
    return s1 > s2;
}
