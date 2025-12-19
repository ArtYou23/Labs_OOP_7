#pragma once
#include <memory>
#include <queue>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include "DungeonMap.hpp"

struct FightTask {
    std::shared_ptr<NPC> a;
    std::shared_ptr<NPC> b;
};

class BattleSimulator {
private:
    std::shared_ptr<DungeonMap> map;
    std::atomic<bool> running;
    std::queue<FightTask> fights;
    std::mutex fightMutex;
    std::condition_variable cv;
    
    std::thread moveThread;
    std::thread fightThread;
    std::thread printThread;
    
    void moveNPCs();
    void processFights();
    void printMap();
    
public:
    BattleSimulator(std::shared_ptr<DungeonMap> map);
    ~BattleSimulator();
    
    void run();
    void stop();
};