#pragma once
#include <string>
#include <memory>
#include <vector>
#include <cmath>  // Добавляем для sqrt

struct Position {
    int x, y;
    
    Position(int x = 0, int y = 0) : x(x), y(y) {}
    
    double distanceTo(const Position& other) const {
        int dx = x - other.x;
        int dy = y - other.y;
        return std::sqrt(dx*dx + dy*dy);
    }
};

class NPC {
protected:
    std::string name;
    Position position;
    bool alive;
    int moveDistance;
    int killDistance;
    
public:
    NPC(const std::string& name, int x, int y, int moveDist, int killDist);
    virtual ~NPC() = default;
    
    virtual void move(int dx, int dy);
    virtual std::string getType() const = 0;
    
    bool isAlive() const { return alive; }
    void kill() { alive = false; }
    Position getPosition() const { return position; }
    std::string getName() const { return name; }
    int getMoveDistance() const { return moveDistance; }
    int getKillDistance() const { return killDistance; }
    
    virtual std::string serialize() const;
};