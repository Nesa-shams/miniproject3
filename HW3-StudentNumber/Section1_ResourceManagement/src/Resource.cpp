#include "../include/Resource.h"
#include <stdexcept>
#include <algorithm>

Resource::Resource(int id_, std::string name_, std::string type_)
    : id(id_), name(std::move(name_)), type(std::move(type_)) {
    if (id <= 0) throw std::invalid_argument("Resource id must be positive");
}

bool Resource::hasConflict(const TimeInterval& interval) const {
    for (const auto& it : intervals) {
        if (it.overlaps(interval)) return true;
    }
    return false;
}

void Resource::sortAndMerge() {
    if (intervals.empty()) return;

    std::sort(intervals.begin(), intervals.end(),
              [](const TimeInterval& a, const TimeInterval& b) {
                  return b > a; // a.start < b.start
              });

    std::vector<TimeInterval> merged;
    merged.push_back(intervals[0]);

    for (size_t i = 1; i < intervals.size(); ++i) {
        auto& last = merged.back();
        try {
            last = last + intervals[i];
        } catch (...) {
            merged.push_back(intervals[i]);
        }
    }
    intervals = std::move(merged);
}

Resource& Resource::addInterval(const TimeInterval& interval) {
    if (hasConflict(interval))
        throw std::runtime_error("Conflict detected: interval overlaps existing schedule");

    intervals.push_back(interval);
    sortAndMerge();
    return *this;
}

void Resource::printSchedule(std::ostream& os) const {
    os << "Resource #" << id << " | " << name << " | type=" << type << "\n";
    if (intervals.empty()) {
        os << "  (no intervals)\n";
        return;
    }
    for (const auto& it : intervals) {
        os << "  - " << it << "\n";
    }
}
