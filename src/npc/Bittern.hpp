#pragma once
#include "NPC.hpp"
#include <memory>

class Bittern : public NPC {
public:
    Bittern(const std::string& name, int x, int y);
    std::string getType() const override { return "Bittern"; }
    void accept(std::shared_ptr<class IVisitor> visitor, 
                std::shared_ptr<NPC> other) override;
    
    static std::shared_ptr<Bittern> create(const std::string& name, int x, int y) {
        return std::make_shared<Bittern>(name, x, y);
    }
};