#pragma once
#include <iostream>

class Position {
public:
    int x{0};
    int y{0};

    Position() = default;
    Position(int x_, int y_) : x(x_), y(y_) {}

    bool operator==(const Position& other) const;
    bool operator<(const Position& other) const;

    int distanceTo(const Position& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Position& p);
};
