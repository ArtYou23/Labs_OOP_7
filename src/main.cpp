#include <iostream>
#include <memory>
#include <vector>
#include <cstdlib>
#include <ctime>

#include "core/DungeonMap.hpp"
#include "core/BattleSimulator.hpp"

#include "npc/Bear.hpp"
#include "npc/Bittern.hpp"
#include "npc/Desman.hpp"
#include "utils/Random.hpp"

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    auto map = std::make_shared<DungeonMap>();
    
    // Создаем 50 случайных NPC
    std::vector<std::string> npcTypes = {"Bear", "Bittern", "Desman"};
    
    for (int i = 0; i < 50; i++) {
        int typeIndex = Random::range(0, 2);
        int x = Random::range(0, 99);
        int y = Random::range(0, 99);
        
        std::string name = npcTypes[typeIndex] + "_" + std::to_string(i);
        
        switch (typeIndex) {
            case 0:
                map->addNPC(std::make_shared<Bear>(name, x, y));
                break;
            case 1:
                map->addNPC(std::make_shared<Bittern>(name, x, y));
                break;
            case 2:
                map->addNPC(std::make_shared<Desman>(name, x, y));
                break;
        }
    }
    
    std::cout << "Initial NPC count: " << map->getNPCCount() << std::endl;
    std::cout << "Starting simulation for 30 seconds..." << std::endl;
    
    BattleSimulator simulator(map);
    simulator.run();
    
    std::cout << "Simulation finished" << std::endl;
    return 0;
}