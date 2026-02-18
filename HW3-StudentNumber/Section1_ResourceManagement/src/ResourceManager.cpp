#include "../include/ResourceManager.h"
#include <stdexcept>

int ResourceManager::totalResources = 0;

Resource& ResourceManager::addResource(int id, const std::string& name, const std::string& type) {
    if (findResource(id)) throw std::runtime_error("Duplicate resource id");
    resources.emplace_back(id, name, type);
    ++totalResources;
    return resources.back();
}

Resource* ResourceManager::findResource(int id) {
    for (auto& r : resources)
        if (r.getId() == id) return &r;
    return nullptr;
}

const Resource* ResourceManager::findResource(int id) const {
    for (const auto& r : resources)
        if (r.getId() == id) return &r;
    return nullptr;
}

void ResourceManager::printReport(std::ostream& os) const {
    os << "=== ResourceManager Report ===\n";
    os << "Total Resources: " << totalResources << "\n\n";
    for (const auto& r : resources) {
        r.printSchedule(os);
        os << "\n";
    }
}
