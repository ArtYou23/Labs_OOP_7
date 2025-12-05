#pragma once
#include <memory>
#include <vector>
#include "../utils/forward_decls.hpp"
#include "../patterns/observer/KillNotifier.hpp"
#include "../patterns/visitor/FightVisitor.hpp"

class DungeonMap;

class BattleSimulator {
private:
    std::shared_ptr<DungeonMap> map;
    std::shared_ptr<KillNotifier> notifier;
    
public:
    BattleSimulator(std::shared_ptr<DungeonMap> map);
    
    void simulate(int range);
    
private:
    void fightPair(NPCptr a, NPCptr b);
};