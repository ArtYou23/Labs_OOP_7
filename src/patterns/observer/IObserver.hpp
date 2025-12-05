#pragma once
#include <string>

class IObserver {
public:
    virtual ~IObserver() = default; 
    
    virtual void onKill(const std::string& killer, 
                        const std::string& victim) = 0;
};