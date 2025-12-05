#pragma once
#include <memory>
#include <string>
#include "../core/Position.hpp"

class IVisitor;

class NPC : public std::enable_shared_from_this<NPC> {
protected:
    std::string name;
    Position position;
    
public:
    NPC(const std::string& name, int x, int y);
    virtual ~NPC() = default;
    
    std::string getName() const { return name; }
    Position getPosition() const { return position; }
    virtual std::string getType() const = 0;
    
    virtual void accept(std::shared_ptr<IVisitor> visitor, 
                        std::shared_ptr<NPC> other) = 0;
    
    virtual std::string serialize() const;
    
    bool canAttack(const NPC& other, int range) const {
        return position.distanceTo(other.position) <= range;
    }
};