#pragma once
#include "../../utils/forward_decls.hpp" 

class IVisitor {
public:
    virtual ~IVisitor() = default;
    
    virtual void visitBear(Bearptr bear, NPCptr other) = 0;
    virtual void visitBittern(Bitternptr bittern, NPCptr other) = 0;
    virtual void visitDesman(Desmanptr desman, NPCptr other) = 0;
};