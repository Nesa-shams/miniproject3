#pragma once
#include <iostream>
#include "Time.h"

class TimeInterval {
private:
    Time start;
    Time end;

public:
    TimeInterval() = default;
    TimeInterval(const Time& s, const Time& e);

    const Time& getStart() const { return start; }
    const Time& getEnd() const { return end; }

    bool overlaps(const TimeInterval& other) const;
    int duration() const; // minutes
    TimeInterval merge(const TimeInterval& other) const;

    // Operator Overloading (per PDF)
    TimeInterval operator+(const TimeInterval& other) const; // merge intervals
    bool operator>(const TimeInterval& other) const;         // compare by start time
    bool operator==(const TimeInterval& other) const;

    friend std::ostream& operator<<(std::ostream& os, const TimeInterval& ti);
};
