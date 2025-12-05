#pragma once
#include "IVisitor.hpp"
#include "../../utils/forward_decls.hpp"
#include "../observer/KillNotifier.hpp"

class FightVisitor : public IVisitor {
private:
    NPCptr winner;
    NPCptr loser;
    std::shared_ptr<KillNotifier> notifier;
    
public:
    FightVisitor(std::shared_ptr<KillNotifier> notifier) 
        : notifier(notifier), winner(nullptr), loser(nullptr) {}
    
    NPCptr getWinner() const { return winner; }
    NPCptr getLoser() const { return loser; }
    void reset() { winner = nullptr; loser = nullptr; }
    
    void visitBear(Bearptr bear, NPCptr other) override;
    void visitBittern(Bitternptr bittern, NPCptr other) override;
    void visitDesman(Desmanptr desman, NPCptr other) override;
    
private:
    void setResult(NPCptr win, NPCptr lose);
};