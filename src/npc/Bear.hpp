#pragma once
#include "NPC.hpp"
#include <memory>

class Bear : public NPC {
public:
    Bear(const std::string& name, int x, int y);
    
    std::string getType() const override { return "Bear"; }
    void accept(std::shared_ptr<class IVisitor> visitor, 
                std::shared_ptr<NPC> other) override;
    
    static std::shared_ptr<Bear> create(const std::string& name, int x, int y) {
        return std::make_shared<Bear>(name, x, y);
    }
};