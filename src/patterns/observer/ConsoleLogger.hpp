#pragma once
#include "IObserver.hpp"
#include <iostream>

class ConsoleLogger : public IObserver {
public:
    void onKill(const std::string& killer, const std::string& victim) override {
        std::cout << "[БОЙ] " << killer << " убил " << victim << std::endl;
    }
};