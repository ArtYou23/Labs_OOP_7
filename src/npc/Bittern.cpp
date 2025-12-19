#include "Bittern.hpp"

// Из таблицы: Выпь - moveDistance: 50, killDistance: 10
Bittern::Bittern(const std::string& name, int x, int y)
    : NPC(name, x, y, 50, 10) {}