#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "../utils/utils.h"

// Окно диалога с NPC
class NPCDialogueWindow {
private:
    sf::RectangleShape background;
    sf::RectangleShape nameBox;
    sf::RectangleShape textBorder;
    
    sf::Text* speakerText;
    sf::Text* dialogueText;
    
    sf::Font font;
    bool isFontLoaded;
    
    // Анимация текста
    std::string fullText;
    std::string displayedText;
    size_t textIndex;
    sf::Clock textTimer;
    float textSpeed;
    
    // Индикатор продолжения
    sf::CircleShape continueIndicator;
    sf::Clock indicatorTimer;
    
public:
    NPCDialogueWindow();
    ~NPCDialogueWindow();
    
    // Открытие диалога
    void open(const std::string& speaker, const std::string& text,
              const sf::Font& fontRef, sf::Vector2u resolution);
    
    // Закрытие диалога
    void close();
    
    // Обновление
    void update(float deltaTime);
    
    // Отрисовка
    void draw(sf::RenderWindow& window);
    
    // Прогресс диалога
    void advance();
    bool isComplete() const;
    bool isOpen() const { return isOpen_; }
    
    // Установка скорости текста
    void setTextSpeed(float speed) { textSpeed = speed; }
    
private:
    bool isOpen_;
    bool textAnimationComplete;
};
