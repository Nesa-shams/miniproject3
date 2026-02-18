#include "../include/Time.h"
#include <stdexcept>

Time::Time(int h, int m) : hour(h), minute(m) {
    if (h < 0 || h > 23 || m < 0 || m > 59)
        throw std::invalid_argument("Invalid Time: hour(0..23), minute(0..59)");
}

bool Time::operator>(const Time& other) const {
    return toMinutes() > other.toMinutes();
}

bool Time::operator==(const Time& other) const {
    return hour == other.hour && minute == other.minute;
}

int Time::operator-(const Time& other) const {
    return toMinutes() - other.toMinutes();
}

std::ostream& operator<<(std::ostream& os, const Time& t) {
    if (t.hour < 10) os << '0';
    os << t.hour << ':';
    if (t.minute < 10) os << '0';
    os << t.minute;
    return os;
}
