#include "FileManager.hpp"

bool FileManager::saveToFile(const std::string& filename, 
                            const std::vector<std::string>& data) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для записи: " << filename << std::endl;
        return false;
    }
    
    for (const auto& line : data) {
        file << line << std::endl;
    }
    
    file.close();
    return true;
}

std::vector<std::string> FileManager::loadFromFile(const std::string& filename) {
    std::vector<std::string> lines;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
        return lines;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line[0] != '#') {
            lines.push_back(line);
        }
    }
    
    file.close();
    return lines;
}

bool FileManager::appendToFile(const std::string& filename, 
                              const std::string& data) {
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для добавления: " << filename << std::endl;
        return false;
    }
    
    file << data << std::endl;
    file.close();
    return true;
}