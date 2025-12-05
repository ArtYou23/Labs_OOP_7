#pragma once
#include <memory>
#include <string>
#include <stdexcept>
#include "NPC.hpp"
#include "Bear.hpp"
#include "Bittern.hpp"
#include "Desman.hpp"

class NPCFactory {
public:
    static std::shared_ptr<NPC> createNPC(
        const std::string& type, 
        const std::string& name, 
        int x, int y
    ) {
        if (type == "Bear" || type == "bear") {
            return std::make_shared<Bear>(name, x, y);
        }
        else if (type == "Bittern" || type == "bittern") {
            return std::make_shared<Bittern>(name, x, y);
        }
        else if (type == "Desman" || type == "desman") {
            return std::make_shared<Desman>(name, x, y);
        }
        else {
            throw std::invalid_argument("Неизвестный тип NPC: " + type);
        }
    }
    
    static std::shared_ptr<NPC> createFromString(const std::string& data) {
        size_t pos1 = data.find(';');
        if (pos1 == std::string::npos) throw std::invalid_argument("Некорректный формат данных");
        
        size_t pos2 = data.find(';', pos1 + 1);
        if (pos2 == std::string::npos) throw std::invalid_argument("Некорректный формат данных");
        
        size_t pos3 = data.find(';', pos2 + 1);
        if (pos3 == std::string::npos) throw std::invalid_argument("Некорректный формат данных");
        
        std::string type = data.substr(0, pos1);
        std::string name = data.substr(pos1 + 1, pos2 - pos1 - 1);
        
        int x, y;
        try {
            x = std::stoi(data.substr(pos2 + 1, pos3 - pos2 - 1));
            y = std::stoi(data.substr(pos3 + 1));
        } catch (const std::exception&) {
            throw std::invalid_argument("Некорректные координаты");
        }
        
        return createNPC(type, name, x, y);
    }
};