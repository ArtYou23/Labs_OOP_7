#pragma once
#include "NPC.hpp"
#include <memory>

class Bear : public NPC, public std::enable_shared_from_this<Bear> {
public:
    Bear(const std::string& name, int x, int y);
    std::string getType() const override { return "Bear"; }
};