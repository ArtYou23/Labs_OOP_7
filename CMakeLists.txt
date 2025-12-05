cmake_minimum_required(VERSION 3.20)
project(Labs_OOP_6)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/std:c++latest)
else()
    add_compile_options(-std=c++20)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
endif()

# Включаем GoogleTest через FetchContent
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.0
)

FetchContent_MakeAvailable(googletest)

# Основное приложение
add_executable(DungeonEditor
    src/main.cpp
    
    # Core
    src/core/DungeonMap.cpp
    src/core/BattleSimulator.cpp
    
    # NPC
    src/npc/NPC.cpp
    src/npc/Bear.cpp
    src/npc/Bittern.cpp
    src/npc/Desman.cpp
    src/npc/NPCFactory.cpp
    
    # Patterns
    src/patterns/visitor/FightVisitor.cpp
    src/patterns/observer/KillNotifier.cpp
    src/patterns/observer/ConsoleLogger.cpp
    src/patterns/observer/FileLogger.cpp
    
    # Utils
    src/utils/FileManager.cpp
)

# Директории с заголовками для основного приложения
target_include_directories(DungeonEditor PRIVATE
    src
    src/core
    src/npc
    src/patterns
    src/patterns/visitor
    src/patterns/observer
    src/utils
)

target_compile_features(DungeonEditor PRIVATE cxx_std_20)

# Тесты
add_executable(tests 
    tests/test_main.cpp
    
    # Core
    src/core/DungeonMap.cpp
    src/core/BattleSimulator.cpp
    
    # NPC
    src/npc/NPC.cpp
    src/npc/Bear.cpp
    src/npc/Bittern.cpp
    src/npc/Desman.cpp
    src/npc/NPCFactory.cpp
    
    # Patterns
    src/patterns/visitor/FightVisitor.cpp
    src/patterns/observer/KillNotifier.cpp
    src/patterns/observer/ConsoleLogger.cpp
    src/patterns/observer/FileLogger.cpp
    
    # Utils
    src/utils/FileManager.cpp
)

# Директории с заголовками для тестов
target_include_directories(tests PRIVATE
    src
    src/core
    src/npc
    src/patterns
    src/patterns/visitor
    src/patterns/observer
    src/utils
)

target_compile_features(tests PRIVATE cxx_std_20)
target_link_libraries(tests PRIVATE GTest::gtest_main)

# Включение тестирования
enable_testing()
add_test(NAME Labs_OOP_6_Tests COMMAND tests)