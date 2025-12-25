#pragma once
#include "raylib.h"
#include <vector>
#include <memory>
#include <string>

// Forward declarations
class Player;
class Enemy;
class ParticleSystem;

// ============================================================================
// SKILL BASE CLASS - All skills inherit from this
// ============================================================================

enum class SkillCategory
{
    PASSIVE, // Always active
    ACTIVE,  // Triggered by player
    ON_HIT,  // Triggered when hitting enemy
    ON_DASH, // Triggered when dashing
    ON_JUMP  // Triggered when jumping
};

class Skill
{
public:
    std::string name;
    SkillCategory category;
    float cooldown;
    float cooldownTimer;
    bool isUnlocked;

    Skill(const std::string &skillName, SkillCategory cat, float cd = 0.0f)
        : name(skillName), category(cat), cooldown(cd), cooldownTimer(0.0f), isUnlocked(true) {}

    virtual ~Skill() = default;

    virtual void Update(float dt)
    {
        if (cooldownTimer > 0)
            cooldownTimer -= dt;
    }
    virtual void OnActivate(Player &player, ParticleSystem &particles) {}
    virtual void OnHit(Player &player, Enemy &enemy, ParticleSystem &particles) {}
    virtual void OnDash(Player &player, ParticleSystem &particles) {}
    virtual void OnJump(Player &player, ParticleSystem &particles) {}
    virtual void OnGroundTouch(Player &player) {}

    bool CanUse() const { return isUnlocked && cooldownTimer <= 0.0f; }
    void StartCooldown() { cooldownTimer = cooldown; }
};

// ============================================================================
// PASSIVE SKILLS - Always active, modify stats
// ============================================================================

class DoubleJumpSkill : public Skill
{
public:
    int extraJumps;

    DoubleJumpSkill(int jumps = 1)
        : Skill(std::string("Double Jump"), SkillCategory::PASSIVE), extraJumps(jumps) {}
};

class DashChargeSkill : public Skill
{
public:
    int extraCharges;
    float rechargeBonus;

    DashChargeSkill(int charges = 1, float bonus = 0.0f)
        : Skill(std::string("Extra Dash"), SkillCategory::PASSIVE),
          extraCharges(charges), rechargeBonus(bonus) {}
};

class HealthBoostSkill : public Skill
{
public:
    float healthMultiplier;

    HealthBoostSkill(float mult = 1.2f)
        : Skill(std::string("Health Boost"), SkillCategory::PASSIVE), healthMultiplier(mult) {}
};

class SpeedBoostSkill : public Skill
{
public:
    float speedMultiplier;

    SpeedBoostSkill(float mult = 1.3f)
        : Skill(std::string("Speed Boost"), SkillCategory::PASSIVE), speedMultiplier(mult) {}
};

class DamageBoostSkill : public Skill
{
public:
    float damageMultiplier;

    DamageBoostSkill(float mult = 1.5f)
        : Skill(std::string("Damage Boost"), SkillCategory::PASSIVE), damageMultiplier(mult) {}
};

// ============================================================================
// ACTIVE SKILLS - Triggered on dash/jump/etc
// ============================================================================

class DashDamageSkill : public Skill
{
public:
    float damage;
    float radius;

    DashDamageSkill(float dmg = 30.0f, float rad = 40.0f)
        : Skill(std::string("Dash Strike"), SkillCategory::ON_DASH), damage(dmg), radius(rad) {}

    // Forward declaration handled, implementation in Player.h or main.cpp if needed
};

class DashInvulnerabilitySkill : public Skill
{
public:
    bool providesInvulnerability;

    DashInvulnerabilitySkill(bool invuln = true)
        : Skill(std::string("Dash Invulnerability"), SkillCategory::PASSIVE),
          providesInvulnerability(invuln) {}
};

class LifeStealSkill : public Skill
{
public:
    float healPercent;

    LifeStealSkill(float percent = 0.2f)
        : Skill(std::string("Life Steal"), SkillCategory::ON_HIT), healPercent(percent) {}

    // Implementation in Player.h or main.cpp if needed
};

class CriticalStrikeSkill : public Skill
{
public:
    float critChance;
    float critMultiplier;

    CriticalStrikeSkill(float chance = 0.25f, float mult = 2.0f)
        : Skill(std::string("Critical Strike"), SkillCategory::PASSIVE),
          critChance(chance), critMultiplier(mult) {}
};

// ============================================================================
// SKILL MANAGER - Manages all skills for a character
// ============================================================================

class SkillManager
{
public:
    std::vector<std::unique_ptr<Skill>> skills;

    void AddSkill(std::unique_ptr<Skill> skill)
    {
        skills.push_back(std::move(skill));
    }

    template <typename T>
    T *GetSkill()
    {
        for (auto &skill : skills)
        {
            if (auto *derived = dynamic_cast<T *>(skill.get()))
            {
                if (derived->isUnlocked)
                    return derived;
            }
        }
        return nullptr;
    }

    template <typename T>
    bool HasSkill()
    {
        return GetSkill<T>() != nullptr;
    }

    void Update(float dt)
    {
        for (auto &skill : skills)
        {
            skill->Update(dt);
        }
    }

    void OnHit(Player &player, Enemy &enemy, ParticleSystem &particles)
    {
        for (auto &skill : skills)
        {
            if (skill->category == SkillCategory::ON_HIT && skill->CanUse())
            {
                skill->OnHit(player, enemy, particles);
            }
        }
    }

    void OnDash(Player &player, ParticleSystem &particles)
    {
        for (auto &skill : skills)
        {
            if (skill->category == SkillCategory::ON_DASH && skill->CanUse())
            {
                skill->OnDash(player, particles);
            }
        }
    }

    void OnJump(Player &player, ParticleSystem &particles)
    {
        for (auto &skill : skills)
        {
            if (skill->category == SkillCategory::ON_JUMP && skill->CanUse())
            {
                skill->OnJump(player, particles);
            }
        }
    }

    void OnGroundTouch(Player &player)
    {
        for (auto &skill : skills)
        {
            skill->OnGroundTouch(player);
        }
    }
};
