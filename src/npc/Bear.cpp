#include "Bear.hpp"

// Из таблицы: Медведь - moveDistance: 5, killDistance: 10
Bear::Bear(const std::string& name, int x, int y)
    : NPC(name, x, y, 5, 10) {}