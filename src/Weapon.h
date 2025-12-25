#pragma once
#include "raylib.h"
#include "raymath.h"
#include "GameEnums.h"
#include "Config.h"

// ============================================================================
// WEAPON SYSTEM
// ============================================================================

struct WeaponStats
{
    float baseDamage;
    float attackSpeed;
    float range;
    int projectileCount; // For multi-shot weapons
    bool isPiercing;

    WeaponStats(float dmg, float speed, float rng)
        : baseDamage(dmg), attackSpeed(speed), range(rng),
          projectileCount(1), isPiercing(false) {}
};

class Weapon
{
public:
    WeaponType type;
    int level;
    float attackTimer;
    WeaponStats stats;

    Weapon(WeaponType t = WeaponType::SWORD);

    void Update(float dt);
    void Upgrade();
    bool CanAttack() const;
    void Attack();
    float GetDamage() const;

    // Extensible: Add special weapon abilities
    // virtual void SpecialAttack() {}
    // virtual bool HasSpecialAbility() { return false; }
};

// ============================================================================
// WEAPON FACTORY - Easy to add new weapons
// ============================================================================

class WeaponFactory
{
public:
    static WeaponStats GetWeaponStats(WeaponType type)
    {
        switch (type)
        {
        case WeaponType::SWORD:
            return WeaponStats(Config::SWORD_DAMAGE, Config::SWORD_SPEED, Config::SWORD_RANGE);
        case WeaponType::BOW:
            return WeaponStats(Config::BOW_DAMAGE, Config::BOW_SPEED, Config::BOW_RANGE);
        case WeaponType::SPEAR:
            return WeaponStats(Config::SPEAR_DAMAGE, Config::SPEAR_SPEED, Config::SPEAR_RANGE);
        // Add new weapons here:
        // case WeaponType::DUAL_BLADES:
        //     return WeaponStats(15.0f, 0.3f, 40.0f);
        default:
            return WeaponStats(Config::SWORD_DAMAGE, Config::SWORD_SPEED, Config::SWORD_RANGE);
        }
    }

    static const char *GetWeaponName(WeaponType type)
    {
        switch (type)
        {
        case WeaponType::SWORD:
            return "Sword";
        case WeaponType::BOW:
            return "Bow";
        case WeaponType::SPEAR:
            return "Spear";
        default:
            return "Unknown";
        }
    }

    static Color GetWeaponColor(WeaponType type)
    {
        switch (type)
        {
        case WeaponType::SWORD:
            return GRAY;
        case WeaponType::BOW:
            return BROWN;
        case WeaponType::SPEAR:
            return DARKGRAY;
        default:
            return WHITE;
        }
    }
};

// Implementation
inline Weapon::Weapon(WeaponType t)
    : type(t), level(1), attackTimer(0), stats(WeaponFactory::GetWeaponStats(t)) {}

inline void Weapon::Update(float dt)
{
    if (attackTimer > 0)
        attackTimer -= dt;
}

inline void Weapon::Upgrade()
{
    level++;
    stats.baseDamage += 5.0f;
    stats.attackSpeed *= 0.95f; // Faster attacks
}

inline bool Weapon::CanAttack() const
{
    return attackTimer <= 0;
}

inline void Weapon::Attack()
{
    attackTimer = stats.attackSpeed;
}

inline float Weapon::GetDamage() const
{
    return stats.baseDamage;
}
