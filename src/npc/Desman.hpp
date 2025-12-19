#pragma once
#include "NPC.hpp"
#include <memory>

class Desman : public NPC, public std::enable_shared_from_this<Desman> {
public:
    Desman(const std::string& name, int x, int y);
    std::string getType() const override { return "Desman"; }
};