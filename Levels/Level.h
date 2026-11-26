#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>
#include "../consts.h"

struct EnemySpawnPoint {
    sf::Vector2f position;
    EnemyType type;
    int count;
    
    EnemySpawnPoint(sf::Vector2f pos, EnemyType t, int c = 1)
        : position(pos), type(t), count(c) {}
};

// Точка спавна NPC
struct NPCSpawnPoint {
    sf::Vector2f position;
    std::string name;
    sf::Color color;
    int interactionType; // NPCTInteractionType enum value
    
    NPCSpawnPoint(sf::Vector2f pos, const std::string& n, sf::Color c, int type = 0)
        : position(pos), name(n), color(c), interactionType(type) {}
};

struct LevelData {
    int id;
    std::string name;
    std::string description;
    LevelTheme theme;
    sf::Vector2u mapSize;
    std::vector<int> mapData;
    sf::Vector2f playerSpawn;
    std::vector<EnemySpawnPoint> enemySpawns;
    std::vector<NPCSpawnPoint> npcSpawns;
    sf::Color backgroundColor;
    sf::Color wallColor;
    sf::Color accentColor;
    int maxEnemies;
    float spawnRate;
    int requiredKills;
    bool isUnlocked;
    
    LevelData()
        : id(0), theme(LevelTheme::FOREST), mapSize(100, 100),
          playerSpawn({500.f, 500.f}), wallColor(sf::Color::Blue),
          accentColor(sf::Color::Yellow), maxEnemies(10), spawnRate(2.0f),
          requiredKills(0), isUnlocked(true) {}
    
    bool isWall(int x, int y) const {
        if (x < 0 || x >= mapSize.x || y < 0 || y >= mapSize.y)
            return true;
        return mapData[y * mapSize.x + x] == 1;
    }

    void unlock()
    {
        isUnlocked = true;
    }

};

class LevelManager {
public:
    static LevelData* getCurrentLevel() { return currentLevel; }
    static void setCurrentLevel(LevelData* level);
    static int getCurrentLevelId() { return currentLevel ? currentLevel->id : 0; }
    static int getCompletedLevels() { return completedLevels; }
    static void addCompletedLevel(int id);
    static bool isLevelUnlocked(int id);
    
    static const std::vector<LevelData*> getAllLevels();
    
private:
    static LevelData* currentLevel;
    static int completedLevels;
    static std::vector<LevelData*> levels;
    static void initLevels();
};
