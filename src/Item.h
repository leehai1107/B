#pragma once
#include "raylib.h"
#include "GameEnums.h"
#include "Config.h"

// ============================================================================
// ITEM SYSTEM
// ============================================================================

struct ItemData
{
    ItemType type;
    const char *name;
    Color color;
    float value; // Health restored, duration, etc.

    ItemData(ItemType t, const char *n, Color c, float v)
        : type(t), name(n), color(c), value(v) {}
};

class Item
{
public:
    ItemType type;
    Vector2 position;
    float lifetime;
    bool collected;
    ItemData data;

    Item(ItemType t, Vector2 pos);

    void Update(float dt);
    void Draw() const;
    bool IsExpired() const;
    Rectangle GetBounds() const;
};

// ============================================================================
// ITEM FACTORY - Easy to add new items
// ============================================================================

class ItemFactory
{
public:
    static ItemData GetItemData(ItemType type)
    {
        switch (type)
        {
        case ItemType::HEALTH_POTION:
            return ItemData(type, "Health Potion", Config::Colors::ITEM_HEALTH, 30.0f);
        case ItemType::WEAPON_UPGRADE:
            return ItemData(type, "Weapon Upgrade", Config::Colors::ITEM_WEAPON, 1.0f);
        case ItemType::DAMAGE_BOOST:
            return ItemData(type, "Damage Boost", Config::Colors::ITEM_DAMAGE, Config::DAMAGE_BOOST_DURATION);
        case ItemType::SPEED_BOOST:
            return ItemData(type, "Speed Boost", Config::Colors::ITEM_SPEED, Config::SPEED_BOOST_DURATION);
        // Add new items here:
        // case ItemType::SHIELD:
        //     return ItemData(type, "Shield", BLUE, 5.0f);
        default:
            return ItemData(type, "Unknown", WHITE, 0.0f);
        }
    }

    static Item CreateRandomItem(Vector2 pos)
    {
        // Weighted random item generation
        int roll = rand() % 100;

        if (roll < 40)
        {
            return Item(ItemType::HEALTH_POTION, pos);
        }
        else if (roll < 60)
        {
            return Item(ItemType::DAMAGE_BOOST, pos);
        }
        else if (roll < 80)
        {
            return Item(ItemType::SPEED_BOOST, pos);
        }
        else
        {
            return Item(ItemType::WEAPON_UPGRADE, pos);
        }
    }
};

// Implementation
inline Item::Item(ItemType t, Vector2 pos)
    : type(t), position(pos), lifetime(10.0f), collected(false), data(ItemFactory::GetItemData(t)) {}

inline void Item::Update(float dt)
{
    lifetime -= dt;
    // Add floating animation
    position.y += sinf(GetTime() * 3.0f) * 0.5f;
}

inline void Item::Draw() const
{
    DrawCircleV(position, 12, data.color);
    DrawCircleLines((int)position.x, (int)position.y, 12, WHITE);

    // Draw rotating icon indicator
    float rotation = GetTime() * 90.0f;
    Vector2 iconPos = {position.x, position.y - 20};
    DrawText("!", (int)iconPos.x - 4, (int)iconPos.y - 10, 20, YELLOW);
}

inline bool Item::IsExpired() const
{
    return lifetime <= 0 || collected;
}

inline Rectangle Item::GetBounds() const
{
    return {position.x - 12, position.y - 12, 24, 24};
}
