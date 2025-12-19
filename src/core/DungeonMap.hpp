#pragma once
#include <vector>
#include <memory>
#include <shared_mutex>
#include <string>
#include "NPC.hpp"

class DungeonMap {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    mutable std::shared_mutex mtx;
    
public:
    void addNPC(std::shared_ptr<NPC> npc);
    void removeNPC(int index);
    std::vector<std::shared_ptr<NPC>> getNPCs() const;
    std::vector<std::shared_ptr<NPC>> getNPCsInRange(int x, int y, int range) const;
    size_t getNPCCount() const;
    
    std::vector<std::vector<char>> getMapState(int size = 100) const;
};