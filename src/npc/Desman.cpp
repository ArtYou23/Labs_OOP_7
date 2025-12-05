#include "Desman.hpp"
#include "../patterns/visitor/IVisitor.hpp"

Desman::Desman(const std::string& name, int x, int y) 
    : NPC(name, x, y) {}

void Desman::accept(std::shared_ptr<IVisitor> visitor, 
                    std::shared_ptr<NPC> other) {
    auto self = std::static_pointer_cast<Desman>(shared_from_this());
    visitor->visitDesman(self, other);
}