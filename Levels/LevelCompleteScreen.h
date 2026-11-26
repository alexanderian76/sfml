#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "../Menu/Screen.h"
#include "../GlobalObjects.h"
#include "../utils/utils.h"
#include "../consts.h"
#include "../Levels/LevelManager.h"

// Factory functions to avoid circular includes
extern Screen* createMainMenuScreen();
extern Screen* createGameScreen();
extern Screen* createLevelSelectScreen();

class LevelCompleteScreen : public Screen {
private:
    sf::Font font;
    bool isFontLoaded = false;
    sf::RectangleShape background;
    sf::Texture backgroundTexture;
    
    std::string currentLevelName;
    int kills = 0;
    int playerHealth = 100;
    float totalTime = 0.f;
    
    sf::Clock clock;
    
    enum class State {
        SHOWING,
        WAITING
    };
    State state = State::SHOWING;
    float stateTimer = 0.f;
    
public:
    LevelCompleteScreen(const std::string& levelName, int killsCount, 
                        int health, float time) {
        screenType = 6;
        id = static_cast<int>(ScreenId::LEVEL_COMPLETE);
        currentLevelName = levelName;
        kills = killsCount;
        playerHealth = health;
        totalTime = time;
        if (!font.openFromFile(getResourcePath() + "arialmt.ttf"))
        {
            // В случае ошибки можно использовать встроенный шрифт
            // или продолжить без него (текст не будет отображаться)
            throw std::runtime_error("Failed to load font");
        }
        isFontLoaded = true;
        
        background.setSize(sf::Vector2f(1200.f, 800.f));
        background.setFillColor(sf::Color(20, 30, 20));
    }
    
    void handleInput(const sf::Event &event, sf::RenderWindow &window) override {
        if (state == State::SHOWING) {
            stateTimer += clock.restart().asSeconds();
            if (stateTimer >= 2.0f) {
                state = State::WAITING;
            }
            return;
        }
        
        if (event.is<sf::Event::KeyPressed>()) {
            const auto *keyPressed = event.getIf<sf::Event::KeyPressed>();
            
            if (keyPressed->code == sf::Keyboard::Key::Enter || 
                keyPressed->code == sf::Keyboard::Key::Space) {
                completeCurrentLevel();
                return;
            }
            
            if (keyPressed->code == sf::Keyboard::Key::Escape) {
                GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::LEVEL_COMPLETE));
                if (GlobalObjects::screenManager->findScreenById(static_cast<int>(ScreenId::MAIN_MENU)) == nullptr) {
                    GlobalObjects::screenManager->pushScreen(createMainMenuScreen());
                }
                return;
            }
        }
    }
    
    void update(sf::Time deltaTime) override {
    }
    
    void draw(sf::RenderWindow &window) override {
        window.draw(background);
        
        // Overlay
        sf::RectangleShape overlay(sf::Vector2f(800.f, 500.f));
        overlay.setPosition(sf::Vector2f(200.f, 150.f));
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        overlay.setOutlineThickness(3);
        overlay.setOutlineColor(sf::Color::Yellow);
        window.draw(overlay);
        
        if (isFontLoaded) {
            try {
                sf::Text levelTitle(font, toSFString("Уровень пройден!"), 48);
                levelTitle.setFillColor(sf::Color::Yellow);
                levelTitle.setPosition(sf::Vector2f(350.f, 100.f));
                window.draw(levelTitle);
                
                sf::Text stars(font, toSFString("★★★"), 64);
                stars.setFillColor(sf::Color::Yellow);
                stars.setPosition(sf::Vector2f(450.f, 200.f));
                window.draw(stars);
                
                sf::Text killsText(font, toSFString("Убийств: " + std::to_string(kills)), 28);
                killsText.setFillColor(sf::Color::White);
                killsText.setPosition(sf::Vector2f(300.f, 320.f));
                window.draw(killsText);
                
                sf::Text healthText(font, toSFString("Здоровье: " + std::to_string(playerHealth) + "/100"), 28);
                healthText.setFillColor(sf::Color::Green);
                healthText.setPosition(sf::Vector2f(300.f, 380.f));
                window.draw(healthText);
                
                sf::Text timeText(font, toSFString("Время: " + formatTime(totalTime)), 28);
                timeText.setFillColor(sf::Color::White);
                timeText.setPosition(sf::Vector2f(300.f, 440.f));
                window.draw(timeText);
                
                if (state == State::WAITING) {
                    sf::Text nextLevel(font, toSFString("Нажмите Enter для продолжения"), 24);
                    nextLevel.setFillColor(sf::Color(180, 180, 180));
                    nextLevel.setPosition(sf::Vector2f(280.f, 550.f));
                    window.draw(nextLevel);
                }
            } catch (...) {
                std::cerr << "LevelCompleteScreen: Text drawing exception" << std::endl;
            }
        }
    }
    
    void onEnter() override {
        clock.restart();
        state = State::SHOWING;
        stateTimer = 0.f;
    }
    
    void onExit() override {
    }
    
private:
    std::string formatTime(float seconds) {
        int mins = static_cast<int>(seconds) / 60;
        int secs = static_cast<int>(seconds) % 60;
        return std::to_string(mins) + ":" + (secs < 10 ? "0" : "") + std::to_string(secs);
    }
    
    void completeCurrentLevel() {
        int currentId = LevelManager::getCurrentLevelId();
        LevelManager::addCompletedLevel(currentId);
        
        std::cout << "Level " << currentId << " completed!" << std::endl;
        
        GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::LEVEL_COMPLETE));
        GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::GAME));
        
        // Check if there's a next level
        const auto& allLevels = LevelManager::getAllLevels();
        bool hasNext = false;
        for (auto& level : allLevels) {
            if (level->id == currentId + 1) {
                level->isUnlocked = true;
                hasNext = true;
                break;
            }
        }
        
        if (hasNext) {
            // Auto-load next level
            for (const auto& level : allLevels) {
                if (level->id == currentId + 1) {
                    LevelManager::setCurrentLevel(level);
                    break;
                }
            }
            GlobalObjects::screenManager->pushScreen(createGameScreen());
        } else {
            // Go to level select
            GlobalObjects::screenManager->pushScreen(createLevelSelectScreen());
        }
    }
};
