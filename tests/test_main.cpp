#include <gtest/gtest.h>

#include "../src/core/DungeonMap.hpp"
#include "../src/npc/Bear.hpp"
#include "../src/npc/Bittern.hpp"
#include "../src/npc/Desman.hpp"

// --------------------------------------------------
// DungeonMap basic tests
// --------------------------------------------------

TEST(DungeonMapTest, InitiallyEmpty) {
    DungeonMap map;
    ASSERT_EQ(map.getNPCCount(), 0);
}

TEST(DungeonMapTest, AddNPC) {
    DungeonMap map;

    map.addNPC(std::make_shared<Bear>("Bear1", 1, 2));
    map.addNPC(std::make_shared<Bittern>("Bittern1", 3, 4));

    ASSERT_EQ(map.getNPCCount(), 2);
}

TEST(DungeonMapTest, RemoveNPC) {
    DungeonMap map;

    map.addNPC(std::make_shared<Bear>("Bear1", 1, 2));
    map.addNPC(std::make_shared<Bittern>("Bittern1", 3, 4));
    map.addNPC(std::make_shared<Desman>("Desman1", 5, 6));

    map.removeNPC(1); // remove Bittern

    ASSERT_EQ(map.getNPCCount(), 2);
    // Проверяем, что остались Bear и Desman
    auto npcs = map.getNPCs();
    bool hasBear = false, hasDesman = false;
    for (const auto& npc : npcs) {
        if (npc->getType() == "Bear") hasBear = true;
        if (npc->getType() == "Desman") hasDesman = true;
    }
    ASSERT_TRUE(hasBear);
    ASSERT_TRUE(hasDesman);
}

// --------------------------------------------------
// NPC position and name
// --------------------------------------------------

TEST(NPCTest, PositionAndName) {
    Bear bear("Bear1", 10, 20);

    ASSERT_EQ(bear.getPosition().x, 10);
    ASSERT_EQ(bear.getPosition().y, 20);
    ASSERT_EQ(bear.getName(), "Bear1");
    ASSERT_EQ(bear.getType(), "Bear");
}

TEST(NPCTest, MoveWithinBounds) {
    Bear bear("Bear1", 10, 20);
    bear.move(5, -3);
    
    ASSERT_EQ(bear.getPosition().x, 15);
    ASSERT_EQ(bear.getPosition().y, 17);
}

TEST(NPCTest, MoveOutOfBounds) {
    Bear bear("Bear1", 98, 99);
    bear.move(10, 10); // Попытка выйти за границы
    
    ASSERT_EQ(bear.getPosition().x, 99); // Ограничено 99
    ASSERT_EQ(bear.getPosition().y, 99); // Ограничено 99
}

// --------------------------------------------------
// NPC properties from table
// --------------------------------------------------

TEST(NPCTest, BearProperties) {
    Bear bear("Bear1", 0, 0);
    ASSERT_EQ(bear.getMoveDistance(), 5);
    ASSERT_EQ(bear.getKillDistance(), 10);
}

TEST(NPCTest, BitternProperties) {
    Bittern bittern("Bittern1", 0, 0);
    ASSERT_EQ(bittern.getMoveDistance(), 50);
    ASSERT_EQ(bittern.getKillDistance(), 10);
}

TEST(NPCTest, DesmanProperties) {
    Desman desman("Desman1", 0, 0);
    ASSERT_EQ(desman.getMoveDistance(), 5);
    ASSERT_EQ(desman.getKillDistance(), 20);
}

// --------------------------------------------------
// Serialization
// --------------------------------------------------

TEST(NPCTest, SerializeBear) {
    Bear bear("Bear1", 1, 2);
    std::string result = bear.serialize();
    ASSERT_TRUE(result.find("Bear") != std::string::npos);
    ASSERT_TRUE(result.find("Bear1") != std::string::npos);
    ASSERT_TRUE(result.find("alive") != std::string::npos);
}

TEST(NPCTest, KillNPC) {
    Bear bear("Bear1", 0, 0);
    ASSERT_TRUE(bear.isAlive());
    
    bear.kill();
    ASSERT_FALSE(bear.isAlive());
    
    std::string result = bear.serialize();
    ASSERT_TRUE(result.find("dead") != std::string::npos);
}

// --------------------------------------------------
// NPCs in range
// --------------------------------------------------

TEST(DungeonMapTest, GetNPCsInRange) {
    DungeonMap map;

    map.addNPC(std::make_shared<Bear>("Bear1", 0, 0));
    map.addNPC(std::make_shared<Bittern>("Bittern1", 10, 10));
    map.addNPC(std::make_shared<Desman>("Desman1", 2, 2));

    auto inRange = map.getNPCsInRange(0, 0, 5);

    ASSERT_EQ(inRange.size(), 2); // Bear и Desman
}

TEST(DungeonMapTest, GetMapState) {
    DungeonMap map;
    map.addNPC(std::make_shared<Bear>("Bear1", 10, 10));
    
    auto mapState = map.getMapState(20);
    ASSERT_EQ(mapState.size(), 20);
    ASSERT_EQ(mapState[0].size(), 20);
    
    // Bear в позиции (2, 2) на карте 20x20 (10/100*20 = 2)
    ASSERT_EQ(mapState[2][2], 'B');
}

// --------------------------------------------------
// main
// --------------------------------------------------

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}