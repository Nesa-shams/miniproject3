#pragma once
#include <iostream>

class Time {
private:
    int hour{0};
    int minute{0};

public:
    Time() = default;
    Time(int h, int m);

    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int toMinutes() const { return hour * 60 + minute; }

    bool operator>(const Time& other) const;
    bool operator==(const Time& other) const;

    // difference in minutes: this - other
    int operator-(const Time& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Time& t);
};
