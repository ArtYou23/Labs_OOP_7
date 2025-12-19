#include "DungeonMap.hpp"
#include <algorithm>
#include <iostream>

void DungeonMap::addNPC(std::shared_ptr<NPC> npc) {
    std::unique_lock<std::shared_mutex> lock(mtx);
    npcs.push_back(npc);
}

void DungeonMap::removeNPC(int index) {
    std::unique_lock<std::shared_mutex> lock(mtx);
    if (index >= 0 && index < npcs.size()) {
        npcs.erase(npcs.begin() + index);
    }
}

std::vector<std::shared_ptr<NPC>> DungeonMap::getNPCs() const {
    std::shared_lock<std::shared_mutex> lock(mtx);
    return npcs;
}

std::vector<std::shared_ptr<NPC>> DungeonMap::getNPCsInRange(int x, int y, int range) const {
    std::shared_lock<std::shared_mutex> lock(mtx);
    std::vector<std::shared_ptr<NPC>> result;
    
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            int dx = npc->getPosition().x - x;
            int dy = npc->getPosition().y - y;
            if (dx*dx + dy*dy <= range*range) {
                result.push_back(npc);
            }
        }
    }
    
    return result;
}

size_t DungeonMap::getNPCCount() const {
    std::shared_lock<std::shared_mutex> lock(mtx);
    return npcs.size();
}

std::vector<std::vector<char>> DungeonMap::getMapState(int size) const {
    std::vector<std::vector<char>> map(size, std::vector<char>(size, '.'));
    
    std::shared_lock<std::shared_mutex> lock(mtx);
    
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            int x = npc->getPosition().x * size / 100;
            int y = npc->getPosition().y * size / 100;
            
            // Ограничиваем координаты
            x = std::max(0, std::min(size-1, x));
            y = std::max(0, std::min(size-1, y));
            
            // Используем первую букву типа NPC
            char symbol = npc->getType()[0];
            map[y][x] = symbol;
        }
    }
    
    return map;
}