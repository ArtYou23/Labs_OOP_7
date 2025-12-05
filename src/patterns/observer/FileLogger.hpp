#pragma once
#include "IObserver.hpp"
#include <fstream>
#include <iostream>

class FileLogger : public IObserver {
private:
    std::ofstream logFile;
    
public:
    FileLogger(const std::string& filename) {
        logFile.open(filename, std::ios::app);  
        if (!logFile.is_open()) {
            std::cerr << "Ошибка открытия файла логов: " << filename << std::endl;
        }
    }
    
    ~FileLogger() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }
    
    void onKill(const std::string& killer, const std::string& victim) override {
        if (logFile.is_open()) {
            logFile << killer << " убил " << victim << std::endl;
        }
    }
};