#pragma once
#include "Unit.h"

class Warrior : public Unit {
public:
    using Unit::Unit;
    void move(Position target) override;
    void attack(Unit& target) override;
};

class Archer : public Unit {
public:
    using Unit::Unit;
    void move(Position target) override;
    void attack(Unit& target) override;
};
