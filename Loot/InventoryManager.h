#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <algorithm>
#include "LootSystem.h"

enum class InventoryAction { NONE, USE, DROP, VIEW };

struct InventoryItem : public LootItem {
    int id;
    int quantity;
    bool isEquipped;
    
    InventoryItem() 
        : LootItem(LootType::GOLD, "", "", 0), id(0), quantity(1), isEquipped(false) {}
    
    InventoryItem(LootType t, const std::string& n, const std::string& desc, float val, sf::Color col, int itemId)
        : LootItem(t, n, desc, val, col), id(itemId), quantity(1), isEquipped(false) {}
};

class InventoryManager {
public:
    InventoryManager() : nextId(1) {}
    
    void addItem(const LootItem& item) {
        // Проверяем, есть ли уже такой предмет в инвентаре
        for (auto& invItem : inventory) {
            if (invItem.type == item.type && invItem.name == item.name) {
                invItem.quantity++;
                return;
            }
        }
        
        InventoryItem newItem(item.type, item.name, item.description, item.value, item.color, nextId++);
        newItem.quantity = 1;
        newItem.isEquipped = false;
        inventory.push_back(newItem);
    }
    
    void removeItem(int itemId) {
        inventory.erase(
            std::remove_if(inventory.begin(), inventory.end(),
                [itemId](const InventoryItem& item) {
                    return item.id == itemId;
                }),
            inventory.end());
    }
    
    void removeItemAtIndex(int index) {
        if (index >= 0 && index < static_cast<int>(inventory.size())) {
            inventory.erase(inventory.begin() + index);
        }
    }
    
    InventoryItem* getItemById(int itemId) {
        for (auto& item : inventory) {
            if (item.id == itemId) {
                return &item;
            }
        }
        return nullptr;
    }
    
    InventoryItem* getItemAtIndex(int index) {
        if (index >= 0 && index < static_cast<int>(inventory.size())) {
            return &inventory[index];
        }
        return nullptr;
    }
    
    void useItem(int itemId) {
        InventoryItem* item = getItemById(itemId);
        if (!item) return;
        
        // Применяем эффект предмета
        switch (item->type) {
            case LootType::HEALTH_POTION:
                std::cout << "Using " << item->name << ": Restores " << item->value << " HP" << std::endl;
                // TODO: Apply health restore to player
                break;
            case LootType::MANA_POTION:
                std::cout << "Using " << item->name << ": Restores " << item->value << " MP" << std::endl;
                // TODO: Apply mana restore to player
                break;
            case LootType::WEAPON:
                std::cout << "Equipping " << item->name << ": Damage +" << item->value << std::endl;
                item->isEquipped = true;
                break;
            case LootType::ARMOR:
                std::cout << "Equipping " << item->name << ": Defense +" << item->value << std::endl;
                item->isEquipped = true;
                break;
            case LootType::GOLD:
                std::cout << "Gold: " << item->value << " coins" << std::endl;
                break;
            case LootType::EXPERIENCE:
                std::cout << "Experience: +" << item->value << " XP" << std::endl;
                break;
            default:
                break;
        }
        
        removeItem(itemId);
    }
    
    void dropItem(int itemId) {
        InventoryItem* item = getItemById(itemId);
        if (item) {
            std::cout << "Dropped " << item->name << std::endl;
            removeItem(itemId);
        }
    }
    
    void unequipItem(int itemId) {
        InventoryItem* item = getItemById(itemId);
        if (item) {
            item->isEquipped = false;
        }
    }
    
    std::vector<InventoryItem>& getItems() { return inventory; }
    const std::vector<InventoryItem>& getItems() const { return inventory; }
    int getItemCount() const { return static_cast<int>(inventory.size()); }
    bool isEmpty() const { return inventory.empty(); }
    
private:
    std::vector<InventoryItem> inventory;
    int nextId;
};
