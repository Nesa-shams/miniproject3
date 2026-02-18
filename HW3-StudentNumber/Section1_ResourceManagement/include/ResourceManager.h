#pragma once
#include <vector>
#include <string>
#include <iostream>
#include "Resource.h"

class ResourceManager {
private:
    std::vector<Resource> resources;

public:
    static int totalResources;

    Resource& addResource(int id, const std::string& name, const std::string& type);
    Resource* findResource(int id);
    const Resource* findResource(int id) const;

    void printReport(std::ostream& os = std::cout) const;
};
