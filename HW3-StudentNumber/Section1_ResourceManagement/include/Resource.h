#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "TimeInterval.h"

class Resource {
private:
    int id{0};
    std::string name;
    std::string type;
    std::vector<TimeInterval> intervals;

    void sortAndMerge();

public:
    Resource() = default;
    Resource(int id, std::string name, std::string type);

    int getId() const { return id; }

    Resource& addInterval(const TimeInterval& interval); // chaining via this
    bool hasConflict(const TimeInterval& interval) const;
    void printSchedule(std::ostream& os = std::cout) const;
};
