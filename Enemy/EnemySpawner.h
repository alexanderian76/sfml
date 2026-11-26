#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Enemy.h"
#include <functional>

class EnemySpawner {
public:
    EnemySpawner(sf::Texture& enemyTexture);
    
    void update(float deltaTime, const sf::Sprite& playerSprite);
    void draw(sf::RenderWindow& window);
    void spawnEnemy(EnemyType type, const sf::Vector2f& playerPos);
    
    std::vector<Enemy*>& getEnemies() { return enemies; }
    
    void setSpawnRate(float rate) { spawnRate = rate; }
    void setMaxEnemies(int max) { maxEnemies = max; }
    
    // Callback для генерации лута при смерти врага
    std::function<void(const sf::Vector2f&, EnemyType)> onEnemyDeath;
    
    ~EnemySpawner() {
        for (auto *enemy : enemies) {
            delete enemy;
        }
        enemies.clear();
    }

private:
    sf::Texture& enemyTexture;
    std::vector<Enemy*> enemies;
    float spawnTimer;
    float spawnRate;
    int maxEnemies;
    
    sf::Vector2f getSpawnPosition(const sf::Vector2f& playerPos);
    EnemyType getRandomEnemyType();
};