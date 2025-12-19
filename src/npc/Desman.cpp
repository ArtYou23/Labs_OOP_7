#include "Desman.hpp"

// Из таблицы: Выхухоль - moveDistance: 5, killDistance: 20
Desman::Desman(const std::string& name, int x, int y)
    : NPC(name, x, y, 5, 20) {}