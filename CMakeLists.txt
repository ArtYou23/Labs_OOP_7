cmake_minimum_required(VERSION 3.20)
project(Labs_OOP_7)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/std:c++latest)
else()
    add_compile_options(-std=c++20 -pthread)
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
    GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

# Основное приложение
add_executable(DungeonSimulator
    src/main.cpp
    
    # Core
    src/core/DungeonMap.cpp
    
    # NPC
    src/npc/NPC.cpp
    src/npc/Bear.cpp
    src/npc/Bittern.cpp
    src/npc/Desman.cpp
    
    # BattleSimulator (если отдельно нужен)
    src/core/BattleSimulator.cpp
    
    # Utils
    src/utils/Random.cpp
)

# Директории с заголовками для основного приложения
target_include_directories(DungeonSimulator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/npc
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils
)

if(NOT MSVC)
    target_link_libraries(DungeonSimulator pthread)
endif()

# Тесты
add_executable(tests
    tests/test_main.cpp
    
    # Core
    src/core/DungeonMap.cpp
    
    # NPC
    src/npc/NPC.cpp
    src/npc/Bear.cpp
    src/npc/Bittern.cpp
    src/npc/Desman.cpp
    
    # Utils
    src/utils/Random.cpp
)

# Директории с заголовками для тестов
target_include_directories(tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/npc
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils
)

# Связываем с gtest
target_link_libraries(tests PRIVATE gtest gtest_main)

if(NOT MSVC)
    target_link_libraries(tests pthread)
endif()

# Включаем тестирование
enable_testing()
add_test(NAME Labs_OOP_7_Tests COMMAND tests)