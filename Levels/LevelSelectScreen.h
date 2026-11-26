#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "../Menu/Screen.h"
#include "../GlobalObjects.h"
#include "../utils/utils.h"
#include "../consts.h"
#include "../Menu/Menu.h"
#include "../Levels/LevelManager.h"

// Factory functions to avoid circular includes
extern Screen* createMainMenuScreen();
extern Screen* createGameScreen();

class LevelSelectScreen : public Screen {
private:
    struct LevelButton {
        sf::RectangleShape background;
        sf::Vector2f position;
        bool isUnlocked;
        int levelId;
        std::string title;
        std::string description;
        std::string status;
        
        bool contains(sf::Vector2f point) const {
            return background.getGlobalBounds().contains(point);
        }
    };
    
    std::vector<LevelButton> buttons;
    int selectedIndex = -1;
    sf::Font font;
    bool isFontLoaded = false;
    sf::Texture backgroundTexture;
    sf::RectangleShape background;
    std::optional<sf::Text> titleLabel;
    
    void loadLevels() {
        const auto& allLevels = LevelManager::getAllLevels();
        buttons.clear();
        
        float startY = 180.f;
        float spacing = 130.f;
        
        for (const auto& levelData : allLevels) {
            LevelButton btn;
            btn.levelId = levelData->id;
            btn.isUnlocked = levelData->isUnlocked;
            btn.position = sf::Vector2f(200.f, startY + buttons.size() * spacing);
            btn.title = sf::String::fromUtf8(levelData->name.begin(), levelData->name.end());
            btn.description =  sf::String::fromUtf8(levelData->description.begin(), levelData->description.end());
            btn.status = btn.isUnlocked ? "► ИГРАТЬ" : "X ЗАКРЫТО";
            
            btn.background.setSize(sf::Vector2f(600.f, 100.f));
            btn.background.setPosition(btn.position);
            btn.background.setFillColor(btn.isUnlocked ? sf::Color(40, 40, 60) : sf::Color(30, 30, 30));
            btn.background.setOutlineThickness(2);
            btn.background.setOutlineColor(btn.isUnlocked ? sf::Color::Yellow : sf::Color(80, 80, 80));
            
            buttons.push_back(btn);
        }
        
        selectedIndex = -1;
    }
    
public:
    LevelSelectScreen() {
        screenType = 5;
        id = static_cast<int>(ScreenId::LEVEL_SELECT);
        
        if (font.openFromFile(getResourcePath() + "arialmt.ttf")) {
            isFontLoaded = true;
        }
        
        if (isFontLoaded) {
            titleLabel = sf::Text(font, toSFString("Выберите уровень"), 36);
            titleLabel->setFillColor(sf::Color::Yellow);
            titleLabel->setPosition(sf::Vector2f(300.f, 80.f));
        }
        
        if (backgroundTexture.loadFromFile(getResourcePath() + "fondo1.png")) {
            background.setSize(sf::Vector2f(GlobalObjects::settings->resolution.x, 
                                            GlobalObjects::settings->resolution.y));
            background.setTexture(&backgroundTexture);
        } else {
            background.setSize(sf::Vector2f(1200.f, 800.f));
            background.setFillColor(sf::Color(30, 30, 40));
        }
        
        loadLevels();
    }
    
    void handleInput(const sf::Event &event, sf::RenderWindow &window) override {
        if (event.is<sf::Event::KeyPressed>()) {
            const auto *keyPressed = event.getIf<sf::Event::KeyPressed>();
            
            if (keyPressed->code == sf::Keyboard::Key::Escape) {
                GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::LEVEL_SELECT));
                if (GlobalObjects::screenManager->findScreenById(static_cast<int>(ScreenId::MAIN_MENU)) == nullptr) {
                    GlobalObjects::screenManager->pushScreen(createMainMenuScreen());
                }
                return;
            }
            
            if (keyPressed->code == sf::Keyboard::Key::Up) {
                if (selectedIndex > 0) {
                    selectedIndex--;
                }
            }
            if (keyPressed->code == sf::Keyboard::Key::Down) {
                if (selectedIndex < static_cast<int>(buttons.size()) - 1) {
                    selectedIndex++;
                }
            }
            if (keyPressed->code == sf::Keyboard::Key::Enter) {
                if (selectedIndex >= 0 && selectedIndex < static_cast<int>(buttons.size())) {
                    if (buttons[selectedIndex].isUnlocked) {
                        startLevel(buttons[selectedIndex].levelId);
                    }
                }
            }
        }
        
        if (event.is<sf::Event::MouseButtonPressed>()) {
            const auto *mousePressed = event.getIf<sf::Event::MouseButtonPressed>();
            if (mousePressed->button == sf::Mouse::Button::Left) {
                sf::Vector2f mousePos(static_cast<float>(mousePressed->position.x),
                                      static_cast<float>(mousePressed->position.y));
                for (size_t i = 0; i < buttons.size(); i++) {
                    if (buttons[i].contains(mousePos)) {
                        selectedIndex = static_cast<int>(i);
                        if (buttons[i].isUnlocked) {
                            startLevel(buttons[i].levelId);
                        }
                        break;
                    }
                }
            }
        }
    }
    
    void update(sf::Time deltaTime) override {
    }
    
    void draw(sf::RenderWindow &window) override {
        window.draw(background);
        if (titleLabel.has_value()) {
            window.draw(titleLabel.value());
        }
        
        for (size_t i = 0; i < buttons.size(); i++) {
            if (i == static_cast<size_t>(selectedIndex)) {
                buttons[i].background.setFillColor(sf::Color(60, 60, 90));
            } else {
                buttons[i].background.setFillColor(
                    buttons[i].isUnlocked ? sf::Color(40, 40, 60) : sf::Color(30, 30, 30)
                );
            }
            window.draw(buttons[i].background);
            
            if (isFontLoaded) {
                sf::Text title(font, sf::String::fromUtf8(buttons[i].title.begin(), buttons[i].title.end()), 24);
                title.setFillColor(buttons[i].isUnlocked ? sf::Color::White : sf::Color(160, 160, 160));
                title.setPosition(buttons[i].position + sf::Vector2f(20.f, 10.f));
                window.draw(title);
                
                sf::Text desc(font, sf::String::fromUtf8(buttons[i].description.begin(), buttons[i].description.end()), 16);
                desc.setFillColor(buttons[i].isUnlocked ? sf::Color(200, 200, 200) : sf::Color(140, 140, 140));
                desc.setPosition(buttons[i].position + sf::Vector2f(20.f, 45.f));
                window.draw(desc);
                
                sf::Text status(font, sf::String::fromUtf8(buttons[i].status.begin(), buttons[i].status.end()), 18);
                status.setFillColor(buttons[i].isUnlocked ? sf::Color::Green : sf::Color(220, 80, 80));
                status.setPosition(buttons[i].position + sf::Vector2f(450.f, 35.f));
                window.draw(status);
            }
        }
        
        // Instructions
        if (isFontLoaded) {
            sf::Text instructions(font, toSFString("↑↓ Навигация  |  Enter - Выбрать  |  Esc - Назад"), 18);
            instructions.setFillColor(sf::Color(200, 200, 200));
            instructions.setPosition(sf::Vector2f(250.f, 750.f));
            window.draw(instructions);
        }
    }
    
    void onEnter() override {
        loadLevels();
    }
    
    void onExit() override {
    }
    
private:
    void startLevel(int levelId) {
         auto allLevels = LevelManager::getAllLevels();
        for ( auto level : allLevels) {
            if (level->id == levelId) {
                LevelManager::setCurrentLevel(level);
                break;
            }
        }
        
        GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::LEVEL_SELECT));
        GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::GAME));
        GlobalObjects::screenManager->pushScreen(createGameScreen());
    }
};
