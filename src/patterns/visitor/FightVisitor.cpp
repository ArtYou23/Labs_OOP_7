#include "FightVisitor.hpp"
#include "../../npc/Bear.hpp"
#include "../../npc/Bittern.hpp"
#include "../../npc/Desman.hpp"
#include <iostream>

void FightVisitor::setResult(NPCptr win, NPCptr lose) {
    winner = win;
    loser = lose;
    if (notifier && win && lose) {
        notifier->notify(win->getName(), lose->getName());
    }
}

void FightVisitor::visitBear(Bearptr bear, NPCptr other) {
    std::cout << "Медведь " << bear->getName() << " атакует " 
              << other->getName() << " (" << other->getType() << ")" << std::endl;
    
    if (other->getType() != "Bear") {
        setResult(bear, other);
    } else {
        std::cout << "  -> Медведи не дерутся друг с другом" << std::endl;
    }
}

void FightVisitor::visitBittern(Bitternptr bittern, NPCptr other) {
    std::cout << "Выпь " << bittern->getName() << " атакует " 
              << other->getName() << " (" << other->getType() << ")" << std::endl;
    
    if (other->getType() == "Bear") {
        setResult(other, bittern);  
    } else {
        std::cout << "  -> Выпь никого не обижает" << std::endl;
    }
}

void FightVisitor::visitDesman(Desmanptr desman, NPCptr other) {
    std::cout << "Выхухоль " << desman->getName() << " атакует " 
              << other->getName() << " (" << other->getType() << ")" << std::endl;
    
    if (other->getType() == "Bear") {
        setResult(desman, other);
    } else {
        std::cout << "  -> Выхухоль игнорирует " << other->getType() << std::endl;
    }
}