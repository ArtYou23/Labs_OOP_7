#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <limits>

#include "core/DungeonMap.hpp"
#include "core/BattleSimulator.hpp"
#include "npc/NPCFactory.hpp"
#include "utils/FileManager.hpp"
#include "patterns/observer/ConsoleLogger.hpp"
#include "patterns/observer/FileLogger.hpp"

void printMenu();
void addNPC(std::shared_ptr<DungeonMap> map);
void saveToFile(std::shared_ptr<DungeonMap> map);
void loadFromFile(std::shared_ptr<DungeonMap> map);
void runBattle(std::shared_ptr<DungeonMap> map);

int main() {
    auto map = std::make_shared<DungeonMap>();
    int choice = 0;
    
    std::cout << "=== Редактор подземелья Balagur Fate 3 ===" << std::endl;
    
    while (true) {
        printMenu();
        std::cout << "Выберите действие: ";
        std::cin >> choice;
        
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        try {
            switch (choice) {
                case 1:
                    addNPC(map);
                    break;
                case 2:
                    map->printAll();
                    break;
                case 3:
                    saveToFile(map);
                    break;
                case 4:
                    loadFromFile(map);
                    break;
                case 5:
                    runBattle(map);
                    break;
                case 6:
                    std::cout << "Выход из программы..." << std::endl;
                    return 0;
                default:
                    std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
        }
        
        std::cout << std::endl;
    }
    
    return 0;
}

void printMenu() {
    std::cout << std::endl;
    std::cout << "МЕНЮ:" << std::endl;
    std::cout << "1. Добавить NPC" << std::endl;
    std::cout << "2. Показать всех NPC" << std::endl;
    std::cout << "3. Сохранить в файл" << std::endl;
    std::cout << "4. Загрузить из файла" << std::endl;
    std::cout << "5. Запустить бой" << std::endl;
    std::cout << "6. Выход" << std::endl;
}

void addNPC(std::shared_ptr<DungeonMap> map) {
    std::string type, name;
    int x, y;
    
    std::cout << "Тип NPC (Bear/Bittern/Desman): ";
    std::getline(std::cin, type);
    
    std::cout << "Имя NPC: ";
    std::getline(std::cin, name);
    
    std::cout << "Координата X (0-500): ";
    std::cin >> x;
    
    std::cout << "Координата Y (0-500): ";
    std::cin >> y;
    
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    try {
        auto npc = NPCFactory::createNPC(type, name, x, y);
        map->addNPC(npc);
        std::cout << "NPC успешно добавлен!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при создании NPC: " << e.what() << std::endl;
    }
}

void saveToFile(std::shared_ptr<DungeonMap> map) {
    std::string filename;
    std::cout << "Введите имя файла для сохранения (по умолчанию: data/save.txt): ";
    std::getline(std::cin, filename);
    
    if (filename.empty()) {
        filename = "data/save.txt";
    }
    
    std::vector<std::string> data;
    for (const auto& npc : map->getAllNPCs()) {
        data.push_back(npc->serialize());
    }
    
    if (FileManager::saveToFile(filename, data)) {
        std::cout << "Данные успешно сохранены в файл: " << filename << std::endl;
    } else {
        std::cout << "Ошибка при сохранении в файл!" << std::endl;
    }
}

void loadFromFile(std::shared_ptr<DungeonMap> map) {
    std::string filename;
    std::cout << "Введите имя файла для загрузки (по умолчанию: data/save.txt): ";
    std::getline(std::cin, filename);
    
    if (filename.empty()) {
        filename = "data/save.txt";
    }
    
    auto lines = FileManager::loadFromFile(filename);
    
    if (lines.empty()) {
        std::cout << "Файл пуст или не найден!" << std::endl;
        return;
    }
    
    int loadedCount = 0;
    for (const auto& line : lines) {
        try {
            auto npc = NPCFactory::createFromString(line);
            map->addNPC(npc);
            loadedCount++;
        } catch (const std::exception& e) {
            std::cerr << "Ошибка при загрузке строки: " << line 
                     << " - " << e.what() << std::endl;
        }
    }
    
    std::cout << "Загружено NPC: " << loadedCount << std::endl;
}

void runBattle(std::shared_ptr<DungeonMap> map) {
    if (map->getNPCCount() < 2) {
        std::cout << "Для боя нужно минимум 2 NPC!" << std::endl;
        return;
    }
    
    int range;
    std::cout << "Введите дальность боя (в метрах): ";
    std::cin >> range;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (range <= 0) {
        std::cout << "Дальность должна быть положительным числом!" << std::endl;
        return;
    }
    
    auto simulator = std::make_shared<BattleSimulator>(map);
    
    auto consoleLogger = std::make_shared<ConsoleLogger>();
    auto fileLogger = std::make_shared<FileLogger>("data/log.txt");
    
    simulator->simulate(range);
}