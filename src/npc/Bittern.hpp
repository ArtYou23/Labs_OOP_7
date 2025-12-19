#pragma once
#include "NPC.hpp"
#include <memory>

class Bittern : public NPC, public std::enable_shared_from_this<Bittern> {
public:
    Bittern(const std::string& name, int x, int y);
    std::string getType() const override { return "Bittern"; }
};