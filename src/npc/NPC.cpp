#include "NPC.hpp"
#include <sstream>

NPC::NPC(const std::string& name, int x, int y) 
    : name(name), position(x, y) {
    if (!position.isValid()) {
        throw std::invalid_argument("Invalid position coordinates");
    }
}

std::string NPC::serialize() const {
    std::stringstream ss;
    ss << getType() << ";" << name << ";" 
       << position.x << ";" << position.y;
    return ss.str();
}