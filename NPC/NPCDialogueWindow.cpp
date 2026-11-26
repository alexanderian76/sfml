#include "NPCDialogueWindow.h"
#include <iostream>

NPCDialogueWindow::NPCDialogueWindow()
    : textIndex(0), textSpeed(0.02f), isOpen_(false), textAnimationComplete(false),
      speakerText(nullptr), dialogueText(nullptr) {
    
    // Фон диалога
    background.setSize(sf::Vector2f(700, 120));
    background.setPosition(sf::Vector2f(162, 580));
    background.setFillColor(sf::Color(0, 0, 0, 220));
    background.setOutlineThickness(2);
    background.setOutlineColor(sf::Color(150, 150, 150));
    
    // Именное поле
    nameBox.setSize(sf::Vector2f(180, 35));
    nameBox.setPosition(sf::Vector2f(172, 585));
    nameBox.setFillColor(sf::Color(50, 50, 80, 220));
    nameBox.setOutlineThickness(1);
    nameBox.setOutlineColor(sf::Color(100, 100, 100));
    
    // Рамка текста
    textBorder.setSize(sf::Vector2f(680, 70));
    textBorder.setPosition(sf::Vector2f(172, 625));
    textBorder.setFillColor(sf::Color(30, 30, 50, 200));
    
    // Индикатор продолжения
    continueIndicator.setRadius(5);
    continueIndicator.setFillColor(sf::Color(255, 255, 255));
    continueIndicator.setPosition(sf::Vector2f(800, 680));
}

NPCDialogueWindow::~NPCDialogueWindow() {
    if (speakerText) {
        delete speakerText;
        speakerText = nullptr;
    }
    if (dialogueText) {
        delete dialogueText;
        dialogueText = nullptr;
    }
}

void NPCDialogueWindow::open(const std::string& speaker, const std::string& text,
                              const sf::Font& fontRef, sf::Vector2u resolution) {
    std::cout << "[NPC] Opening dialogue for: " << speaker << std::endl;
    
    // Удаляем старые объекты
    if (speakerText) {
        delete speakerText;
        speakerText = nullptr;
    }
    if (dialogueText) {
        delete dialogueText;
        dialogueText = nullptr;
    }
    
    // Проверяем, что текст не пустой
    if (text.empty() || speaker.empty()) {
        std::cerr << "[NPC] ERROR: Empty dialogue text or speaker name!" << std::endl;
        isOpen_ = false;
        return;
    }
    
    // Создаем текстовые объекты с проверкой
    try {
        speakerText = new sf::Text(fontRef, toSFString(speaker), 20);
        speakerText->setFillColor(sf::Color::Yellow);
        
        dialogueText = new sf::Text(fontRef, toSFString(text), 18);
        dialogueText->setFillColor(sf::Color::White);
    } catch (const std::exception& e) {
        std::cerr << "[NPC] ERROR creating sf::Text: " << e.what() << std::endl;
        if (speakerText) {
            delete speakerText;
            speakerText = nullptr;
        }
        if (dialogueText) {
            delete dialogueText;
            dialogueText = nullptr;
        }
        isOpen_ = false;
        return;
    }
    
    fullText = text;
    displayedText.clear();
    textIndex = 0;
    textAnimationComplete = false;
    textTimer.restart();
    isOpen_ = true;
    
    // Позиционирование по центру экрана
    float centerX = (resolution.x - 700) / 2.f;
    background.setPosition(sf::Vector2f(centerX, 580));
    nameBox.setPosition(sf::Vector2f(centerX + 10, 585));
    textBorder.setPosition(sf::Vector2f(centerX + 10, 625));
    speakerText->setPosition(sf::Vector2f(centerX + 20, 590));
    dialogueText->setPosition(sf::Vector2f(centerX + 20, 635));
    
    std::cout << "[NPC] Dialogue opened successfully" << std::endl;
}

void NPCDialogueWindow::close() {
    std::cout << "[NPC] Closing dialogue" << std::endl;
    isOpen_ = false;
    textAnimationComplete = false;
}

void NPCDialogueWindow::update(float deltaTime) {
    if (!isOpen_ || !dialogueText) {
        if (isOpen_ && textAnimationComplete) {
            float pulse = sin(indicatorTimer.getElapsedTime().asSeconds() * 3.f) * 3.f;
            continueIndicator.setPosition(sf::Vector2f(840 + pulse, 680));
        }
        return;
    }
    
    if (textIndex < fullText.length()) {
        if (textTimer.getElapsedTime().asSeconds() >= textSpeed) {
            displayedText += fullText[textIndex];
            textIndex++;
            textTimer.restart();
        }
    } else {
        textAnimationComplete = true;
        indicatorTimer.restart();
    }
    
    dialogueText->setString(toSFString(displayedText));
}

void NPCDialogueWindow::draw(sf::RenderWindow& window) {
    if (!isOpen_ || !speakerText || !dialogueText) return;
    
    window.draw(background);
    window.draw(nameBox);
    window.draw(textBorder);
    window.draw(*speakerText);
    window.draw(*dialogueText);
    
    if (textAnimationComplete) {
        window.draw(continueIndicator);
    }
}

void NPCDialogueWindow::advance() {
    if (!textAnimationComplete) {
        displayedText = fullText;
        textIndex = fullText.length();
        textAnimationComplete = true;
        indicatorTimer.restart();
        if (dialogueText) {
            dialogueText->setString(toSFString(displayedText));
        }
    }
}

bool NPCDialogueWindow::isComplete() const {
    return isOpen_ && textAnimationComplete;
}
