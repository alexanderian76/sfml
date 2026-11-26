#include "NPCSpawner.h"
#include <algorithm>
#include <iostream>

NPCSpawner::NPCSpawner() {
}

NPCSpawner::~NPCSpawner() {
    clear();
}

void NPCSpawner::spawnNPC(const std::string& name, sf::Vector2f position,
                          sf::Color color, NPCTInteractionType type) {
    auto npc = std::make_unique<NPC>(position, name, color, type);
    npcs.push_back(std::move(npc));
}

void NPCSpawner::update(float deltaTime, const sf::Sprite& playerSprite) {
    for (auto& npc : npcs) {
        npc->updateIdleAnimation(deltaTime);
    }
}

void NPCSpawner::draw(sf::RenderWindow& window, sf::Clock clock) {
    for (auto& npc : npcs) {
        npc->draw(clock, window);
    }
}

bool NPCSpawner::checkPlayerInteraction(const sf::Sprite& playerSprite) const {
    for (const auto& npc : npcs) {
        if (npc->checkInteraction(playerSprite)) {
            return true;
        }
    }
    return false;
}

NPC* NPCSpawner::getNearestInteractableNPC(const sf::Sprite& playerSprite) const {
    NPC* nearest = nullptr;
    float minDistance = std::numeric_limits<float>::max();
    
    sf::Vector2f playerPos = playerSprite.getPosition();
    
    for (const auto& npc : npcs) {
        if (!npc->getIsInteractable()) continue;
        
        sf::Vector2f npcPos = npc->getPosition();
        float dx = npcPos.x - playerPos.x;
        float dy = npcPos.y - playerPos.y;
        float distance = sqrt(dx * dx + dy * dy);
        
        if (distance < static_cast<float>(NPC::interactionPaddingX) && distance < minDistance) {
            minDistance = distance;
            nearest = npc.get();
        }
    }
    
    return nearest;
}

std::vector<NPC*>& NPCSpawner::getNPCs() {
    return reinterpret_cast<std::vector<NPC*>&>(npcs);
}

const std::vector<std::unique_ptr<NPC>>& NPCSpawner::getNPCs() const {
    return npcs;
}

void NPCSpawner::clear() {
    npcs.clear();
}

NPC* NPCSpawner::findNPCByName(const std::string& name) {
    for (auto& npc : npcs) {
        if (npc->getName() == name) {
            return npc.get();
        }
    }
    return nullptr;
}
