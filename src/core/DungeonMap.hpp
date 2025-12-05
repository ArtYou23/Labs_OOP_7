#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>
#include "../npc/NPC.hpp"

class DungeonMap {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    
public:
    void addNPC(std::shared_ptr<NPC> npc) {
        npcs.push_back(npc);
    }
    
    bool removeNPC(std::shared_ptr<NPC> npc) {
        auto it = std::find(npcs.begin(), npcs.end(), npc);
        if (it != npcs.end()) {
            npcs.erase(it);
            return true;
        }
        return false;
    }
    
    void printAll() const {
        std::cout << "=== Все NPC на карте ===" << std::endl;
        for (const auto& npc : npcs) {
            std::cout << "- " << npc->getType() 
                      << " '" << npc->getName() << "'"
                      << " в позиции " << npc->getPosition().toString()
                      << std::endl;
        }
        std::cout << "Всего NPC: " << npcs.size() << std::endl;
    }
    
    std::vector<std::shared_ptr<NPC>> getNPCsInRange(int x, int y, int range) const {
        std::vector<std::shared_ptr<NPC>> result;
        Position center(x, y);
        
        for (const auto& npc : npcs) {
            if (npc->getPosition().distanceTo(center) <= range) {
                result.push_back(npc);
            }
        }
        return result;
    }
    
    const std::vector<std::shared_ptr<NPC>>& getAllNPCs() const { 
        return npcs; 
    }
    
    size_t getNPCCount() const { 
        return npcs.size(); 
    }
    
    static bool isValidPosition(int x, int y) {
        return x >= 0 && x <= 500 && y >= 0 && y <= 500;
    }
};