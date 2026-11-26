#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <functional>
#include "NPC.h"

// Точка спавна NPC
struct NPCESpawnPoint {
    sf::Vector2f position;
    std::string name;
    sf::Color color;
    NPCTInteractionType interactionType;
    
    NPCESpawnPoint(sf::Vector2f pos, const std::string& n, sf::Color c,
                   NPCTInteractionType type = NPCTInteractionType::TALK)
        : position(pos), name(n), color(c), interactionType(type) {}
};

// Менеджер NPC на уровне
class NPCSpawner {
private:
    std::vector<std::unique_ptr<NPC>> npcs;
    
public:
    NPCSpawner();
    ~NPCSpawner();
    
    // Спавн NPC
    void spawnNPC(const std::string& name, sf::Vector2f position,
                  sf::Color color = sf::Color(100, 150, 255),
                  NPCTInteractionType type = NPCTInteractionType::TALK);
    
    // Обновление всех NPC
    void update(float deltaTime, const sf::Sprite& playerSprite);
    
    // Отрисовка всех NPC
    void draw(sf::RenderWindow& window, sf::Clock clock);
    
    // Проверка взаимодействия
    bool checkPlayerInteraction(const sf::Sprite& playerSprite) const;
    
    // Получение ближайшего взаимодействуемого NPC
    NPC* getNearestInteractableNPC(const sf::Sprite& playerSprite) const;
    
    // Получение списка NPC
    std::vector<NPC*>& getNPCs();
    const std::vector<std::unique_ptr<NPC>>& getNPCs() const;
    
    // Удаление всех NPC
    void clear();
    
    // Поиск NPC по имени
    NPC* findNPCByName(const std::string& name);
};
