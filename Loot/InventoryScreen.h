#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <functional>
#include "../Menu/Screen.h"
#include "LootSystem.h"
#include "InventoryManager.h"
#include "../utils/utils.h"
#include <iostream>
#include <sstream>

// Forward declaration to avoid circular dependency
class GlobalObjects;

class InventoryScreen : public Screen
{
public:
    InventoryScreen()
    {
        id = static_cast<int>(ScreenId::INVENTORY);
        screenType = 2;
        isWindowActive = false;
        
        isFontLoaded = font.openFromFile(getResourcePath() + "arialmt.ttf");
        if (!isFontLoaded) {
            std::cout << "Failed to load font for InventoryScreen" << std::endl;
        }
        
        titleText = new sf::Text(font, "", 20);
        descriptionText = new sf::Text(font, "", 14);
        controlsText = new sf::Text(font, "", 14);
        actionText = new sf::Text(font, "", 16);
        
        arrowText = new sf::Text(font, ">>>", 16);
        arrowText->setFillColor(sf::Color::Yellow);
        
        selectedItemIndex = -1;
        currentAction = InventoryAction::NONE;
        showFullDescription = false;
        fadeTimer = 0.3f;
        createUI();
    }
    
    ~InventoryScreen() override
    {
        delete titleText;
        delete descriptionText;
        delete controlsText;
        delete actionText;
        delete arrowText;
        for (auto* btn : itemButtons) delete btn;
        for (auto* txt : itemTexts) delete txt;
    }
    
    void open(InventoryManager& inventory, sf::Vector2u resolution) {
        inventoryManager = &inventory;
        windowResolution = resolution;
        isWindowActive = true;
        selectedItemIndex = -1;
        currentAction = InventoryAction::NONE;
        fadeTimer = 0.3f;
        createUI();
        std::cout << "Inventory opened with " << inventory.getItemCount() << " items" << std::endl;
    }
    
    void close() {
        isWindowActive = false;
        selectedItemIndex = -1;
        currentAction = InventoryAction::NONE;
        // НЕ удаляем экран из ScreenManager - оставляем для повторного открытия
    }
    
    bool isActive() const { return isWindowActive; }
    
    void handleInput(const sf::Event& event, sf::RenderWindow& window) override {
        if (!isWindowActive || !inventoryManager) return;
        
        if (event.is<sf::Event::KeyPressed>()) {
            const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
            if (!keyPressed) return;
            
            switch (keyPressed->scancode) {
                case sf::Keyboard::Scancode::Escape:
                    close();
                    break;
                    
                case sf::Keyboard::Scancode::Up:
                    if (selectedItemIndex > 0) {
                        selectedItemIndex--;
                        currentAction = InventoryAction::NONE;
                        updateItemDisplay();
                    }
                    break;
                    
                case sf::Keyboard::Scancode::Down:
                    if (selectedItemIndex < static_cast<int>(inventoryManager->getItems().size()) - 1) {
                        selectedItemIndex++;
                        currentAction = InventoryAction::NONE;
                        updateItemDisplay();
                    }
                    break;
                    
                case sf::Keyboard::Scancode::U:
                    if (selectedItemIndex >= 0) {
                        useSelectedItem();
                    }
                    break;
                    
                case sf::Keyboard::Scancode::D:
                    if (selectedItemIndex >= 0) {
                        dropSelectedItem();
                    }
                    break;
                    
                case sf::Keyboard::Scancode::I:
                    if (selectedItemIndex >= 0) {
                        toggleItemInfo();
                    }
                    break;
                    
                default:
                    break;
            }
        }
    }
    
    void update(sf::Time deltaTime) override {
        if (!isWindowActive) return;
        
        if (fadeTimer > 0) {
            fadeTimer -= deltaTime.asSeconds();
        }
    }
    
    void draw(sf::RenderWindow& window) override {
        if (!isWindowActive) return;
        
        // Restore default view for UI overlay
        window.setView(window.getDefaultView());
        
        // Затемнение фона
        sf::RectangleShape overlay(sf::Vector2f(window.getSize()));
        overlay.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(overlay);
        
        // Фон окна
        window.draw(background);
        
        // Заголовок
        window.draw(*titleText);
        
        // Список предметов
        for (size_t i = 0; i < itemButtons.size() && i < itemTexts.size(); i++) {
            window.draw(*(itemButtons)[i]);
            window.draw(*(itemTexts)[i]);
        }
        
        // Стрелка у выбранного предмета
        if (selectedItemIndex >= 0 && selectedItemIndex < static_cast<int>(itemButtons.size())) {
            arrowText->setPosition((itemButtons)[selectedItemIndex]->getPosition() - sf::Vector2f(25, 5));
            window.draw(*arrowText);
        }
        
        // Описание предмета
        window.draw(*descriptionText);
        
        // Текущее действие
        window.draw(*actionText);
        
        // Управление
        window.draw(*controlsText);
    }
    
    void onEnter() override {
        std::cout << "InventoryScreen entering" << std::endl;
    }
    
    void onEntered() override {
        std::cout << "InventoryScreen entered" << std::endl;
    }
    
    void onExit() override {
        isWindowActive = false;
        selectedItemIndex = -1;
        currentAction = InventoryAction::NONE;
        std::cout << "InventoryScreen exiting" << std::endl;
    }

private:
    InventoryManager* inventoryManager = nullptr;
    ScreenManager* screenManagerPtr = nullptr;
    sf::Vector2u windowResolution = {1920, 1080};
    sf::Font font;
    sf::Text* titleText;
    sf::Text* descriptionText;
    sf::Text* controlsText;
    sf::Text* actionText;
    sf::Text* arrowText;
    sf::RectangleShape background;
    
    std::vector<sf::RectangleShape*> itemButtons;
    std::vector<sf::Text*> itemTexts;
    
    int selectedItemIndex;
    InventoryAction currentAction;
    bool showFullDescription = false;
    float fadeTimer;
    float keyRepeatTimer = 0;
    bool isFontLoaded = false;
    
    void createUI() {
        if (!inventoryManager) return;
        
        // Очистка старых элементов
        for (auto* btn : itemButtons) delete btn;
        for (auto* txt : itemTexts) delete txt;
        itemButtons.clear();
        itemTexts.clear();
        
        // Фон окна
        int itemCount = inventoryManager->getItemCount();
        int windowHeight = 120 + std::min(itemCount, 8) * 40;
        background.setSize(sf::Vector2f(700, windowHeight));
        background.setFillColor(sf::Color(30, 30, 30, 230));
        background.setOutlineThickness(2);
        background.setOutlineColor(sf::Color::White);
        sf::Vector2f bgPos(
            static_cast<float>(windowResolution.x) / 2.0f - 350.0f,
            static_cast<float>(windowResolution.y) / 2.0f - windowHeight / 2.0f
        );
        background.setPosition(bgPos);
        
        // Заголовок
        titleText->setString("=== INVENTORY ===");
        titleText->setCharacterSize(22);
        titleText->setFillColor(sf::Color::White);
        titleText->setPosition(sf::Vector2f(bgPos.x + 20, bgPos.y + 15));
        
        // Управление
        controlsText->setString("UP/DOWN: Select | U: Use/Equip | D: Drop | ESC: Close");
        controlsText->setCharacterSize(14);
        controlsText->setFillColor(sf::Color(220, 220, 220));
        controlsText->setPosition(sf::Vector2f(bgPos.x + 20, bgPos.y + windowHeight - 40));
        
        // Список предметов
        const auto& items = inventoryManager->getItems();
        int startY = static_cast<int>(bgPos.y + 50);
        
        for (int i = 0; i < std::min(itemCount, 8); i++) {
            const InventoryItem& item = items[i];
            
            sf::RectangleShape* button = new sf::RectangleShape(sf::Vector2f(640, 35));
            button->setPosition(sf::Vector2f(bgPos.x + 30, startY + i * 40));
            button->setOutlineThickness(1);
            button->setOutlineColor(sf::Color(100, 100, 100));
            
            if (i == selectedItemIndex) {
                button->setFillColor(sf::Color(200, 200, 200));
            } else {
                // Затемняем цвет предмета для неактивных элементов
                sf::Color c = item.color;
                int factor = 140; // Коэффициент затемнения
                button->setFillColor(sf::Color(
                    c.r * factor / 255,
                    c.g * factor / 255,
                    c.b * factor / 255,
                    255
                ));
            }
            
            sf::Text* text = new sf::Text(font);
            std::string itemStr = item.name;
            if (item.quantity > 1) {
                itemStr += " x" + std::to_string(item.quantity);
            }
            if (item.isEquipped) {
                itemStr += " [E]";
            }
            text->setString(itemStr);
            text->setCharacterSize(15);
            text->setFillColor(i == selectedItemIndex ? sf::Color::Black : sf::Color::White);
            text->setPosition(button->getPosition() + sf::Vector2f(10, 10));
            
            itemButtons.push_back(button);
            itemTexts.push_back(text);
        }
        
        // Описание по умолчанию
        descriptionText->setString("Select an item to view details");
        descriptionText->setCharacterSize(14);
        descriptionText->setFillColor(sf::Color::White);
        descriptionText->setPosition(sf::Vector2f(bgPos.x + 20, static_cast<float>(startY + std::min(itemCount, 8) * 40 + 20)));
        
        // Действие по умолчанию
        actionText->setString("");
        actionText->setCharacterSize(16);
        actionText->setFillColor(sf::Color::Yellow);
        actionText->setPosition(sf::Vector2f(bgPos.x + 20, bgPos.y + windowHeight - 70));
    }
    
    void updateItemDisplay() {
        if (!inventoryManager || selectedItemIndex < 0) return;
        
        const auto& items = inventoryManager->getItems();
        if (selectedItemIndex >= static_cast<int>(items.size())) return;
        
        const InventoryItem& item = items[selectedItemIndex];
        
        // Обновляем выделение
        for (size_t i = 0; i < itemButtons.size(); i++) {
            if (i < itemTexts.size()) {
                if (i == static_cast<size_t>(selectedItemIndex)) {
                    itemButtons[i]->setFillColor(sf::Color(200, 200, 200));
                    itemTexts[i]->setFillColor(sf::Color::Black);
                } else {
                    // Затемняем цвет предмета для неактивных элементов
                    const InventoryItem& invItem = items[i];
                    sf::Color c = invItem.color;
                    int factor = 140;
                    itemButtons[i]->setFillColor(sf::Color(
                        c.r * factor / 255,
                        c.g * factor / 255,
                        c.b * factor / 255,
                        255
                    ));
                    itemTexts[i]->setFillColor(sf::Color::White);
                }
            }
        }
        
        updateDescription(item);
    }
    
    void updateDescription(const InventoryItem& item) {
        std::string desc = "=== " + item.name + " ===\n";
        desc += item.description + "\n\n";
        
        switch (item.type) {
            case LootType::HEALTH_POTION:
                desc += "Type: Consumable\n";
                desc += "Effect: Restores " + std::to_string(static_cast<int>(item.value)) + " HP\n";
                desc += "Press U to use";
                break;
            case LootType::MANA_POTION:
                desc += "Type: Consumable\n";
                desc += "Effect: Restores " + std::to_string(static_cast<int>(item.value)) + " MP\n";
                desc += "Press U to use";
                break;
            case LootType::WEAPON:
                desc += "Type: Weapon\n";
                desc += "Damage: +" + std::to_string(static_cast<int>(item.value)) + "\n";
                desc += "Press U to equip\n";
                if (item.isEquipped) desc += "\n[Equipped]";
                break;
            case LootType::ARMOR:
                desc += "Type: Armor\n";
                desc += "Defense: +" + std::to_string(static_cast<int>(item.value)) + "\n";
                desc += "Press U to equip\n";
                if (item.isEquipped) desc += "\n[Equipped]";
                break;
            case LootType::GOLD:
                desc += "Type: Currency\n";
                desc += "Amount: " + std::to_string(static_cast<int>(item.value)) + " coins";
                break;
            case LootType::EXPERIENCE:
                desc += "Type: Consumable\n";
                desc += "Effect: +" + std::to_string(static_cast<int>(item.value)) + " XP\n";
                desc += "Press U to use";
                break;
            default:
                desc += "No additional info";
                break;
        }
        
        descriptionText->setString(sf::String::fromUtf8(desc.begin(), desc.end()));
        descriptionText->setCharacterSize(14);
        descriptionText->setFillColor(sf::Color::White);
        
        // Рассчитываем позицию описания с учётом многострочности
        int lines = 1;
        for (char c : desc) {
            if (c == '\n') lines++;
        }
        int descHeight = lines * 18;
        descriptionText->setPosition(sf::Vector2f(
            background.getPosition().x + 20, 
            background.getPosition().y + 70 + descHeight
        ));
    }
    
    void useSelectedItem() {
        if (!inventoryManager || selectedItemIndex < 0) return;
        
        const auto& items = inventoryManager->getItems();
        if (selectedItemIndex >= static_cast<int>(items.size())) return;
        
        const InventoryItem& item = items[selectedItemIndex];
        
        // Для расходников - используем
        if (item.type == LootType::HEALTH_POTION || 
            item.type == LootType::MANA_POTION || 
            item.type == LootType::EXPERIENCE) {
            inventoryManager->useItem(item.id);
            actionText->setString("Used: " + item.name);
            std::cout << "Used " << item.name << std::endl;
        }
        // Для оружия/брони - экипируем/снимаем
        else if (item.type == LootType::WEAPON || item.type == LootType::ARMOR) {
            if (item.isEquipped) {
                inventoryManager->unequipItem(item.id);
                actionText->setString("Unequipped: " + item.name);
            } else {
                inventoryManager->useItem(item.id);
                actionText->setString("Equipped: " + item.name);
            }
        }
        // Обновляем UI
        createUI();
    }
    
    void dropSelectedItem() {
        if (!inventoryManager || selectedItemIndex < 0) return;
        
        const auto& items = inventoryManager->getItems();
        if (selectedItemIndex >= static_cast<int>(items.size())) return;
        
        const InventoryItem& item = items[selectedItemIndex];
        
        inventoryManager->dropItem(item.id);
        actionText->setString("Dropped: " + item.name);
        std::cout << "Dropped " << item.name << std::endl;
        
        // Обновляем UI
        createUI();
    }
    
    void toggleItemInfo() {
        if (!inventoryManager || selectedItemIndex < 0) return;
        
        const auto& items = inventoryManager->getItems();
        if (selectedItemIndex >= static_cast<int>(items.size())) return;
        
        const InventoryItem& item = items[selectedItemIndex];
        updateDescription(item);
    }
};
