#include "NPC.hpp"
#include <sstream>

NPC::NPC(const std::string& name, int x, int y, int moveDist, int killDist)
    : name(name), position(x, y), alive(true), 
      moveDistance(moveDist), killDistance(killDist) {}

void NPC::move(int dx, int dy) {
    position.x += dx;
    position.y += dy;

    // Ограничиваем границы карты (100x100)
    if (position.x < 0) position.x = 0;
    if (position.y < 0) position.y = 0;
    if (position.x > 99) position.x = 99;
    if (position.y > 99) position.y = 99;
}

std::string NPC::serialize() const {
    std::stringstream ss;
    ss << getType() << " " << name << " (" 
       << position.x << ", " << position.y << ") "
       << (alive ? "alive" : "dead");
    return ss.str();
}