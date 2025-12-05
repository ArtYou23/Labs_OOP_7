#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <iostream>

class FileManager {
public:
    static bool saveToFile(const std::string& filename, 
                          const std::vector<std::string>& data);
    
    static std::vector<std::string> loadFromFile(const std::string& filename);
    
    static bool appendToFile(const std::string& filename, 
                            const std::string& data);
};