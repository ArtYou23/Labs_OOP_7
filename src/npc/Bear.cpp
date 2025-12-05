#include "Bear.hpp"
#include "../patterns/visitor/IVisitor.hpp"

Bear::Bear(const std::string& name, int x, int y) 
    : NPC(name, x, y) {}

void Bear::accept(std::shared_ptr<IVisitor> visitor, 
                  std::shared_ptr<NPC> other) {
    auto self = std::static_pointer_cast<Bear>(shared_from_this());
    visitor->visitBear(self, other);
}