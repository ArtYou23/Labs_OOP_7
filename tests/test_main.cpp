// tests/test_main.cpp
#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include <fstream>

// Основные заголовки
#include "core/DungeonMap.hpp"
#include "core/Position.hpp"
#include "core/BattleSimulator.hpp"
#include "npc/NPCFactory.hpp"
#include "npc/Bear.hpp"
#include "npc/Bittern.hpp"
#include "npc/Desman.hpp"
#include "patterns/visitor/FightVisitor.hpp"
#include "patterns/observer/KillNotifier.hpp"
#include "utils/FileManager.hpp"

// Тесты для Position
TEST(PositionTest, BasicOperations) {
    Position p1(0, 0);
    Position p2(3, 4);
    
    EXPECT_EQ(p1.x, 0);
    EXPECT_EQ(p1.y, 0);
    EXPECT_EQ(p2.x, 3);
    EXPECT_EQ(p2.y, 4);
    
    // Расстояние между (0,0) и (3,4) должно быть 5
    EXPECT_DOUBLE_EQ(p1.distanceTo(p2), 5.0);
    
    // Проверка валидности
    EXPECT_TRUE(p1.isValid());
    EXPECT_TRUE(Position(250, 250).isValid());
    EXPECT_FALSE(Position(-1, 100).isValid());
    EXPECT_FALSE(Position(100, 501).isValid());
}

// Тесты для NPCFactory
TEST(NPCFactoryTest, CreateNPC) {
    // Создание различных NPC
    auto bear = NPCFactory::createNPC("Bear", "Борис", 100, 200);
    EXPECT_NE(bear, nullptr);
    EXPECT_EQ(bear->getType(), "Bear");
    EXPECT_EQ(bear->getName(), "Борис");
    
    auto bittern = NPCFactory::createNPC("Bittern", "Вася", 150, 250);
    EXPECT_NE(bittern, nullptr);
    EXPECT_EQ(bittern->getType(), "Bittern");
    
    auto desman = NPCFactory::createNPC("Desman", "Дуся", 50, 75);
    EXPECT_NE(desman, nullptr);
    EXPECT_EQ(desman->getType(), "Desman");
    
    // Неверный тип должен вызывать исключение
    EXPECT_THROW(NPCFactory::createNPC("Dragon", "Драк", 0, 0), std::invalid_argument);
}

TEST(NPCFactoryTest, CreateFromString) {
    // Корректная строка
    auto npc = NPCFactory::createFromString("Bear;Миша;100;200");
    EXPECT_NE(npc, nullptr);
    EXPECT_EQ(npc->getType(), "Bear");
    EXPECT_EQ(npc->getName(), "Миша");
    
    // Некорректные строки
    EXPECT_THROW(NPCFactory::createFromString("Bear;Миша"), std::invalid_argument);
    EXPECT_THROW(NPCFactory::createFromString("Bear;Миша;100"), std::invalid_argument);
    EXPECT_THROW(NPCFactory::createFromString("Bear;Миша;abc;200"), std::invalid_argument);
}

// Тесты для DungeonMap
TEST(DungeonMapTest, AddAndRemoveNPC) {
    DungeonMap map;
    
    auto bear = NPCFactory::createNPC("Bear", "Борис", 100, 200);
    auto bittern = NPCFactory::createNPC("Bittern", "Вася", 150, 250);
    
    EXPECT_EQ(map.getNPCCount(), 0);
    
    map.addNPC(bear);
    EXPECT_EQ(map.getNPCCount(), 1);
    
    map.addNPC(bittern);
    EXPECT_EQ(map.getNPCCount(), 2);
    
    // Удаление существующего NPC
    EXPECT_TRUE(map.removeNPC(bear));
    EXPECT_EQ(map.getNPCCount(), 1);
    
    // Попытка удаления несуществующего NPC
    EXPECT_FALSE(map.removeNPC(bear));
    EXPECT_EQ(map.getNPCCount(), 1);
}

TEST(DungeonMapTest, GetNPCsInRange) {
    DungeonMap map;
    
    map.addNPC(NPCFactory::createNPC("Bear", "Борис", 100, 100));
    map.addNPC(NPCFactory::createNPC("Bittern", "Вася", 110, 110));  // ~14м от центра
    map.addNPC(NPCFactory::createNPC("Desman", "Дуся", 200, 200));   // ~141м от центра
    
    // NPC в радиусе 20м от точки (100, 100)
    auto inRange = map.getNPCsInRange(100, 100, 20);
    EXPECT_EQ(inRange.size(), 2);  // Борис и Вася
    
    // NPC в радиусе 150м
    inRange = map.getNPCsInRange(100, 100, 150);
    EXPECT_EQ(inRange.size(), 3);  // Все трое
}

// Тесты для FightVisitor (логика боя)
TEST(FightVisitorTest, BearAttacks) {
    auto notifier = std::make_shared<KillNotifier>();
    auto visitor = std::make_shared<FightVisitor>(notifier);
    
    // Медведь атакует выпь -> медведь побеждает
    auto bear = NPCFactory::createNPC("Bear", "Борис", 0, 0);
    auto bittern = NPCFactory::createNPC("Bittern", "Вася", 0, 0);
    
    bear->accept(visitor, bittern);
    EXPECT_EQ(visitor->getWinner(), bear);
    EXPECT_EQ(visitor->getLoser(), bittern);
    visitor->reset();
    
    // Медведь атакует выхухоль -> медведь побеждает
    auto desman = NPCFactory::createNPC("Desman", "Дуся", 0, 0);
    bear->accept(visitor, desman);
    EXPECT_EQ(visitor->getWinner(), bear);
    EXPECT_EQ(visitor->getLoser(), desman);
    visitor->reset();
    
    // Медведь атакует медведя -> ничья
    auto bear2 = NPCFactory::createNPC("Bear", "Миша", 0, 0);
    bear->accept(visitor, bear2);
    EXPECT_EQ(visitor->getWinner(), nullptr);
    EXPECT_EQ(visitor->getLoser(), nullptr);
}

TEST(FightVisitorTest, DesmanAttacks) {
    auto notifier = std::make_shared<KillNotifier>();
    auto visitor = std::make_shared<FightVisitor>(notifier);
    
    // Выхухоль атакует медведя -> выхухоль побеждает
    auto desman = NPCFactory::createNPC("Desman", "Дуся", 0, 0);
    auto bear = NPCFactory::createNPC("Bear", "Борис", 0, 0);
    
    desman->accept(visitor, bear);
    EXPECT_EQ(visitor->getWinner(), desman);
    EXPECT_EQ(visitor->getLoser(), bear);
    visitor->reset();
    
    // Выхухоль атакует выпь -> ничья (выхухоль игнорирует выпь)
    auto bittern = NPCFactory::createNPC("Bittern", "Вася", 0, 0);
    desman->accept(visitor, bittern);
    EXPECT_EQ(visitor->getWinner(), nullptr);
    EXPECT_EQ(visitor->getLoser(), nullptr);
}

TEST(FightVisitorTest, BitternAttacks) {
    auto notifier = std::make_shared<KillNotifier>();
    auto visitor = std::make_shared<FightVisitor>(notifier);
    
    // Выпь атакует медведя -> медведь побеждает
    auto bittern = NPCFactory::createNPC("Bittern", "Вася", 0, 0);
    auto bear = NPCFactory::createNPC("Bear", "Борис", 0, 0);
    
    bittern->accept(visitor, bear);
    EXPECT_EQ(visitor->getWinner(), bear);
    EXPECT_EQ(visitor->getLoser(), bittern);
    visitor->reset();
    
    // Выпь атакует выхухоль -> ничья (выпь никого не обижает)
    auto desman = NPCFactory::createNPC("Desman", "Дуся", 0, 0);
    bittern->accept(visitor, desman);
    EXPECT_EQ(visitor->getWinner(), nullptr);
    EXPECT_EQ(visitor->getLoser(), nullptr);
}

// Тесты для сериализации
TEST(NPCTest, Serialization) {
    auto bear = NPCFactory::createNPC("Bear", "Борис", 100, 200);
    EXPECT_EQ(bear->serialize(), "Bear;Борис;100;200");
    
    auto bittern = NPCFactory::createNPC("Bittern", "Вася", 150, 250);
    EXPECT_EQ(bittern->serialize(), "Bittern;Вася;150;250");
    
    auto desman = NPCFactory::createNPC("Desman", "Дуся", 50, 75);
    EXPECT_EQ(desman->serialize(), "Desman;Дуся;50;75");
}

// Тесты для FileManager (исправленные - используем статические методы класса)
TEST(FileManagerTest, FileOperations) {
    std::string testFile = "test_save.txt";
    
    // Удаляем файл, если он существует
    std::remove(testFile.c_str());
    
    // Тест сохранения
    std::vector<std::string> data = {
        "Bear;Борис;100;200",
        "Bittern;Вася;150;250",
        "Desman;Дуся;50;75"
    };
    
    // Используем статические методы класса FileManager
    EXPECT_TRUE(FileManager::saveToFile(testFile, data));
    
    // Тест загрузки
    auto loadedData = FileManager::loadFromFile(testFile);
    EXPECT_EQ(loadedData.size(), 3);
    EXPECT_EQ(loadedData[0], "Bear;Борис;100;200");
    EXPECT_EQ(loadedData[1], "Bittern;Вася;150;250");
    EXPECT_EQ(loadedData[2], "Desman;Дуся;50;75");
    
    // Тест добавления в файл
    EXPECT_TRUE(FileManager::appendToFile(testFile, "Bear;Миша;300;400"));
    
    auto appendedData = FileManager::loadFromFile(testFile);
    EXPECT_EQ(appendedData.size(), 4);
    
    // Очистка
    std::remove(testFile.c_str());
}

// Тест для Observer паттерна
TEST(ObserverTest, KillNotifier) {
    auto notifier = std::make_shared<KillNotifier>();
    
    // Создаем мок-наблюдатель для тестирования
    class MockObserver : public IObserver {
    public:
        std::string lastKiller;
        std::string lastVictim;
        int notificationCount = 0;
        
        void onKill(const std::string& killer, const std::string& victim) override {
            lastKiller = killer;
            lastVictim = victim;
            notificationCount++;
        }
    };
    
    auto mockObserver = std::make_shared<MockObserver>();
    notifier->attach(mockObserver);
    
    // Симулируем убийство
    notifier->notify("Медведь Борис", "Выпь Вася");
    
    EXPECT_EQ(mockObserver->notificationCount, 1);
    EXPECT_EQ(mockObserver->lastKiller, "Медведь Борис");
    EXPECT_EQ(mockObserver->lastVictim, "Выпь Вася");
    
    // Проверяем отключение наблюдателя
    notifier->detach(mockObserver);
    notifier->notify("Выхухоль Дуся", "Медведь Борис");
    
    // Количество уведомлений не должно измениться
    EXPECT_EQ(mockObserver->notificationCount, 1);
}

// Интеграционный тест
TEST(IntegrationTest, FullGameScenario) {
    // 1. Создаем карту
    auto map = std::make_shared<DungeonMap>();
    
    // 2. Добавляем NPC из файла (симулируем загрузку)
    auto bear1 = NPCFactory::createNPC("Bear", "Борис", 0, 0);
    auto bear2 = NPCFactory::createNPC("Bear", "Миша", 10, 10);
    auto bittern = NPCFactory::createNPC("Bittern", "Вася", 5, 5);
    auto desman = NPCFactory::createNPC("Desman", "Дуся", 20, 20);
    
    map->addNPC(bear1);
    map->addNPC(bear2);
    map->addNPC(bittern);
    map->addNPC(desman);
    
    EXPECT_EQ(map->getNPCCount(), 4);
    
    // 3. Запускаем бой с разной дальностью
    auto simulator = std::make_shared<BattleSimulator>(map);
    
    // Бой с маленькой дальностью (никто не дерется)
    simulator->simulate(2);
    EXPECT_EQ(map->getNPCCount(), 4);  // Ничего не должно измениться
    
    // Бой с большой дальностью
    simulator->simulate(100);
    
    // Проверяем результаты
    // Медведи не дерутся друг с другом
    // Медведи убивают выпь
    // Выхухоль убивает медведей
    // В итоге останется только выхухоль или один медведь
    
    // Проверяем, что есть хотя бы 1 NPC
    EXPECT_GE(map->getNPCCount(), 1);
    EXPECT_LE(map->getNPCCount(), 4);
}

// Главная функция тестов
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}