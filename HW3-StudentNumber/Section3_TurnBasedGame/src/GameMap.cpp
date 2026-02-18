#include "../include/GameMap.h"
#include <stdexcept>

GameMap::GameMap(int w, int h) : width(w), height(h), grid(h, std::vector<Unit*>(w, nullptr)) {
    if (w <= 0 || h <= 0) throw std::invalid_argument("Invalid map size");
}

bool GameMap::inBounds(Position p) const {
    return p.x >= 0 && p.x < width && p.y >= 0 && p.y < height;
}

bool GameMap::isFree(Position p) const {
    if (!inBounds(p)) return false;
    return grid[p.y][p.x] == nullptr;
}

void GameMap::placeUnit(Unit* u, Position p) {
    if (!u) throw std::invalid_argument("Null unit");
    if (!inBounds(p)) throw std::runtime_error("Out of bounds");
    if (!isFree(p)) throw std::runtime_error("Cell occupied");
    grid[p.y][p.x] = u;
}

void GameMap::moveUnit(Unit* u, Position to) {
    if (!u) throw std::invalid_argument("Null unit");
    if (!inBounds(to)) throw std::runtime_error("Out of bounds");
    if (!isFree(to)) throw std::runtime_error("Cell occupied");

    Position from = u->getPosition();
    if (!inBounds(from)) throw std::runtime_error("Unit position invalid");

    grid[from.y][from.x] = nullptr;
    grid[to.y][to.x] = u;
}

void GameMap::printMap() {
    std::cout << "=== GameMap " << width << "x" << height << " ===\n";
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            std::cout << (grid[y][x] ? "U " : ". ");
        }
        std::cout << "\n";
    }
}
