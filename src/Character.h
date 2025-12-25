#pragma once
#include "raylib.h"
#include "Skill.h"
#include <string>
#include <memory>

// ============================================================================
// CHARACTER BASE CLASS - All characters inherit from this
// ============================================================================

class Character
{
protected:
    std::string name;
    Color color;

    // Base stats
    float baseMaxHealth;
    float baseMaxStamina;
    float baseSpeed;
    float baseJumpForce;
    float baseDashSpeed;
    float baseDamageMultiplier;

public:
    SkillManager skillManager;

    Character(const std::string &charName, Color charColor)
        : name(charName), color(charColor),
          baseMaxHealth(100.0f), baseMaxStamina(100.0f),
          baseSpeed(300.0f), baseJumpForce(400.0f),
          baseDashSpeed(600.0f), baseDamageMultiplier(1.0f) {}

    virtual ~Character() = default;

    // Virtual methods for polymorphism - override in derived classes
    virtual void InitializeSkills() = 0;
    virtual const char *GetDescription() const = 0;

    // Getters with skill bonuses applied
    float GetMaxHealth() const
    {
        float health = baseMaxHealth;
        if (auto *skill = const_cast<Character *>(this)->skillManager.GetSkill<HealthBoostSkill>())
            health *= skill->healthMultiplier;
        return health;
    }

    float GetMaxStamina() const { return baseMaxStamina; }

    float GetSpeed() const
    {
        float speed = baseSpeed;
        if (auto *skill = const_cast<Character *>(this)->skillManager.GetSkill<SpeedBoostSkill>())
            speed *= skill->speedMultiplier;
        return speed;
    }

    float GetJumpForce() const { return baseJumpForce; }
    float GetDashSpeed() const { return baseDashSpeed; }

    float GetDamageMultiplier() const
    {
        float damage = baseDamageMultiplier;
        if (auto *skill = const_cast<Character *>(this)->skillManager.GetSkill<DamageBoostSkill>())
            damage *= skill->damageMultiplier;
        return damage;
    }

    int GetMaxJumps() const
    {
        int jumps = 1; // Base jump
        if (auto *skill = const_cast<Character *>(this)->skillManager.GetSkill<DoubleJumpSkill>())
            jumps += skill->extraJumps;
        return jumps;
    }

    int GetMaxDashCharges() const
    {
        int charges = 1; // Base charge
        if (auto *skill = const_cast<Character *>(this)->skillManager.GetSkill<DashChargeSkill>())
            charges += skill->extraCharges;
        return charges;
    }

    float GetDashCooldown() const
    {
        float cooldown = 2.0f;
        if (auto *skill = const_cast<Character *>(this)->skillManager.GetSkill<DashChargeSkill>())
            cooldown -= skill->rechargeBonus;
        return cooldown;
    }

    bool HasDashInvulnerability() const
    {
        if (auto *skill = const_cast<Character *>(this)->skillManager.GetSkill<DashInvulnerabilitySkill>())
            return skill->providesInvulnerability;
        return false;
    }

    bool HasDashDamage() const
    {
        return const_cast<Character *>(this)->skillManager.HasSkill<DashDamageSkill>();
    }

    float GetDashDamage() const
    {
        if (auto *skill = const_cast<Character *>(this)->skillManager.GetSkill<DashDamageSkill>())
            return skill->damage;
        return 0.0f;
    }

    const std::string &GetName() const { return name; }
    Color GetColor() const { return color; }
};

// ============================================================================
// WARRIOR - Balanced melee fighter
// ============================================================================

class Warrior : public Character
{
public:
    Warrior() : Character("Warrior", BLUE)
    {
        baseMaxHealth = 100.0f;
        baseMaxStamina = 100.0f;
        baseSpeed = 300.0f;
        baseJumpForce = 400.0f;
        baseDashSpeed = 600.0f;
        baseDamageMultiplier = 1.0f;

        InitializeSkills();
    }

    void InitializeSkills() override
    {
        skillManager.AddSkill(std::make_unique<DoubleJumpSkill>(1)); // Double jump
        skillManager.AddSkill(std::make_unique<DashInvulnerabilitySkill>(true));
    }

    const char *GetDescription() const override
    {
        return "Balanced fighter\nDouble jump, invulnerable dash";
    }
};

// ============================================================================
// ROGUE - Speed demon with mobility
// ============================================================================

class Rogue : public Character
{
public:
    Rogue() : Character("Rogue", GREEN)
    {
        baseMaxHealth = 75.0f;
        baseMaxStamina = 120.0f;
        baseSpeed = 400.0f;
        baseJumpForce = 450.0f;
        baseDashSpeed = 800.0f;
        baseDamageMultiplier = 0.9f;

        InitializeSkills();
    }

    void InitializeSkills() override
    {
        skillManager.AddSkill(std::make_unique<DoubleJumpSkill>(2));       // Triple jump
        skillManager.AddSkill(std::make_unique<DashChargeSkill>(2, 0.5f)); // 3 charges, faster recharge
        skillManager.AddSkill(std::make_unique<DashInvulnerabilitySkill>(true));
    }

    const char *GetDescription() const override
    {
        return "Speed demon\nTriple jump, 3 dash charges";
    }
};

// ============================================================================
// KNIGHT - Heavy tank with damage
// ============================================================================

class Knight : public Character
{
public:
    Knight() : Character("Knight", GRAY)
    {
        baseMaxHealth = 150.0f;
        baseMaxStamina = 80.0f;
        baseSpeed = 250.0f;
        baseJumpForce = 350.0f;
        baseDashSpeed = 500.0f;
        baseDamageMultiplier = 1.2f;

        InitializeSkills();
    }

    void InitializeSkills() override
    {
        skillManager.AddSkill(std::make_unique<DashDamageSkill>(30.0f, 40.0f));
        skillManager.AddSkill(std::make_unique<DashInvulnerabilitySkill>(true));
    }

    const char *GetDescription() const override
    {
        return "Heavy tank\nHigh HP, dash deals damage";
    }
};

// ============================================================================
// ASSASSIN - Glass cannon, high risk/reward
// ============================================================================

class Assassin : public Character
{
public:
    Assassin() : Character("Assassin", PURPLE)
    {
        baseMaxHealth = 60.0f;
        baseMaxStamina = 100.0f;
        baseSpeed = 450.0f;
        baseJumpForce = 500.0f;
        baseDashSpeed = 900.0f;
        baseDamageMultiplier = 1.5f;

        InitializeSkills();
    }

    void InitializeSkills() override
    {
        skillManager.AddSkill(std::make_unique<DoubleJumpSkill>(1));
        skillManager.AddSkill(std::make_unique<DashChargeSkill>(1, 0.0f));
        skillManager.AddSkill(std::make_unique<DashDamageSkill>(50.0f, 40.0f));
        skillManager.AddSkill(std::make_unique<DashInvulnerabilitySkill>(false)); // Risky!
        skillManager.AddSkill(std::make_unique<CriticalStrikeSkill>(0.25f, 2.0f));
    }

    const char *GetDescription() const override
    {
        return "Glass cannon\nHigh damage, risky dash, crits";
    }
};

// ============================================================================
// MAGE - Ranged specialist
// ============================================================================

class Mage : public Character
{
public:
    Mage() : Character("Mage", VIOLET)
    {
        baseMaxHealth = 70.0f;
        baseMaxStamina = 150.0f;
        baseSpeed = 280.0f;
        baseJumpForce = 420.0f;
        baseDashSpeed = 550.0f;
        baseDamageMultiplier = 0.8f;

        InitializeSkills();
    }

    void InitializeSkills() override
    {
        skillManager.AddSkill(std::make_unique<DoubleJumpSkill>(1));
        skillManager.AddSkill(std::make_unique<DashChargeSkill>(1, 0.0f));
        skillManager.AddSkill(std::make_unique<DashInvulnerabilitySkill>(true));
        skillManager.AddSkill(std::make_unique<LifeStealSkill>(0.15f)); // Life steal on hit
    }

    const char *GetDescription() const override
    {
        return "Ranged specialist\nHigh stamina, life steal";
    }
};

// ============================================================================
// CHARACTER FACTORY - Easy creation
// ============================================================================

enum class CharacterClass
{
    WARRIOR,
    ROGUE,
    KNIGHT,
    ASSASSIN,
    MAGE
};

namespace CharacterFactory
{
    inline std::unique_ptr<Character> Create(CharacterClass charClass)
    {
        switch (charClass)
        {
        case CharacterClass::WARRIOR:
            return std::make_unique<Warrior>();
        case CharacterClass::ROGUE:
            return std::make_unique<Rogue>();
        case CharacterClass::KNIGHT:
            return std::make_unique<Knight>();
        case CharacterClass::ASSASSIN:
            return std::make_unique<Assassin>();
        case CharacterClass::MAGE:
            return std::make_unique<Mage>();
        default:
            return std::make_unique<Warrior>();
        }
    }
}
