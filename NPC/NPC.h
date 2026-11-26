#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <memory>
#include "../Common/Body.h"
#include "../utils/utils.h"
#include "../consts.h"

// Состояние квеста NPC
enum class NPCQuestState {
    IDLE,           // NPC в режиме ожидания
    DIALOGUE,       // Идёт диалог с игроком
    QUEST_GIVEN,    // Квест выдан
    QUEST_COMPLETED // Квест выполнен
};

// Тип взаимодействия с NPC
enum class NPCTInteractionType {
    TALK,           // Просто разговор
    QUEST,          // Выдача квеста
    REWARD,         // Получение награды
    SHOP            // Торговля (заглушка)
};

// Одна строка диалога от NPC
struct NPCDialogueLine {
    std::string speaker;    // Имя говорящего
    std::string text;       // Текст диалога
    float duration;         // Длительность показа (сек)
    
    NPCDialogueLine(const std::string& spk, const std::string& txt, float dur = 3.0f)
        : speaker(spk), text(txt), duration(dur) {}
};

// Квест от NPC
struct NPCQuest {
    std::string questId;
    std::string title;
    std::string description;
    int requiredKills;
    int currentKills;
    int rewardGold;
    int rewardExp;
    NPCQuestState state;
    
    NPCQuest()
        : requiredKills(0), currentKills(0), rewardGold(0), rewardExp(0), state(NPCQuestState::IDLE) {}
    
    NPCQuest(const std::string& id, const std::string& ttl, const std::string& desc,
             int kills, int gold, int exp)
        : questId(id), title(ttl), description(desc),
          requiredKills(kills), currentKills(0), rewardGold(gold), rewardExp(exp),
          state(NPCQuestState::QUEST_GIVEN) {}
};

// NPC-сущность
class NPC : public Body {
private:
    // Диалог
    std::vector<NPCDialogueLine> dialogueLines;
    size_t currentDialogueIndex = 0;
    bool dialogueOpen = false;
    
    // Квест
    std::vector<NPCQuest> quests;
    NPCQuest* activeQuest = nullptr;
    
    // Визуал
    sf::Color npcColor;
    sf::Color highlightColor;
    sf::CircleShape interactionRing;
    sf::Clock idleAnimationClock;
    float idleOffset = 0.f;
    
    // Имя NPC
    std::string npcName;
    
    // Тип взаимодействия
    NPCTInteractionType interactionType;
    
    // Флаги
    bool interactable;
    bool hasInteracted;
    
public:
    static const int interactionPaddingX = 80;
    static const int interactionPaddingY = 60;
    
    NPC();
    NPC(sf::Vector2f position, const std::string& name, sf::Color color,
        NPCTInteractionType type = NPCTInteractionType::TALK);
    ~NPC();
    
    // Базовые методы Body
    void draw(sf::Clock clock, sf::RenderWindow& window) override;
    void setMotion(int) override {};
    int getMotion() override { return 0; }
    void moveX(float) override {};
    void moveY(float) override {};
    void flipRect(sf::Sprite*) override {};
    void setVelocity(sf::Vector2f) override {};
    sf::Vector2f getVelocity() override { return sf::Vector2f(0.f, 0.f); }
    
    // Диалог
    void addDialogueLine(const std::string& speaker, const std::string& text, float duration = 3.0f);
    void openDialogue();
    void closeDialogue();
    bool isDialogueOpen() const { return dialogueOpen; }
    void advanceDialogue();
    const std::vector<NPCDialogueLine>& getDialogueLines() const { return dialogueLines; }
    size_t getCurrentDialogueIndex() const { return currentDialogueIndex; }
    const NPCDialogueLine& getCurrentDialogueLine() const { 
        if (!dialogueLines.empty() && currentDialogueIndex < dialogueLines.size())
            return dialogueLines[currentDialogueIndex];
        static NPCDialogueLine empty("", "", 0);
        return empty;
    }
    
    // Квесты
    void addQuest(const std::string& id, const std::string& title, const std::string& desc,
                  int kills, int gold, int exp);
    void giveQuest(const std::string& questId);
    void completeQuest(const std::string& questId);
    void updateQuestKills(const std::string& questId, int kills);
    NPCQuest* getActiveQuest() { return activeQuest; }
    const NPCQuest* getActiveQuest() const { return activeQuest; }
    
    // Взаимодействие
    bool checkInteraction(const sf::Sprite& playerSprite) const;
    sf::FloatRect getInteractionBounds() const;
    NPCTInteractionType getInteractionType() const { return interactionType; }
    bool getIsInteractable() const { return interactable; }
    void setInteractable(bool val) { interactable = val; }
    
    // Геттеры
    const std::string& getName() const { return npcName; }
    sf::Vector2f getPosition() const { return sf::Vector2f(x, y); }
    sf::Color getHighlightColor() const { return highlightColor; }
    bool getHasBeenInteracted() const { return hasInteracted; }
    void setHasBeenInteracted(bool val) { hasInteracted = val; }
    
    // Анимация
    void updateIdleAnimation(float deltaTime);
    void setHighlight(bool highlight);
};
