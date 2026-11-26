#include "Level.h"
#include <algorithm>
#include <iostream>

LevelData* LevelManager::currentLevel = nullptr;
int LevelManager::completedLevels = 0;
std::vector<LevelData*> LevelManager::levels;

void LevelManager::setCurrentLevel(LevelData* level) {
    currentLevel = level;
}

void LevelManager::addCompletedLevel(int id) {
    for (auto& level : levels) {
        if (level->id == id) {
            level->isUnlocked = true;
            break;
        }
    }
    if (id > completedLevels) {
        completedLevels = id;
    }
}

bool LevelManager::isLevelUnlocked(int id) {
    for (const auto& level : levels) {
        if (level->id == id) {
            return level->isUnlocked;
        }
    }
    return false;
}


const std::vector<LevelData*> LevelManager::getAllLevels() {
    std::cout << "LOAD LEVELS" << std::endl;
    if (levels.empty()) {
        initLevels();
    }
    return levels;
}

void LevelManager::initLevels() {
    // Level 1 - Forest
    LevelData* level1 = new LevelData;
    level1->id = 1;
    level1->name = "Тёмный Лес";
    level1->description = "Первое испытание. Пройдите через лес, полный опасностей.";
    level1->theme = LevelTheme::FOREST;
    level1->mapSize = {60, 40};
    level1->mapData.resize(60 * 40, 0);
    // Borders
    for (int i = 0; i < 60; i++) {
        level1->mapData[i] = 1;
        level1->mapData[(39) * 60 + i] = 1;
    }
    for (int i = 0; i < 40; i++) {
        level1->mapData[i * 60] = 1;
        level1->mapData[i * 60 + 59] = 1;
    }
    // Internal walls
    for (int i = 15; i < 30; i++) level1->mapData[i * 60 + 20] = 1;
    for (int i = 10; i < 25; i++) level1->mapData[i * 60 + 40] = 1;
    for (int i = 5; i < 15; i++) level1->mapData[i * 60 + 30] = 1;
    level1->playerSpawn = {100.f, 100.f};
    level1->enemySpawns = {
        EnemySpawnPoint({400.f, 200.f}, EnemyType::BASIC, 3),
        EnemySpawnPoint({800.f, 300.f}, EnemyType::FAST, 2),
        EnemySpawnPoint({1200.f, 150.f}, EnemyType::RANGED, 2)
    };
    level1->npcSpawns = {
        NPCSpawnPoint({250.f, 250.f}, "Старейшина Эйлин", sf::Color(100, 200, 100), 0),
        NPCSpawnPoint({600.f, 150.f}, "Стражник Торин", sf::Color(200, 150, 100), 1)
    };
    level1->backgroundColor = sf::Color(20, 40, 20);
    level1->wallColor = sf::Color(60, 90, 40);
    level1->accentColor = sf::Color(100, 200, 100);
    level1->maxEnemies = 10;
    level1->spawnRate = 2.0f;
    level1->requiredKills = 1;
    level1->isUnlocked = true;
    levels.push_back(level1);
    
    // Level 2 - Cave
    LevelData* level2 = new LevelData;
    level2->id = 2;
    level2->name = "Древние Пещеры";
    level2->description = "Тёмные пещеры скрывают не менее древних существ.";
    level2->theme = LevelTheme::CAVE;
    level2->mapSize = {70, 50};
    level2->mapData.resize(70 * 50, 0);
    for (int i = 0; i < 70; i++) {
        level2->mapData[i] = 1;
        level2->mapData[(49) * 70 + i] = 1;
    }
    for (int i = 0; i < 50; i++) {
        level2->mapData[i * 70] = 1;
        level2->mapData[i * 70 + 69] = 1;
    }
    // Maze-like walls
    for (int i = 10; i < 40; i++) level2->mapData[i * 70 + 25] = 1;
    for (int i = 5; i < 35; i++) level2->mapData[i * 70 + 45] = 1;
    for (int i = 15; i < 30; i++) level2->mapData[i * 70 + 15] = 1;
    for (int i = 20; i < 45; i++) level2->mapData[i * 70 + 55] = 1;
    level2->playerSpawn = {100.f, 100.f};
    level2->enemySpawns = {
        EnemySpawnPoint({500.f, 300.f}, EnemyType::TANK, 2),
        EnemySpawnPoint({900.f, 200.f}, EnemyType::BASIC, 4),
        EnemySpawnPoint({1300.f, 400.f}, EnemyType::FAST, 3)
    };
    level2->npcSpawns = {
        NPCSpawnPoint({300.f, 400.f}, "Исследователь Мира", sf::Color(150, 100, 200), 0)
    };
    level2->backgroundColor = sf::Color(30, 25, 35);
    level2->wallColor = sf::Color(50, 40, 60);
    level2->accentColor = sf::Color(150, 100, 200);
    level2->maxEnemies = 15;
    level2->spawnRate = 1.5f;
    level2->requiredKills = 25;
    level2->isUnlocked = false;
    levels.push_back(level2);
    
    // Level 3 - Desert
    LevelData* level3 = new LevelData;
    level3->id = 3;
    level3->name = "Песчаные Руины";
    level3->description = "Разрушенный город в пустыне. Остерегайтесь засад.";
    level3->theme = LevelTheme::DESERT;
    level3->mapSize = {80, 50};
    level3->mapData.resize(80 * 50, 0);
    for (int i = 0; i < 80; i++) {
        level3->mapData[i] = 1;
        level3->mapData[(49) * 80 + i] = 1;
    }
    for (int i = 0; i < 50; i++) {
        level3->mapData[i * 80] = 1;
        level3->mapData[i * 80 + 79] = 1;
    }
    // Ruins pattern
    for (int i = 5; i < 20; i++) level3->mapData[i * 80 + 30] = 1;
    for (int i = 5; i < 20; i++) level3->mapData[i * 80 + 35] = 1;
    for (int i = 10; i < 25; i++) level3->mapData[i * 80 + 50] = 1;
    for (int i = 10; i < 25; i++) level3->mapData[i * 80 + 55] = 1;
    for (int i = 30; i < 45; i++) level3->mapData[i * 80 + 40] = 1;
    level3->playerSpawn = {100.f, 100.f};
    level3->enemySpawns = {
        EnemySpawnPoint({600.f, 400.f}, EnemyType::RANGED, 4),
        EnemySpawnPoint({1100.f, 200.f}, EnemyType::TANK, 3),
        EnemySpawnPoint({1500.f, 350.f}, EnemyType::HEALER, 2)
    };
    level3->npcSpawns = {
        NPCSpawnPoint({400.f, 200.f}, "Торговец Зейн", sf::Color(255, 200, 100), 3),
        NPCSpawnPoint({1000.f, 450.f}, "Ремесленник Лира", sf::Color(200, 100, 150), 1)
    };
    level3->backgroundColor = sf::Color(60, 50, 30);
    level3->wallColor = sf::Color(120, 100, 60);
    level3->accentColor = sf::Color(255, 200, 100);
    level3->maxEnemies = 18;
    level3->spawnRate = 1.2f;
    level3->requiredKills = 35;
    level3->isUnlocked = false;
    levels.push_back(level3);
    
    // Level 4 - Castle
    LevelData* level4 = new LevelData;
    level4->id = 4;
    level4->name = "Замок Тьмы";
    level4->description = "Цитадель зла. Только сильнейшие достигнут трона.";
    level4->theme = LevelTheme::CASTLE;
    level4->mapSize = {90, 60};
    level4->mapData.resize(90 * 60, 0);
    for (int i = 0; i < 90; i++) {
        level4->mapData[i] = 1;
        level4->mapData[(59) * 90 + i] = 1;
    }
    for (int i = 0; i < 60; i++) {
        level4->mapData[i * 90] = 1;
        level4->mapData[i * 90 + 89] = 1;
    }
    // Castle corridors
    for (int i = 10; i < 50; i++) level4->mapData[i * 90 + 30] = 1;
    for (int i = 10; i < 50; i++) level4->mapData[i * 90 + 60] = 1;
    for (int i = 20; i < 40; i++) level4->mapData[i * 90 + 45] = 1;
    level4->playerSpawn = {100.f, 100.f};
    level4->enemySpawns = {
        EnemySpawnPoint({500.f, 300.f}, EnemyType::TANK, 4),
        EnemySpawnPoint({1000.f, 200.f}, EnemyType::RANGED, 5),
        EnemySpawnPoint({1500.f, 400.f}, EnemyType::HEALER, 3),
        EnemySpawnPoint({2000.f, 150.f}, EnemyType::FAST, 4)
    };
    level4->npcSpawns = {
        NPCSpawnPoint({300.f, 500.f}, "Заколдованный Советник", sf::Color(150, 150, 255), 0)
    };
    level4->backgroundColor = sf::Color(40, 20, 30);
    level4->wallColor = sf::Color(70, 40, 50);
    level4->accentColor = sf::Color(200, 50, 50);
    level4->maxEnemies = 25;
    level4->spawnRate = 1.0f;
    level4->requiredKills = 50;
    level4->isUnlocked = false;
    levels.push_back(level4);
    
    // Level 5 - Boss
    LevelData* level5 = new LevelData;
    level5->id = 5;
    level5->name = "Логово Босса";
    level5->description = "Финальное испытание. Победите Тёмного Лорда!";
    level5->theme = LevelTheme::BOSS;
    level5->mapSize = {100, 70};
    level5->mapData.resize(100 * 70, 0);
    for (int i = 0; i < 100; i++) {
        level5->mapData[i] = 1;
        level5->mapData[(69) * 100 + i] = 1;
    }
    for (int i = 0; i < 70; i++) {
        level5->mapData[i * 100] = 1;
        level5->mapData[i * 100 + 99] = 1;
    }
    // Arena with some cover
    for (int i = 20; i < 30; i++) level5->mapData[i * 100 + 50] = 1;
    for (int i = 40; i < 50; i++) level5->mapData[i * 100 + 50] = 1;
    for (int i = 30; i < 40; i++) level5->mapData[i * 100 + 30] = 1;
    for (int i = 30; i < 40; i++) level5->mapData[i * 100 + 70] = 1;
    level5->playerSpawn = {200.f, 200.f};
    level5->enemySpawns = {
        EnemySpawnPoint({1400.f, 500.f}, EnemyType::BOSS, 1),
        EnemySpawnPoint({800.f, 100.f}, EnemyType::TANK, 3),
        EnemySpawnPoint({2000.f, 100.f}, EnemyType::RANGED, 3)
    };
    level5->npcSpawns = {
        NPCSpawnPoint({500.f, 300.f}, "Дух Предка", sf::Color(255, 255, 200), 2)
    };
    level5->backgroundColor = sf::Color(50, 10, 10);
    level5->wallColor = sf::Color(80, 20, 30);
    level5->accentColor = sf::Color(255, 0, 0);
    level5->maxEnemies = 10;
    level5->spawnRate = 3.0f;
    level5->requiredKills = 1;
    level5->isUnlocked = false;
    levels.push_back(level5);
    
    std::cout << "Initialized " << levels.size() << " levels" << std::endl;
}
