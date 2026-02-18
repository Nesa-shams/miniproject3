#include "../include/ResourceManager.h"

int main() {
    ResourceManager rm;

    auto& lab = rm.addResource(1, "Physics Lab", "LAB");
    lab.addInterval(TimeInterval(Time(9,0), Time(10,30)))
       .addInterval(TimeInterval(Time(11,0), Time(12,0)));

    auto& room = rm.addResource(2, "Meeting Room A", "ROOM");
    room.addInterval(TimeInterval(Time(8,30), Time(9,0)));

    rm.printReport();
    return 0;
}
