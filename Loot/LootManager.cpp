#include "LootManager.h"
#include "../utils/utils.h"
#include <random>
#include <iostream>
#include "../GlobalObjects.h"
#include "LootSelectionScreen.h"
#include "InventoryScreen.h"
#include "../consts.h"
#include <cmath>

void LootManager::generateLoot(const sf::Vector2f &position, EnemyType enemyType)
{
    // Создаем выпадающий лут
    LootDrop drop(position);
    currentPos = position;
    drop.items = generateLootForEnemy(enemyType);

    if (!drop.items.empty())
    {
        lootDrops.push_back(drop);
        std::cout << "Loot generated at position (" << position.x << ", " << position.y << ") with " << drop.items.size() << " items" << std::endl;
        
        // Показываем окно выбора лута
        showLootSelection(drop);
    }
}

std::vector<LootItem> LootManager::generateLootForEnemy(EnemyType type)
{
    std::vector<LootItem> items;
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dis(1, 100);

    int roll = dis(gen);

    switch (type)
    {
    case EnemyType::BASIC:
        if (roll < 30) // 30% шанс выпадения
        {
            items.push_back(LootItem(LootType::HEALTH_POTION, "Health Potion", "Восстанавливает 50 очков здоровья. Используйте клавишу U в инвентаре.", 50, sf::Color(50, 205, 50)));
        }
        if (roll < 50)
        {
            items.push_back(LootItem(LootType::GOLD, "Gold Coins", "10 золотых монет. Валюта для будущих покупок.", 10, sf::Color(255, 215, 0)));
        }
        break;

    case EnemyType::FAST:
        if (roll < 40)
        {
            items.push_back(LootItem(LootType::MANA_POTION, "Mana Potion", "Восстанавливает 30 очков маны. Нужно для магических способностей.", 30, sf::Color(30, 144, 255)));
        }
        if (roll < 60)
        {
            items.push_back(LootItem(LootType::WEAPON, "Quick Dagger", "Наносит 5 единиц урона. Повышает скорость атаки.", 5, sf::Color(0, 255, 255)));
        }
        break;

    case EnemyType::TANK:
        if (roll < 50)
        {
            items.push_back(LootItem(LootType::ARMOR, "Heavy Shield", "Блокирует 10 единиц урона. Увеличивает защиту.", 10, sf::Color(139, 69, 19)));
        }
        if (roll < 70)
        {
            items.push_back(LootItem(LootType::HEALTH_POTION, "Large Health Potion", "Восстанавливает 150 очков здоровья. Большое целебное зелье.", 150, sf::Color(34, 139, 34)));
        }
        break;

    case EnemyType::RANGED:
        if (roll < 35)
        {
            items.push_back(LootItem(LootType::WEAPON, "Crossbow", "Наносит 8 единиц урона на расстоянии. Мощное оружие лучника.", 8, sf::Color(255, 140, 0)));
        }
        if (roll < 55)
        {
            items.push_back(LootItem(LootType::EXPERIENCE, "Experience Orb", "Дает 50 очков опыта. Повышает уровень персонажа.", 50, sf::Color(255, 255, 0)));
        }
        break;
    }

    // Базовый шанс на любой предмет
    if (items.empty() && dis(gen) < 20)
    {
        items.push_back(LootItem(LootType::GOLD, "Gold Coins", "5 золотых монет. Валюта для будущих покупок.", 5, sf::Color(255, 215, 0)));
    }

    return items;
}

void LootManager::update(float deltaTime, const sf::Vector2f &playerPos)
{
    for (auto &drop : lootDrops)
    {
        if (drop.isCollected)
            continue;

        drop.timer -= deltaTime;

        // Проверяем, не подобрал ли игрок лут
        float distance = std::sqrt(
            std::pow(drop.position.x - playerPos.x, 2) +
            std::pow(drop.position.y - playerPos.y, 2));

        if (distance < 80.0f && !drop.items.empty())
        {
            // Добавляем предметы в инвентарь автоматически
            for (const auto& item : drop.items) {
                if (GlobalObjects::inventoryManager) {
                    GlobalObjects::inventoryManager->addItem(item);
                }
            }
            
            std::cout << "Loot collected! " << drop.items.size() << " items added to inventory" << std::endl;
            
            // Отмечаем дроп как собранный
            drop.isCollected = true;
            return;
        }
    }

    // Удаляем старые дропы
    lootDrops.erase(
        std::remove_if(lootDrops.begin(), lootDrops.end(),
                       [](const LootDrop &drop)
                       { return drop.timer <= 0 || drop.isCollected; }),
        lootDrops.end());
}

void LootManager::showLootSelection(const LootDrop &drop)
{
    // Проверяем, не открыто ли уже окно
    if (GlobalObjects::screenManager) {
        Screen* existing = GlobalObjects::screenManager->findScreenById((int)ScreenId::LOOT);
        if (existing) {
            std::cout << "Loot window already active, skipping" << std::endl;
            return;
        }
    }
    
    // Создаем новое окно лута
    LootSelectionScreen* lootScreen = new LootSelectionScreen();
    lootScreen->show(drop.items, drop.position);
    
    if (GlobalObjects::screenManager) {
        GlobalObjects::screenManager->pushScreen(lootScreen);
        std::cout << "Loot selection screen pushed" << std::endl;
    }
}

void LootManager::draw(sf::RenderWindow &window)
{
    // Рисуем индикаторы лута на земле
    for (const auto &drop : lootDrops)
    {
        if (drop.isCollected)
            continue;

        // Рисуем иконку лута на земле
        sf::CircleShape lootIndicator(8);
        lootIndicator.setFillColor(sf::Color::Yellow);
        lootIndicator.setPosition(drop.position - sf::Vector2f(8, 8));
        window.draw(lootIndicator);

        // Рисуем количество предметов
        if (isFontLoaded)
        {
            sf::Text countText(font);

            countText.setString(std::to_string(drop.items.size()));
            countText.setCharacterSize(16);
            countText.setFillColor(sf::Color::White);
            countText.setPosition(drop.position + sf::Vector2f(12, -10));
            window.draw(countText);

            // Добавляем анимацию парения
            float floatOffset = std::sin(drop.timer * 3.0f) * 3.0f;
            sf::CircleShape glow(12);
            glow.setFillColor(sf::Color(255, 255, 0, 50));
            glow.setPosition(drop.position - sf::Vector2f(12, 12 + floatOffset));
            window.draw(glow);
        }
    }
}

bool LootManager::isLootWindowActive() const
{
    return GlobalObjects::screenManager->findScreenById((int)ScreenId::LOOT) != nullptr;
}

void LootManager::collectLoot(int index)
{
    if (index >= 0 && index < lootDrops.size() && !lootDrops[index].isCollected)
    {
        lootDrops[index].isCollected = true;
        // Применяем эффекты предметов к игроку
        for (const auto &item : lootDrops[index].items)
        {
            switch (item.type)
            {
            case LootType::HEALTH_POTION:
                // health += item.value;
                break;
            case LootType::WEAPON:
                // damage += item.value;
                break;
            case LootType::GOLD:
                // gold += item.value;
                break;
            case LootType::ARMOR:
                // armor += item.value;
                break;
            case LootType::MANA_POTION:
                // mana += item.value;
                break;
            case LootType::EXPERIENCE:
                // exp += item.value;
                break;
            }
        }
    }
}