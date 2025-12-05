#include "BattleSimulator.hpp"
#include "DungeonMap.hpp"
#include <iostream>

BattleSimulator::BattleSimulator(std::shared_ptr<DungeonMap> map) 
    : map(map) {
    notifier = std::make_shared<KillNotifier>();
}

void BattleSimulator::simulate(int range) {
    if (!map) return;
    
    auto allNPCs = map->getAllNPCs();
    std::cout << "=== НАЧАЛО БОЯ (дальность: " << range << "м) ===" << std::endl;
    
    for (size_t i = 0; i < allNPCs.size(); ++i) {
        for (size_t j = i + 1; j < allNPCs.size(); ++j) {
            auto npc1 = allNPCs[i];
            auto npc2 = allNPCs[j];
            
            if (npc1->canAttack(*npc2, range)) {
                fightPair(npc1, npc2);
            }
        }
    }
    
    std::cout << "=== БОЙ ЗАВЕРШЕН ===" << std::endl;
    std::cout << "Осталось NPC: " << map->getAllNPCs().size() << std::endl;
}

void BattleSimulator::fightPair(NPCptr a, NPCptr b) {
    auto visitor = std::make_shared<FightVisitor>(notifier);
    a->accept(visitor, b);
    
    auto winner = visitor->getWinner();
    auto loser = visitor->getLoser();
    
    if (loser) {
        map->removeNPC(loser);
    }
}