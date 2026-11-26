#pragma once
#include <SFML/Graphics.hpp>
#include <cstdint>
#include <iostream>

class LevelTransition {
public:
    enum class Type {
        FADE_IN,
        FADE_OUT,
        FADE_TOGGLE
    };
    
    LevelTransition(Type type = Type::FADE_OUT, float duration = 1.0f)
        : type(type), duration(duration), elapsedTime(0.f),
          isActive(false), isComplete(false) {
        overlay.setSize(sf::Vector2f(2000.f, 2000.f));
        overlay.setFillColor(sf::Color(0, 0, 0, 255));
    }
    
    void update(float deltaTime) {
        if (!isActive) return;
        
        elapsedTime += deltaTime;
        float progress = std::min(elapsedTime / duration, 1.0f);
        
        if (type == Type::FADE_OUT || type == Type::FADE_TOGGLE) {
            int alpha = static_cast<int>(progress * 255);
            overlay.setFillColor(sf::Color(0, 0, 0, static_cast<std::uint8_t>(alpha)));
            if (progress >= 1.0f) {
                isComplete = true;
                isActive = false;
            }
        } else if (type == Type::FADE_IN) {
            int alpha = static_cast<int>((1.0f - progress) * 255);
            overlay.setFillColor(sf::Color(0, 0, 0, static_cast<std::uint8_t>(alpha)));
            if (progress >= 1.0f) {
                isComplete = true;
                isActive = false;
            }
        }
    }
    
    void draw(sf::RenderWindow& window) {
        if (isActive || (!isComplete && type == Type::FADE_OUT)) {
            // Recalculate overlay to cover the entire visible area in world coordinates
            sf::View currentView = window.getView();
            sf::Vector2f center = currentView.getCenter();
            sf::Vector2f size = currentView.getSize();
            
            // Visible area in world space: center ± size/2
            float halfW = size.x / 2.f;
            float halfH = size.y / 2.f;
            
            overlay.setSize(sf::Vector2f(size.x, size.y));
            overlay.setPosition(sf::Vector2f(center.x - halfW, center.y - halfH));
            
            window.draw(overlay);
        }
    }
    
    void start() {
        elapsedTime = 0.f;
        isActive = true;
        isComplete = false;
    }
    
    bool isFinished() const { return isComplete; }
    bool isActiveTransition() const { return isActive; }
    
    void reset() {
        isActive = false;
        isComplete = false;
        elapsedTime = 0.f;
    }
    
private:
    Type type;
    float duration;
    float elapsedTime;
    bool isActive;
    bool isComplete;
    sf::RectangleShape overlay;
};
