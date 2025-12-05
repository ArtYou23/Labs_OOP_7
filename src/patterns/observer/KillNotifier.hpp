#pragma once
#include "IObserver.hpp"
#include <vector>
#include <memory>

class KillNotifier {
private:
    std::vector<std::shared_ptr<IObserver>> observers;
    
public:
    void attach(std::shared_ptr<IObserver> observer) {
        observers.push_back(observer);
    }
    
    void detach(std::shared_ptr<IObserver> observer) {
        observers.erase(
            std::remove(observers.begin(), observers.end(), observer),
            observers.end()
        );
    }
    
    void notify(const std::string& killer, const std::string& victim) {
        for (auto& observer : observers) {
            observer->onKill(killer, victim);
        }
    }
};