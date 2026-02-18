#pragma once
#include <string>
#include <iostream>
#include "Position.h"

class Unit {
protected:
    int id{0};
    std::string name;
    int hp{100};
    int attackPower{10};
    int defensePower{5};
    Position pos;

public:
    Unit(int id, std::string name, int hp, int attackPower, int defensePower, Position pos);
    virtual ~Unit() = default;

    int getId() const { return id; }
    const std::string& getName() const { return name; }
    int getHp() const { return hp; }
    int getAttackPower() const { return attackPower; }
    int getDefensePower() const { return defensePower; }
    Position getPosition() const { return pos; }

    bool isAlive() const;

    virtual void move(Position target) = 0;
    virtual void attack(Unit& target) = 0;

    void printStatus();
    void receiveDamage(int dmg);

    bool operator>(const Unit& other) const;
};
