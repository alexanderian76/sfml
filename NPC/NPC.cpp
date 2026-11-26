#include "NPC.h"
#include <iostream>

NPC::NPC() {
    x = 500;
    y = 300;
    direction = 1;
    health = 100;
    speed = 0.f;
    npcColor = sf::Color(100, 150, 255);
    highlightColor = sf::Color(150, 200, 255);
    interactionType = NPCTInteractionType::TALK;
    interactable = true;
    hasInteracted = false;
    
    // Инициализация кольца взаимодействия
    interactionRing.setRadius(35);
    interactionRing.setFillColor(sf::Color(100, 150, 255, 50));
    interactionRing.setOutlineThickness(2);
    interactionRing.setOutlineColor(sf::Color(100, 150, 255));
    interactionRing.setPosition(sf::Vector2f(x - 17, y - 17));
}

NPC::NPC(sf::Vector2f position, const std::string& name, sf::Color color,
         NPCTInteractionType type)
    : npcName(name), npcColor(color), highlightColor(color),
      interactionType(type), interactable(true), hasInteracted(false) {
    x = position.x;
    y = position.y;
    direction = 1;
    health = 100;
    speed = 0.f;
    highlightColor.a = 200;
    
    // Инициализация кольца взаимодействия
    interactionRing.setRadius(35);
    interactionRing.setFillColor(sf::Color(npcColor.r, npcColor.g, npcColor.b, 50));
    interactionRing.setOutlineThickness(2);
    interactionRing.setOutlineColor(sf::Color(npcColor.r, npcColor.g, npcColor.b));
    interactionRing.setPosition(sf::Vector2f(x - 17, y - 17));
}

NPC::~NPC() {
    if (sprite) {
        delete sprite;
        sprite = nullptr;
    }
}

void NPC::draw(sf::Clock clock, sf::RenderWindow& window) {
    // Создание спрайта NPC (простой цветной спрайт)
    if (!sprite) {
        // Создаём текстуру программно
        sf::RenderTexture texture(sf::Vector2u(64, 64));
        texture.clear(sf::Color::Transparent);
        
        sf::RectangleShape body(sf::Vector2f(40, 50));
        body.setPosition(sf::Vector2f(12, 14));
        body.setFillColor(npcColor);
        body.setOutlineThickness(2);
        body.setOutlineColor(sf::Color(50, 50, 50));
        
        texture.draw(body);
        
        // Голова
        sf::CircleShape head(15);
        head.setPosition(sf::Vector2f(24, 0));
        head.setFillColor(npcColor);
        head.setOutlineThickness(2);
        head.setOutlineColor(sf::Color(50, 50, 50));
        
        texture.draw(head);
        
        texture.display();
        
        sprite = new sf::Sprite(texture.getTexture());
        sprite->setOrigin(sf::Vector2f(32, 32));
    }
    
    sprite->setPosition(sf::Vector2f(x, y));
    
    // Анимация idle (лёгкое покачивание)
    float j = clock.getElapsedTime().asSeconds();
    float bobY = sin(j * 2.f) * 2.f;
    sprite->setPosition(sf::Vector2f(x, y + bobY));
    
    // Кольцо взаимодействия
    if (interactable) {
        float pulse = sin(j * 3.f) * 5.f;
        interactionRing.setPosition(sf::Vector2f(x - 17 - pulse/2, y - 17 - pulse/2));
        interactionRing.setRadius(17 + pulse);
        window.draw(interactionRing);
    }
    
    // Имя NPC
    if (!npcName.empty()) {
        // Рисуем фон с именем
        sf::RectangleShape nameBg(sf::Vector2f(npcName.size() * 8 + 10, 20));
        nameBg.setPosition(sf::Vector2f(x - 40, y - 45));
        nameBg.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(nameBg);
    }
    
    // Индикатор взаимодействия (!)
    if (interactable && !hasInteracted) {
        // Рисуем желтый круг как индикатор вместо текста
        sf::CircleShape indicator(8);
        indicator.setFillColor(sf::Color::Yellow);
        indicator.setPosition(sf::Vector2f(x - 8, y - 55));
        window.draw(indicator);
    }
    
    // Отрисовка спрайта
    window.draw(*sprite);
    
    // Полоска здоровья (если есть повреждения)
    if (health < 100) {
        sf::RectangleShape healthBar(sf::Vector2f(40, 5));
        healthBar.setFillColor(sf::Color::Red);
        healthBar.setPosition(sf::Vector2f(x - 20, y - 30));
        window.draw(healthBar);
        
        sf::RectangleShape currentHealth(sf::Vector2f(40 * (health / 100.f), 5));
        currentHealth.setFillColor(sf::Color::Green);
        currentHealth.setPosition(sf::Vector2f(x - 20, y - 30));
        window.draw(currentHealth);
    }
}

void NPC::openDialogue() {
    dialogueOpen = true;
    currentDialogueIndex = 0;
    hasInteracted = true;
}

void NPC::closeDialogue() {
    dialogueOpen = false;
    currentDialogueIndex = 0;
}

void NPC::advanceDialogue() {
    if (!dialogueLines.empty()) {
        currentDialogueIndex++;
        if (currentDialogueIndex >= dialogueLines.size()) {
            closeDialogue();
        }
    }
}

void NPC::addDialogueLine(const std::string& speaker, const std::string& text, float duration) {
    dialogueLines.emplace_back(speaker, text, duration);
}

void NPC::addQuest(const std::string& id, const std::string& title, const std::string& desc,
                   int kills, int gold, int exp) {
    quests.emplace_back(id, title, desc, kills, gold, exp);
}

void NPC::giveQuest(const std::string& questId) {
    for (auto& quest : quests) {
        if (quest.questId == questId && quest.state == NPCQuestState::IDLE) {
            quest.state = NPCQuestState::QUEST_GIVEN;
            activeQuest = &quest;
            break;
        }
    }
}

void NPC::completeQuest(const std::string& questId) {
    for (auto& quest : quests) {
        if (quest.questId == questId && quest.state == NPCQuestState::QUEST_GIVEN) {
            quest.state = NPCQuestState::QUEST_COMPLETED;
            if (activeQuest == &quest) {
                activeQuest = nullptr;
            }
            break;
        }
    }
}

void NPC::updateQuestKills(const std::string& questId, int kills) {
    for (auto& quest : quests) {
        if (quest.questId == questId && quest.state == NPCQuestState::QUEST_GIVEN) {
            quest.currentKills += kills;
            if (quest.currentKills >= quest.requiredKills) {
                completeQuest(questId);
            }
            break;
        }
    }
}

bool NPC::checkInteraction(const sf::Sprite& playerSprite) const {
    if (!interactable) return false;
    
    sf::Vector2f npcPos = sf::Vector2f(x, y);
    sf::Vector2f playerPos = playerSprite.getPosition();
    
    float dx = npcPos.x - playerPos.x;
    float dy = npcPos.y - playerPos.y;
    float distance = sqrt(dx * dx + dy * dy);
    
    return distance < static_cast<float>(interactionPaddingX);
}

sf::FloatRect NPC::getInteractionBounds() const {
    return sf::FloatRect(
        sf::Vector2f(x - interactionPaddingX / 2.f, y - interactionPaddingY / 2.f),
        sf::Vector2f(static_cast<float>(interactionPaddingX), static_cast<float>(interactionPaddingY))
    );
}

void NPC::updateIdleAnimation(float deltaTime) {
    idleOffset = sin(idleAnimationClock.getElapsedTime().asSeconds() * 2.f) * 2.f;
}

void NPC::setHighlight(bool highlight) {
    if (highlight) {
        npcColor = highlightColor;
    } else {
        // Восстанавливаем базовый цвет (упрощённо)
        npcColor.a = 255;
    }
}
