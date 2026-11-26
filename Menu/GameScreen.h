// GameScreen.hpp
#pragma once
#include <SFML/Audio.hpp>
#include "Screen.h"
#include "Menu.h"
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include "../PlayerController.h"
#include "../GlobalObjects.h"
#include "../Enemy/EnemySpawner.h"
#include "../utils/utils.h"
#include "../Sound/SoundScreen.h"
#include "../consts.h"
#include "../Loot/LootSelectionScreen.h"
#include "../Loot/InventoryScreen.h"
#include "../Levels/LevelManager.h"
#include "../Levels/LevelTransition.h"
#include "../Levels/LevelCompleteScreen.h"
#include "../NPC/NPCSpawner.h"
#include "../NPC/NPCDialogueWindow.h"

// ==================== СТРУКТУРЫ ДАННЫХ УРОВНЯ ====================

enum class ObjectType { CHEST, DOOR, SWITCH, FLAG };
enum class TrapType { SPIKES, POISON, FIRE, LAVA };
enum class CollectibleType { HEALTH_POTION, GOLD_COIN, MANA_POTION, KEY };

struct InteractiveObject {
    sf::RectangleShape shape;
    sf::Vector2f position;
    ObjectType type;
    bool isOpen = false;
    bool isActive = false;
    int goldValue = 0;
    int requiredKeys = 0;
    bool contains(sf::Vector2f point) const {
        return shape.getGlobalBounds().contains(point);
    }
};

struct Trap {
    sf::RectangleShape shape;
    sf::Vector2f position;
    TrapType type;
    float damage = 10.f;
    float cooldown = 0.f;
    float maxCooldown = 2.f;
    bool isTriggered = false;
    sf::Color baseColor;
    sf::Color activeColor;
    
    bool contains(sf::Vector2f point) const {
        return shape.getGlobalBounds().contains(point);
    }
};

struct Collectible {
    sf::CircleShape shape;
    sf::Vector2f position;
    CollectibleType type;
    bool collected = false;
    float value = 0.f;
    sf::Color color;
    sf::Clock collectClock;
    float bobOffset = 0.f;
    
    bool contains(sf::Vector2f point) const {
        return shape.getGlobalBounds().contains(point);
    }
};

struct Checkpoint {
    sf::RectangleShape shape;
    sf::Vector2f position;
    bool activated = false;
    sf::Vector2f respawnPosition;
};

struct Particle {
    sf::CircleShape shape;
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float lifetime = 0.f;
    float maxLifetime = 1.f;
    bool active = false;
};

class GameScreen : public Screen
{
private:
    PlayerController player;
    sf::Texture backgroundTexture, enemyTexture;
    EnemySpawner *spawner = nullptr;
    sf::Clock clock;
    sf::Clock gameClock;
    sf::Sprite* background = nullptr;
    sf::Sprite* minimapSpritePtr = nullptr;
    std::vector<LevelTransition*> transitions;
    
    int enemiesKilled = 0;
    bool levelComplete = false;
    sf::RectangleShape hudBackground;
    bool isFontLoaded = false;
    sf::Font font;
    
    struct Decoration {
        sf::RectangleShape shape;
        sf::Vector2f position;
    };
    std::vector<Decoration> decorations;
    
    // Новые системы
    std::vector<InteractiveObject> interactiveObjects;
    std::vector<Trap> traps;
    std::vector<Collectible> collectibles;
    std::vector<Checkpoint> checkpoints;
    std::vector<Particle> particles;
    
    // NPC система
    NPCSpawner* npcSpawner;
    NPCDialogueWindow* dialogueWindow;
    NPC* currentInteractedNPC;
    
    sf::RectangleShape minimap;
    sf::Image minimapImage;
    sf::Texture minimapTexture;

    
    sf::RectangleShape progressBar;
    sf::RectangleShape progressFill;
    
    sf::RectangleShape bossHealthBar;
    sf::RectangleShape bossHealthFill;
    int currentBossPhase = 0;
    
    sf::Vector2f playerRespawnPosition;
    int keysCollected = 0;
    int goldCollected = 0;
    
    // Фоновые эффекты
    sf::RectangleShape ambientOverlay;
    sf::RectangleShape vignette;
    
    // Часы
    sf::Clock deathClock;
    
    // NPC взаимодействие
    bool npcInteractionActive;
    std::string interactionPromptText;
    sf::RectangleShape interactionPromptBackground;
    
    // RNG
    std::mt19937 levelRng;
    
    void createLevelBackground(const LevelData& level) {
        // Create colored background based on level theme
        unsigned int width = static_cast<unsigned int>(level.mapSize.x * 10 * scale);
        unsigned int height = static_cast<unsigned int>(level.mapSize.y * 10 * scale);
        sf::RenderTexture renderTexture(sf::Vector2u(width, height));
        sf::RectangleShape bgShape(sf::Vector2f(static_cast<float>(width), static_cast<float>(height)));
        bgShape.setFillColor(level.backgroundColor);
        renderTexture.draw(bgShape);
        renderTexture.display();
        
        sf::Texture bgTexture = renderTexture.getTexture();
        if (background) {
            delete background;
        }
        background = new sf::Sprite(bgTexture);
        background->setPosition(sf::Vector2f(0, 0));
    }
    
    void spawnEnemiesAtPoints(const LevelData& level) {
        std::uniform_int_distribution<int> offsetDist(-50, 50);
        for (const auto& spawn : level.enemySpawns) {
            for (int i = 0; i < spawn.count; i++) {
                float offsetX = static_cast<float>(offsetDist(levelRng));
                float offsetY = static_cast<float>(offsetDist(levelRng));
                spawner->spawnEnemy(spawn.type, sf::Vector2f(spawn.position.x + offsetX, spawn.position.y + offsetY));
            }
        }
    }
    
    void createInteractiveObjects(const LevelData& level) {
        interactiveObjects.clear();
        
        // Create some interactive objects based on level theme
        std::uniform_int_distribution<int> objDist(5, static_cast<int>(level.mapSize.x - 5));
        std::uniform_int_distribution<int> objDistY(5, static_cast<int>(level.mapSize.y - 5));
        
        // Create chests
        for (int i = 0; i < 5; i++) {
            InteractiveObject obj;
            int x = objDist(levelRng) * 10 * scale;
            int y = objDistY(levelRng) * 10 * scale;
            
            if (!level.isWall(x / (10 * scale), y / (10 * scale))) {
                obj.shape.setSize(sf::Vector2f(30, 30));
                obj.shape.setPosition(sf::Vector2f(x, y));
                obj.type = ObjectType::CHEST;
                obj.goldValue = 10 + (levelRng() % 50);
                obj.shape.setFillColor(sf::Color(180, 140, 40));
                obj.shape.setOutlineThickness(2);
                obj.shape.setOutlineColor(sf::Color(120, 90, 20));
                interactiveObjects.push_back(obj);
            }
        }
        
        // Create doors
        for (int i = 0; i < 3; i++) {
            InteractiveObject obj;
            int x = objDist(levelRng) * 10 * scale;
            int y = objDistY(levelRng) * 10 * scale;
            
            if (!level.isWall(x / (10 * scale), y / (10 * scale))) {
                obj.shape.setSize(sf::Vector2f(40, 60));
                obj.shape.setPosition(sf::Vector2f(x, y));
                obj.type = ObjectType::DOOR;
                obj.requiredKeys = 1;
                obj.shape.setFillColor(sf::Color(100, 70, 40));
                obj.shape.setOutlineThickness(2);
                obj.shape.setOutlineColor(sf::Color(60, 40, 20));
                interactiveObjects.push_back(obj);
            }
        }
    }
    
    void createTraps(const LevelData& level) {
        traps.clear();
        
        std::uniform_int_distribution<int> trapDist(10, static_cast<int>(level.mapSize.x - 10));
        std::uniform_int_distribution<int> trapDistY(10, static_cast<int>(level.mapSize.y - 10));
        
        // Create spikes
        for (int i = 0; i < 8; i++) {
            Trap trap;
            int x = trapDist(levelRng) * 10 * scale;
            int y = trapDistY(levelRng) * 10 * scale;
            
            if (!level.isWall(x / (10 * scale), y / (10 * scale))) {
                trap.shape.setSize(sf::Vector2f(40, 15));
                trap.shape.setPosition(sf::Vector2f(x, y));
                trap.type = TrapType::SPIKES;
                trap.damage = 15.f;
                trap.baseColor = sf::Color(150, 150, 150);
                trap.activeColor = sf::Color(255, 50, 50);
                trap.shape.setFillColor(trap.baseColor);
                traps.push_back(trap);
            }
        }
    }
    
    void createCollectibles(const LevelData& level) {
        collectibles.clear();
        
        std::uniform_int_distribution<int> colDist(5, static_cast<int>(level.mapSize.x - 5));
        std::uniform_int_distribution<int> colDistY(5, static_cast<int>(level.mapSize.y - 5));
        
        // Create health potions
        for (int i = 0; i < 5; i++) {
            Collectible col;
            int x = colDist(levelRng) * 10 * scale;
            int y = colDistY(levelRng) * 10 * scale;
            
            if (!level.isWall(x / (10 * scale), y / (10 * scale))) {
                col.shape.setRadius(10);
                col.shape.setPosition(sf::Vector2f(x - 10, y - 10));
                col.type = CollectibleType::HEALTH_POTION;
                col.value = 25.f;
                col.color = sf::Color(255, 50, 50);
                col.shape.setFillColor(col.color);
                collectibles.push_back(col);
            }
        }
        
        // Create gold coins
        for (int i = 0; i < 10; i++) {
            Collectible col;
            int x = colDist(levelRng) * 10 * scale;
            int y = colDistY(levelRng) * 10 * scale;
            
            if (!level.isWall(x / (10 * scale), y / (10 * scale))) {
                col.shape.setRadius(8);
                col.shape.setPosition(sf::Vector2f(x - 8, y - 8));
                col.type = CollectibleType::GOLD_COIN;
                col.value = 10.f;
                col.color = sf::Color(255, 215, 0);
                col.shape.setFillColor(col.color);
                collectibles.push_back(col);
            }
        }
    }
    
    void createCheckpoints(const LevelData& level) {
        checkpoints.clear();
        
        // Create 2-3 checkpoints
        int numCheckpoints = 2 + (levelRng() % 2);
        int stepX = level.mapSize.x / (numCheckpoints + 1);
        
        for (int i = 0; i < numCheckpoints; i++) {
            Checkpoint cp;
            int x = (i + 1) * stepX * 10 * scale;
            int y = (level.mapSize.y / 2) * 10 * scale;
            
            cp.shape.setSize(sf::Vector2f(20, 40));
            cp.shape.setPosition(sf::Vector2f(x, y));
            cp.respawnPosition = sf::Vector2f(x, y);
            cp.shape.setFillColor(sf::Color(0, 255, 0));
            checkpoints.push_back(cp);
        }
    }
    
    void setupBossBar(const LevelData& level) {
        if (level.theme != LevelTheme::BOSS) return;
        
        bossHealthBar.setSize(sf::Vector2f(400, 20));
        bossHealthBar.setPosition(sf::Vector2f(GlobalObjects::settings->resolution.x / 2 - 200, 50));
        bossHealthBar.setFillColor(sf::Color(100, 0, 0));
        
        bossHealthFill.setSize(sf::Vector2f(400, 20));
        bossHealthFill.setPosition(sf::Vector2f(GlobalObjects::settings->resolution.x / 2 - 200, 50));
        bossHealthFill.setFillColor(sf::Color(255, 0, 0));
        
        currentBossPhase = 0;
    }
    
    void setupAmbientEffects(const LevelData& level) {
        // Create ambient overlay
        ambientOverlay.setSize(sf::Vector2f(static_cast<float>(GlobalObjects::settings->resolution.x), static_cast<float>(GlobalObjects::settings->resolution.y)));
        ambientOverlay.setPosition(sf::Vector2f(0, 0));
        ambientOverlay.setFillColor(sf::Color(0, 0, 0, 50));
        
        // Create vignette effect
        vignette.setSize(sf::Vector2f(static_cast<float>(GlobalObjects::settings->resolution.x), static_cast<float>(GlobalObjects::settings->resolution.y)));
        vignette.setPosition(sf::Vector2f(0, 0));
        vignette.setFillColor(sf::Color(0, 0, 0, 0));
    }
    
    void setupMinimap(const LevelData& level) {
        float minimapScale = 0.1f;
        float minimapWidth = level.mapSize.x * 10 * scale * minimapScale;
        float minimapHeight = level.mapSize.y * 10 * scale * minimapScale;
        
        minimap.setSize(sf::Vector2f(minimapWidth, minimapHeight));
        minimap.setPosition(sf::Vector2f(static_cast<float>(GlobalObjects::settings->resolution.x) - minimapWidth - 10, 10));
        minimap.setFillColor(sf::Color(50, 50, 50, 200));
        minimap.setOutlineThickness(1);
        minimap.setOutlineColor(sf::Color(100, 100, 100));
    }
    
    void setupNPCs(const LevelData& level) {
        // Создаём NPC спавнер
        npcSpawner = new NPCSpawner();
        dialogueWindow = new NPCDialogueWindow();
        currentInteractedNPC = nullptr;
        npcInteractionActive = false;
        
        // Загружаем шрифт для диалогов
        isFontLoaded = font.openFromFile(getResourcePath() + "arialmt.ttf");
        if (!isFontLoaded) {
            std::cerr << "Failed to load font for NPC dialogue!" << std::endl;
        }
        
        // Спавним NPC из данных уровня
        for (const auto& npcSpawn : level.npcSpawns) {
            npcSpawner->spawnNPC(npcSpawn.name, npcSpawn.position, npcSpawn.color, 
                                static_cast<NPCTInteractionType>(npcSpawn.interactionType));
            
            // Находим созданного NPC и добавляем диалоги/квесты
            NPC* npc = npcSpawner->findNPCByName(npcSpawn.name);
            if (!npc) continue;
            
            // Добавляем диалоги в зависимости от типа NPC
            switch (static_cast<NPCTInteractionType>(npcSpawn.interactionType)) {
                case NPCTInteractionType::TALK: {
                    // NPC-советник с общим диалогом
                    npc->addDialogueLine(npcSpawn.name, "Приветствую, путник! Этот лес полон опасностей.", 3.5f);
                    npc->addDialogueLine(npcSpawn.name, "Будь осторожен с тёмными существами, которые бродят здесь.", 3.0f);
                    npc->addDialogueLine(npcSpawn.name, "Если тебе нужна помощь, ищи зелёный свет - это знак моего благословения.", 4.0f);
                    
                    // Даем квест
                    npc->addQuest("quest_1_" + npcSpawn.name, "Очистка леса", "Убей 5 врагов в этом лесу", 5, 50, 100);
                    npc->giveQuest("quest_1_" + npcSpawn.name);
                    break;
                }
                case NPCTInteractionType::QUEST: {
                    // NPC-квестодатель
                    npc->addDialogueLine(npcSpawn.name, "Мне нужна твоя помощь! Темные существа угрожают нашему поселению.", 3.5f);
                    npc->addDialogueLine(npcSpawn.name, "Убей нескольких из них, и я награжу тебя.", 3.0f);
                    
                    npc->addQuest("quest_2_" + npcSpawn.name, "Защита границы", "Защити границу от врагов", 8, 100, 200);
                    npc->giveQuest("quest_2_" + npcSpawn.name);
                    break;
                }
                case NPCTInteractionType::REWARD: {
                    // NPC с наградой
                    npc->addDialogueLine(npcSpawn.name, "Ты выглядишь как настоящий герой! Вот награда за твои подвиги.", 3.5f);
                    npc->addDialogueLine(npcSpawn.name, "Продолжай в том же духе, и твое имя станет легендой.", 3.0f);
                    break;
                }
                case NPCTInteractionType::SHOP: {
                    // Торговец (заглушка)
                    npc->addDialogueLine(npcSpawn.name, "Добро пожаловать в мою лавку! Но сейчас я не могу торговать.", 3.5f);
                    npc->addDialogueLine(npcSpawn.name, "Возвращайся позже, когда я пополню запасы.", 3.0f);
                    break;
                }
            }
        }
        
        // UI для подсказки взаимодействия
        interactionPromptBackground.setSize(sf::Vector2f(200, 40));
        interactionPromptBackground.setPosition(sf::Vector2f(0, 0));
        interactionPromptBackground.setFillColor(sf::Color(0, 0, 0, 180));
        interactionPromptBackground.setOutlineThickness(2);
        interactionPromptBackground.setOutlineColor(sf::Color(200, 200, 200));
        
        interactionPromptText = "Press F to talk";
    }
    
    void startLevelTransition() {
        // Create fade-in transition
        LevelTransition* fadeIn = new LevelTransition(
            LevelTransition::Type::FADE_IN, 0.8f
        );
        fadeIn->start();
        transitions.push_back(fadeIn);
    }
    
    void loadLevel() {
        // Ensure levels are initialized
        const auto& allLevels = LevelManager::getAllLevels();
        
        // Ensure current level is set
        if (!LevelManager::getCurrentLevel()->id) {
            std::cerr << "ERROR: No current level set!" << std::endl;
            return;
        }
        auto level = LevelManager::getCurrentLevel();
        
        // Clear old objects
        GlobalObjects::objects.clear();
        interactiveObjects.clear();
        traps.clear();
        collectibles.clear();
        checkpoints.clear();
        particles.clear();
        decorations.clear();
        
        // Build map
        for (int i = 0; i < static_cast<int>(level->mapData.size()); i++)
        {
            if (level->mapData[i] == 1)
            {
                int x = (i % level->mapSize.x) * 10 * scale;
                int y = (i / level->mapSize.x) * 10 * scale;
                ObjectController::wall(x, y, 1, false, GlobalObjects::objects);
            }
        }
        
        // Spawn player at level position
        player.x = level->playerSpawn.x;
        player.y = level->playerSpawn.y;
        playerRespawnPosition = level->playerSpawn;
        if (player.sprite) {
            player.sprite->setPosition({player.x, player.y});
        }
        
        // Level-specific background
        createLevelBackground(*level);
        
        // Load enemy texture
        if (!enemyTexture.loadFromFile(getResourcePath() + "02_run/run_1.png"))
        {
            std::cerr << "Failed to load enemy texture!" << std::endl;
        }
        
        // Setup spawner with level settings
        spawner = new EnemySpawner(enemyTexture);
        spawner->setSpawnRate(level->spawnRate);
        spawner->setMaxEnemies(level->maxEnemies);
        
        // Setup loot generation on enemy death
        spawner->onEnemyDeath = [this](const sf::Vector2f& pos, EnemyType type) {
            if (GlobalObjects::lootManager) {
                GlobalObjects::lootManager->generateLoot(pos, type);
            }
            
            // Обновляем квесты NPC
            if (npcSpawner) {
                for (auto& npc : npcSpawner->getNPCs()) {
                    if (npc->getActiveQuest()) {
                        npc->updateQuestKills(npc->getActiveQuest()->questId, 1);
                    }
                }
            }
        };
        
        // Spawn enemies at predefined points
        spawnEnemiesAtPoints(*level);
        
        // Setup camera for level world size
        float worldWidth = level->mapSize.x * 10 * scale;
        float worldHeight = level->mapSize.y * 10 * scale;
        GlobalObjects::camera->setSoftBounds(sf::FloatRect({0.f, 0.f}, {worldWidth, worldHeight}));
        
        // Create themed decorations
        createDecorations(*level);
        
        // Create interactive objects
        createInteractiveObjects(*level);
        
        // Create traps
        createTraps(*level);
        
        // Create collectibles
        createCollectibles(*level);
        
        // Create checkpoints
        createCheckpoints(*level);
        
        // Setup HUD with progress bar
        setupHUD(*level);
        
        // Setup boss health bar if boss level
        setupBossBar(*level);
        
        // Setup ambient effects
        setupAmbientEffects(*level);
        
        // Setup minimap
        setupMinimap(*level);
        
        // Setup NPCs
        setupNPCs(*level);
        
        // Initialize RNG
        levelRng = std::mt19937(42 + level->id);
        
        // Start fade-in transition
        startLevelTransition();
        
      //  std::cout << "Level " << level.id << " loaded: " << level.name << std::endl;
     //   std::cout << "  Player spawn: (" << level.playerSpawn.x << ", " << level.playerSpawn.y << ")" << std::endl;
      //  std::cout << "  Predefined spawns: " << level.enemySpawns.size() << std::endl;
      //  std::cout << "  Required kills: " << level.requiredKills << std::endl;
    }
    
    void createDecorations(const LevelData& level) {
        decorations.clear();
        
        std::mt19937 rng(42 + level.id);
        std::uniform_int_distribution<int> posDist(100, static_cast<int>(level.mapSize.x * 10 * scale - 200));
        std::uniform_int_distribution<int> sizeDist(15, 40);
        
        int numDecorations = 40 + (rng() % 30);
        
        for (int i = 0; i < numDecorations; i++) {
            Decoration deco;
            int x = posDist(rng);
            int y = posDist(rng);
            
            // Don't place decorations on walls or player spawn
            int gridX = x / (10 * scale);
            int gridY = y / (10 * scale);
            if (level.isWall(gridX, gridY)) continue;
            
            float distToSpawn = std::sqrt(std::pow(x - level.playerSpawn.x, 2) + std::pow(y - level.playerSpawn.y, 2));
            if (distToSpawn < 150) continue;
            
            switch (level.theme) {
                case LevelTheme::FOREST:
                    deco.shape.setSize(sf::Vector2f(sizeDist(rng), sizeDist(rng) * 2));
                    deco.shape.setFillColor(sf::Color(25 + rng() % 20, 60 + rng() % 30, 25 + rng() % 15));
                    deco.shape.setOrigin(sf::Vector2f(sizeDist(rng) / 2, sizeDist(rng) * 2));
                    // Trees and bushes
                    if (rng() % 3 == 0) {
                        // Bush
                        deco.shape.setSize(sf::Vector2f(25, 15));
                        deco.shape.setOrigin(sf::Vector2f(12, 15));
                    }
                    break;
                    
                case LevelTheme::CAVE:
                    deco.shape.setSize(sf::Vector2f(sizeDist(rng), sizeDist(rng) * 2));
                    deco.shape.setFillColor(sf::Color(45 + rng() % 20, 35 + rng() % 15, 55 + rng() % 20));
                    deco.shape.setOrigin(sf::Vector2f(sizeDist(rng) / 2, 0));
                    // Stalactites/stalagmites
                    if (rng() % 4 == 0) {
                        deco.shape.setSize(sf::Vector2f(10, 40));
                        deco.shape.setOrigin(sf::Vector2f(5, 0));
                    }
                    break;
                    
                case LevelTheme::DESERT:
                    deco.shape.setSize(sf::Vector2f(sizeDist(rng), sizeDist(rng)));
                    deco.shape.setFillColor(sf::Color(140 + rng() % 30, 110 + rng() % 20, 60 + rng() % 20));
                    deco.shape.setOrigin(sf::Vector2f(sizeDist(rng) / 2, sizeDist(rng) / 2));
                    // Rocks
                    if (rng() % 2 == 0) {
                        deco.shape.setSize(sf::Vector2f(20, 12));
                        deco.shape.setOrigin(sf::Vector2f(10, 12));
                    }
                    break;
                    
                case LevelTheme::CASTLE:
                    deco.shape.setSize(sf::Vector2f(sizeDist(rng), sizeDist(rng) * 2));
                    deco.shape.setFillColor(sf::Color(60 + rng() % 20, 40 + rng() % 15, 50 + rng() % 15));
                    deco.shape.setOrigin(sf::Vector2f(sizeDist(rng) / 2, sizeDist(rng) * 2));
                    // Pillars
                    if (rng() % 5 == 0) {
                        deco.shape.setSize(sf::Vector2f(15, 80));
                        deco.shape.setOrigin(sf::Vector2f(7, 80));
                    }
                    break;
                    
                case LevelTheme::BOSS:
                    deco.shape.setSize(sf::Vector2f(sizeDist(rng), sizeDist(rng)));
                    deco.shape.setFillColor(sf::Color(70 + rng() % 20, 15 + rng() % 10, 15 + rng() % 10));
                    deco.shape.setOrigin(sf::Vector2f(sizeDist(rng) / 2, sizeDist(rng) / 2));
                    // Dark crystals
                    if (rng() % 3 == 0) {
                        deco.shape.setSize(sf::Vector2f(12, 35));
                        deco.shape.setOrigin(sf::Vector2f(6, 35));
                    }
                    break;
            }
            
            deco.shape.setPosition(sf::Vector2f(x, y));
            deco.position = sf::Vector2f(x, y);
            decorations.push_back(deco);
        }
    }
    
    void setupHUD(const LevelData& level) {
        hudBackground.setSize(sf::Vector2f(350, 80));
        hudBackground.setPosition(sf::Vector2f(10, 10));
        hudBackground.setFillColor(sf::Color(0, 0, 0, 150));
        
        // Progress bar
        progressBar.setSize(sf::Vector2f(200, 12));
        progressBar.setPosition(sf::Vector2f(20, 65));
        progressBar.setFillColor(sf::Color(50, 50, 50));
        progressBar.setOutlineThickness(1);
        progressBar.setOutlineColor(sf::Color(100, 100, 100));
        
        progressFill.setSize(sf::Vector2f(0, 12));
        progressFill.setPosition(sf::Vector2f(20, 65));
        progressFill.setFillColor(level.accentColor);
    }
    
    void checkLevelComplete() {
        if (levelComplete) return;
        
        auto level = LevelManager::getCurrentLevel();
     //   std::cout << level->id << std::endl;
     //   std::cout << level->requiredKills << std::endl;
        if (enemiesKilled >= level->requiredKills) {
            levelComplete = true;
            startLevelComplete();
        }
    }
    
    void startLevelComplete() {
        float totalTime = gameClock.getElapsedTime().asSeconds();
        
        std::cout << "Level complete! Kills: " << enemiesKilled 
                  << ", Health: " << player.health
                  << ", Time: " << totalTime << "s" << std::endl;
        
        // Don't push level complete screen to avoid crash
        // Just remove the game screen and go to level select
        auto currentLevel = LevelManager::getCurrentLevel();
        
        GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::GAME));
        GlobalObjects::screenManager->pushScreen(new LevelCompleteScreen(currentLevel->name, enemiesKilled, player.health, totalTime));
     
        /*   std::cout << "Skipping LevelCompleteScreen to avoid crash" << std::endl;
        if (GlobalObjects::screenManager) {
            GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::GAME));
            const auto& allLevels = LevelManager::getAllLevels();
            for (const auto& level : allLevels) {
                if (level.id == LevelManager::getCurrentLevelId() + 1) {
                    LevelManager::setCurrentLevel(&const_cast<LevelData&>(level));
                    break;
                }
            }
            GlobalObjects::screenManager->pushScreen(createGameScreen());
           
        }*/
    }
    
    void updateHUD() {
        // HUD text is drawn locally in draw()
    }

public:
    GameScreen()
    {
        screenType = 2;
        id = static_cast<int>(ScreenId::GAME);
        levelComplete = false;
        enemiesKilled = 0;
        
        loadLevel();
        clock.start();
        gameClock.start();
    }
    
    ~GameScreen() override
    {
        delete spawner;
        delete background;
        for (auto *transition : transitions) {
            delete transition;
        }
        transitions.clear();
        
        delete npcSpawner;
        delete dialogueWindow;
    }

    void handleInput(const sf::Event &event, sf::RenderWindow &window) override
    {
        if (levelComplete) return;
        
        if (GlobalObjects::screenManager->findScreenById(static_cast<int>(ScreenId::MAIN_MENU)) != nullptr || 
            GlobalObjects::screenManager->findScreenById(static_cast<int>(ScreenId::CUTSCENE)) != nullptr)
        {
            return;
        }
        if (!player.sprite) return;
        
        if (event.is<sf::Event::Closed>())
        {
            window.close();
        }
        else if (event.is<sf::Event::KeyReleased>())
        {
            const auto *keyReleased = event.getIf<sf::Event::KeyReleased>();
            if (keyReleased && player.getMotion() >= 2 && player.getMotion() <= 5)
            {
                if (keyReleased->scancode == sf::Keyboard::Scancode::D && player.velocity.x > 0)
                    player.velocity.x = 0.f;
                if (keyReleased->scancode == sf::Keyboard::Scancode::A && player.velocity.x < 0)
                    player.velocity.x = 0.f;
                if (keyReleased->scancode == sf::Keyboard::Scancode::W && player.velocity.y < 0)
                    player.velocity.y = 0.f;
                if (keyReleased->scancode == sf::Keyboard::Scancode::S && player.velocity.y > 0)
                    player.velocity.y = 0.f;
                if(player.velocity.x > 0)
                {
                    player.setMotion(2);
                }
                else if(player.velocity.x < 0)
                {
                    player.setMotion(3);
                }
                else if(player.velocity.y < 0)
                {
                    player.setMotion(4);
                }
                else if(player.velocity.y > 0)
                {
                    player.setMotion(5);
                }
            }
        }
        else if (event.is<sf::Event::KeyPressed>())
        {
            const auto *keyPressed = event.getIf<sf::Event::KeyPressed>();
            if (!keyPressed) return;

            if (keyPressed->scancode == sf::Keyboard::Scancode::Space)
            {
                if (GlobalObjects::camera) GlobalObjects::camera->shake(8.f, 0.15f);
            }
            
            // Взаимодействие с NPC
            if (keyPressed->scancode == sf::Keyboard::Scancode::F)
            {
                if (npcSpawner && dialogueWindow && !npcInteractionActive && currentInteractedNPC && isFontLoaded && GlobalObjects::settings)
                {
                    if (!currentInteractedNPC->getDialogueLines().empty())
                    {
                        currentInteractedNPC->openDialogue();
                        dialogueWindow->open(
                            currentInteractedNPC->getCurrentDialogueLine().speaker,
                            currentInteractedNPC->getCurrentDialogueLine().text,
                            font, GlobalObjects::settings->resolution
                        );
                        npcInteractionActive = true;
                        std::cout << "[NPC] Started dialogue with: " << currentInteractedNPC->getName() << std::endl;
                    }
                    else
                    {
                        std::cout << "[NPC] No dialogue for NPC: " << currentInteractedNPC->getName() << std::endl;
                    }
                }
                else
                {
                    std::cout << "[NPC] Cannot interact: npcSpawner=" << (npcSpawner ? "OK" : "NULL") 
                              << " dialogueWindow=" << (dialogueWindow ? "OK" : "NULL")
                              << " npcInteractionActive=" << npcInteractionActive
                              << " currentInteractedNPC=" << (currentInteractedNPC ? "OK" : "NULL")
                              << " isFontLoaded=" << isFontLoaded
                              << " settings=" << (GlobalObjects::settings ? "OK" : "NULL") << std::endl;
                }
            }
            if (keyPressed->scancode == sf::Keyboard::Scancode::E)
            {
                if (GlobalObjects::camera) GlobalObjects::camera->setZoom(1.3f, 0.5f);
            }
            if (keyPressed->scancode == sf::Keyboard::Scancode::Q)
            {
                if (GlobalObjects::camera) GlobalObjects::camera->setZoom(1.f, 0.5f);
            }

            if (keyPressed->scancode == sf::Keyboard::Scancode::B && player.getMotion() != 1)
            {
                clock.restart();
                player.setMotion(1);
            }

            if (keyPressed->scancode == sf::Keyboard::Scancode::D)
            {
                player.setMotion(2);
            }

            if (keyPressed->scancode == sf::Keyboard::Scancode::A)
            {
                player.setMotion(3);
            }

            if (keyPressed->scancode == sf::Keyboard::Scancode::W)
            {
                player.setMotion(4);
            }

            if (keyPressed->scancode == sf::Keyboard::Scancode::S)
            {
                player.setMotion(5);
            }

            if (keyPressed->scancode == sf::Keyboard::Scancode::Z)
            {
                player.setMotion(0);
            }

            if (keyPressed->scancode == sf::Keyboard::Scancode::I)
            {
                // Toggle inventory
                std::cout << "Inventory key pressed!" << std::endl;
                InventoryScreen* invScreen = dynamic_cast<InventoryScreen*>(
                    GlobalObjects::screenManager->findScreenById(static_cast<int>(ScreenId::INVENTORY)));
                if (invScreen) {
                    std::cout << "InventoryScreen found, isActive: " << invScreen->isActive() << std::endl;
                    if (invScreen->isActive()) {
                        invScreen->close();
                    } else {
                        invScreen->open(*GlobalObjects::inventoryManager, GlobalObjects::settings->resolution);
                    }
                } else {
                    std::cout << "InventoryScreen NOT found!" << std::endl;
                }
            }
            
            // Закрытие диалога с NPC
            if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
            {
                if (npcInteractionActive && dialogueWindow && dialogueWindow->isOpen()) {
                    dialogueWindow->close();
                    if (currentInteractedNPC) {
                        currentInteractedNPC->closeDialogue();
                    }
                    npcInteractionActive = false;
                    std::cout << "[NPC] Dialogue closed by ESC" << std::endl;
                }
            }
            
            // Продолжение диалога с NPC
            if (keyPressed->scancode == sf::Keyboard::Scancode::F)
            {
                if (npcInteractionActive && dialogueWindow && dialogueWindow->isOpen() && dialogueWindow->isComplete() && currentInteractedNPC && GlobalObjects::settings) {
                    currentInteractedNPC->advanceDialogue();
                    if (!currentInteractedNPC->isDialogueOpen()) {
                        dialogueWindow->close();
                        npcInteractionActive = false;
                        std::cout << "[NPC] Dialogue finished" << std::endl;
                    } else {
                        dialogueWindow->open(
                            currentInteractedNPC->getCurrentDialogueLine().speaker,
                            currentInteractedNPC->getCurrentDialogueLine().text,
                            font, GlobalObjects::settings->resolution
                        );
                        std::cout << "[NPC] Continued dialogue" << std::endl;
                    }
                }
            }


        }
    }

    void update(sf::Time deltaTime) override
    {
        if (levelComplete) return;
        
        if (GlobalObjects::screenManager->findScreenById(static_cast<int>(ScreenId::MAIN_MENU)) != nullptr || 
            GlobalObjects::screenManager->findScreenById(static_cast<int>(ScreenId::CUTSCENE)) != nullptr)
        {
            return;
        }
        if (GlobalObjects::screenManager->findScreenById(this->id) != nullptr)
        {
            float dt = deltaTime.asSeconds();
            
            // Update camera with real deltaTime
            if (player.sprite) {
                GlobalObjects::camera->update(dt, player.sprite->getPosition(), player.velocity);
            }
            
            if (spawner && player.sprite) {
                spawner->update(dt, *player.sprite);
            }
            
            // Update transitions
            for (auto& transition : transitions) {
                transition->update(dt);
            }
            
            // Update loot manager
            if (GlobalObjects::lootManager && player.sprite) {
                GlobalObjects::lootManager->update(dt, player.sprite->getPosition());
            }
            
            // Update NPCs
            if (npcSpawner && player.sprite) {
                npcSpawner->update(dt, *player.sprite);
                
                // Проверяем взаимодействие
                if (!npcInteractionActive) {
                    currentInteractedNPC = npcSpawner->getNearestInteractableNPC(*player.sprite);
                } else {
                    // Во время диалога остаемся с тем же NPC
                    currentInteractedNPC = npcSpawner->getNearestInteractableNPC(*player.sprite);
                }
            }
            
            // Обновляем диалоговое окно
            if (dialogueWindow && dialogueWindow->isOpen()) {
                dialogueWindow->update(dt);
                
                // Обработка продолжения диалога по F
                if (dialogueWindow->isComplete()) {
                    // Окно подсказки будет показывать "Press F to continue"
                }
            }
            
            // Check level complete
            checkLevelComplete();
            updateHUD();
        }
    }

    void draw(sf::RenderWindow &window) override
    {
        if (!GlobalObjects::camera) {
            return;
        }
        if (GlobalObjects::screenManager->findScreenById(static_cast<int>(ScreenId::MAIN_MENU)) != nullptr)
        {
            return;
        }
        
        // Don't draw game level when inventory is open - inventory should be on top
        InventoryScreen* invScreen = dynamic_cast<InventoryScreen*>(
            GlobalObjects::screenManager->findScreenById(static_cast<int>(ScreenId::INVENTORY)));
        if (invScreen && invScreen->isActive()) {
            return;
        }
        
        // Set view (camera is already updated in update())
        GlobalObjects::camera->setView(window);
        
        // Draw background
        if (background) {
            window.draw(*background);
        }
        
        // Draw decorations
        for (const auto& deco : decorations) {
            window.draw(deco.shape);
        }
        
        // Draw walls
        for (int i = 0; i < static_cast<int>(GlobalObjects::objects.size()); i++)
        {
            auto obj = GlobalObjects::objects[i].drawObject();
            obj.setFillColor(LevelManager::getCurrentLevel()->wallColor);
            window.draw(obj);
        }
        
        // Draw spawner enemies
        if (spawner && player.sprite) {
            spawner->draw(window);

            // Check collisions and handle damage
            for (auto &enemy : spawner->getEnemies())
            {
                if (sf::FloatRect(enemy->getPosition(), {enemy->xPadding * 1.f, enemy->yPadding * 1.f})
                    .findIntersection(sf::FloatRect({
                        player.sprite->getPosition().x + player.direction * (player.xPadding / (player.direction > 0 ? 1 : 2)), 
                        player.sprite->getPosition().y
                    }, {1.f, player.yPadding / 2.f})))
                {
                    if (player.isAttack)
                    {
                        enemy->takeDamage(10);
                        if (!enemy->isAlive()) {
                            enemiesKilled++;
                        }
                    }
                }
            }
        }

        if (player.sprite) {
            player.draw(clock, window);
        }
        
        // Draw NPCs
        if (npcSpawner) {
            npcSpawner->draw(window, clock);
        }
        
        // UI взаимодействия с NPC
        if (npcSpawner && player.sprite && !npcInteractionActive) {
            if (currentInteractedNPC && currentInteractedNPC->getIsInteractable()) {
                // Показываем подсказку взаимодействия
                sf::Vector2f playerPos = player.sprite->getPosition();
                interactionPromptBackground.setPosition(sf::Vector2f(playerPos.x - 100, playerPos.y - 70));
                
                // Создаем текст локально (SFML 3 требует font для Text)
                if (isFontLoaded) {
                    sf::Text promptText(font, toSFString(interactionPromptText), 18);
                    promptText.setFillColor(sf::Color::White);
                    promptText.setPosition(sf::Vector2f(playerPos.x - 75, playerPos.y - 65));
                    
                    window.draw(interactionPromptBackground);
                    window.draw(promptText);
                }
            }
        }
        
        // Draw HUD
        window.draw(hudBackground);
        
        // Draw transitions
        for (auto& transition : transitions) {
            transition->draw(window);
        }
        
        // Draw loot
        if (GlobalObjects::lootManager) {
            GlobalObjects::lootManager->draw(window);
        }
        
        // Draw NPC dialogue window
        if (dialogueWindow && dialogueWindow->isOpen()) {
            dialogueWindow->draw(window);
        }
        
        // Restore default view so other screens don't use camera view
      //  window.setView(window.getDefaultView());
    }

    void onEnter() override
    {
        std::cout << "Entering game screen" << std::endl;
    }

    void onEntered() override
    {
        // Don't automatically show loot or sound screens
        // They should be shown only when needed (e.g., when loot is generated)
        GlobalObjects::screenManager->pushScreen(new SoundScreen);
        std::cout << "Entered game screen" << std::endl;
    }

    void onExit() override
    {
        GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::SOUND));
        // Don't remove LOOT screen - it's managed by LootManager
        std::cout << "Exiting game screen" << std::endl;
    }
};
