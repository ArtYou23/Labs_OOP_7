#pragma once
#include "NPC.hpp"
#include <memory>

class Desman : public NPC {
public:
    Desman(const std::string& name, int x, int y);
    std::string getType() const override { return "Desman"; }
    void accept(std::shared_ptr<class IVisitor> visitor, 
                std::shared_ptr<NPC> other) override;
    
    static std::shared_ptr<Desman> create(const std::string& name, int x, int y) {
        return std::make_shared<Desman>(name, x, y);
    }
};