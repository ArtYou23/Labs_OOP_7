#include "Bittern.hpp"
#include "../patterns/visitor/IVisitor.hpp"

Bittern::Bittern(const std::string& name, int x, int y) 
    : NPC(name, x, y) {}

void Bittern::accept(std::shared_ptr<IVisitor> visitor, 
                     std::shared_ptr<NPC> other) {
    auto self = std::static_pointer_cast<Bittern>(shared_from_this());
    visitor->visitBittern(self, other);
}