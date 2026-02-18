#include "../include/TimeInterval.h"
#include <stdexcept>

TimeInterval::TimeInterval(const Time& s, const Time& e) : start(s), end(e) {
    if (end.toMinutes() <= start.toMinutes())
        throw std::invalid_argument("TimeInterval end must be after start");
}

bool TimeInterval::overlaps(const TimeInterval& other) const {
    // [start, end) overlaps if start < other.end AND other.start < end
    return start.toMinutes() < other.end.toMinutes() &&
           other.start.toMinutes() < end.toMinutes();
}

int TimeInterval::duration() const {
    return end - start;
}

TimeInterval TimeInterval::merge(const TimeInterval& other) const {
    // merge if overlaps OR adjacent
    bool adjacent = (end == other.start) || (other.end == start);
    if (!overlaps(other) && !adjacent)
        throw std::invalid_argument("Intervals are not mergeable");

    Time newStart = (other.getStart().toMinutes() < start.toMinutes()) ? other.getStart() : start;
    Time newEnd   = (other.getEnd().toMinutes() > end.toMinutes()) ? other.getEnd() : end;
    return TimeInterval(newStart, newEnd);
}

TimeInterval TimeInterval::operator+(const TimeInterval& other) const {
    return merge(other);
}

bool TimeInterval::operator>(const TimeInterval& other) const {
    return start.toMinutes() > other.getStart().toMinutes();
}

bool TimeInterval::operator==(const TimeInterval& other) const {
    return start == other.getStart() && end == other.getEnd();
}

std::ostream& operator<<(std::ostream& os, const TimeInterval& ti) {
    os << "[" << ti.getStart() << " - " << ti.getEnd() << "] (" << ti.duration() << " min)";
    return os;
}
