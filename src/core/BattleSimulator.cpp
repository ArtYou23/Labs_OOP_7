#include "BattleSimulator.hpp"
#include "../utils/Random.hpp"
#include <iostream>
#include <mutex>
#include <chrono>
#include <iomanip>

static std::mutex coutMutex;

BattleSimulator::BattleSimulator(std::shared_ptr<DungeonMap> map)
    : map(map), running(false) {}

BattleSimulator::~BattleSimulator() {
    stop();
}

void BattleSimulator::run() {
    running = true;
    
    // Поток для перемещения NPC
    moveThread = std::thread([this]() {
        while (running) {
            moveNPCs();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });
    
    // Поток для обработки боев
    fightThread = std::thread([this]() {
        while (running) {
            processFights();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    });
    
    // Поток для вывода карты
    printThread = std::thread([this]() {
        while (running) {
            printMap();
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    });
    
    // Ждем 30 секунд
    std::this_thread::sleep_for(std::chrono::seconds(30));
    stop();
    
    // Вывод выживших
    {
        std::lock_guard<std::mutex> lock(coutMutex);
        std::cout << "\n=== Game Over ===" << std::endl;
        std::cout << "Survivors:" << std::endl;
        
        auto survivors = map->getNPCs();
        for (const auto& npc : survivors) {
            if (npc->isAlive()) {
                std::cout << "- " << npc->getName() 
                          << " (" << npc->getType() << ") "
                          << "at (" << npc->getPosition().x 
                          << ", " << npc->getPosition().y 
                          << ")" << std::endl;
            }
        }
    }
}

void BattleSimulator::moveNPCs() {
    auto npcs = map->getNPCs();
    
    for (auto& npc : npcs) {
        if (!npc->isAlive()) continue;
        
        // Генерируем случайное перемещение в пределах moveDistance
        int dx = Random::range(-npc->getMoveDistance(), npc->getMoveDistance());
        int dy = Random::range(-npc->getMoveDistance(), npc->getMoveDistance());
        
        npc->move(dx, dy);
        
        // Проверяем других NPC на расстоянии убийства
        for (auto& other : npcs) {
            if (npc == other || !other->isAlive()) continue;
            
            if (npc->getPosition().distanceTo(other->getPosition()) <= npc->getKillDistance()) {
                std::lock_guard<std::mutex> lock(fightMutex);
                fights.push({npc, other});
                cv.notify_one();
            }
        }
    }
}

void BattleSimulator::processFights() {
    FightTask task;
    
    {
        std::unique_lock<std::mutex> lock(fightMutex);
        if (fights.empty()) return;
        
        task = fights.front();
        fights.pop();
    }
    
    if (!task.a->isAlive() || !task.b->isAlive())
        return;
    
    // Бросок кубиков для атаки и защиты
    int attack = Random::range(1, 6);
    int defense = Random::range(1, 6);
    
    if (attack > defense) {
        task.b->kill();
        
        std::lock_guard<std::mutex> lock(coutMutex);
        std::cout << task.a->getName() 
                  << " (" << task.a->getType() << ") "
                  << "killed " << task.b->getName() 
                  << " (" << task.b->getType() << ")"
                  << std::endl;
    }
}

void BattleSimulator::printMap() {
    const int MAP_SIZE = 20; // Уменьшенная карта для вывода
    
    auto mapState = map->getMapState(MAP_SIZE);
    
    std::lock_guard<std::mutex> lock(coutMutex);
    std::cout << "\n=== Current Map ===" << std::endl;
    
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            std::cout << mapState[y][x] << ' ';
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void BattleSimulator::stop() {
    running = false;
    cv.notify_all();
    
    if (moveThread.joinable()) moveThread.join();
    if (fightThread.joinable()) fightThread.join();
    if (printThread.joinable()) printThread.join();
}