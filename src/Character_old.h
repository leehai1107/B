#pragma once
#include "raylib.h"
#include <string>

// ============================================================================
// CHARACTER CLASSES - Different playstyles with unique abilities
// ============================================================================

enum class CharacterClass
{
    WARRIOR,  // Balanced melee fighter
    ROGUE,    // Fast, multiple dashes
    KNIGHT,   // Tank, high health
    ASSASSIN, // High damage, risky playstyle
    MAGE      // Ranged focus, low health
};

struct CharacterStats
{
    // Base stats
    float maxHealth;
    float maxStamina;
    float speed;
    float jumpForce;
    float dashSpeed;
    float damage;

    // Special abilities
    int maxJumps;           // Number of jumps before touching ground
    int maxDashCharges;     // Number of dashes before recharge
    float dashCooldown;     // Time to recharge one dash
    bool dashDamage;        // Does dash deal damage?
    float dashDamageAmount; // Damage dealt by dash
    bool dashInvulnerable;  // Invulnerable during dash?

    // Visual
    Color color;
    std::string name;
};

namespace CharacterFactory
{
    inline CharacterStats GetStats(CharacterClass charClass)
    {
        CharacterStats stats;

        switch (charClass)
        {
        case CharacterClass::WARRIOR:
            stats.name = "Warrior";
            stats.maxHealth = 100.0f;
            stats.maxStamina = 100.0f;
            stats.speed = 300.0f;
            stats.jumpForce = 400.0f;
            stats.dashSpeed = 600.0f;
            stats.damage = 1.0f;
            stats.maxJumps = 2; // Double jump
            stats.maxDashCharges = 1;
            stats.dashCooldown = 2.0f;
            stats.dashDamage = false;
            stats.dashDamageAmount = 0.0f;
            stats.dashInvulnerable = true;
            stats.color = BLUE;
            break;

        case CharacterClass::ROGUE:
            stats.name = "Rogue";
            stats.maxHealth = 75.0f;   // Lower health
            stats.maxStamina = 120.0f; // More stamina
            stats.speed = 400.0f;      // Faster
            stats.jumpForce = 450.0f;
            stats.dashSpeed = 800.0f; // Fastest dash
            stats.damage = 0.9f;
            stats.maxJumps = 3;        // Triple jump!
            stats.maxDashCharges = 3;  // Three dashes
            stats.dashCooldown = 1.5f; // Fast recharge
            stats.dashDamage = false;
            stats.dashDamageAmount = 0.0f;
            stats.dashInvulnerable = true;
            stats.color = GREEN;
            break;

        case CharacterClass::KNIGHT:
            stats.name = "Knight";
            stats.maxHealth = 150.0f; // Tank
            stats.maxStamina = 80.0f; // Less stamina
            stats.speed = 250.0f;     // Slower
            stats.jumpForce = 350.0f; // Lower jump
            stats.dashSpeed = 500.0f;
            stats.damage = 1.2f; // More damage
            stats.maxJumps = 1;  // Single jump only
            stats.maxDashCharges = 1;
            stats.dashCooldown = 3.0f; // Slow cooldown
            stats.dashDamage = true;   // Dash deals damage!
            stats.dashDamageAmount = 30.0f;
            stats.dashInvulnerable = true;
            stats.color = GRAY;
            break;

        case CharacterClass::ASSASSIN:
            stats.name = "Assassin";
            stats.maxHealth = 60.0f; // Glass cannon
            stats.maxStamina = 100.0f;
            stats.speed = 450.0f;     // Very fast
            stats.jumpForce = 500.0f; // High jump
            stats.dashSpeed = 900.0f; // Extremely fast dash
            stats.damage = 1.5f;      // High damage
            stats.maxJumps = 2;
            stats.maxDashCharges = 2;
            stats.dashCooldown = 2.0f;
            stats.dashDamage = true;        // Dash deals damage
            stats.dashDamageAmount = 50.0f; // High dash damage
            stats.dashInvulnerable = false; // Risky: can be hit during dash!
            stats.color = PURPLE;
            break;

        case CharacterClass::MAGE:
            stats.name = "Mage";
            stats.maxHealth = 70.0f;
            stats.maxStamina = 150.0f; // Lots of stamina
            stats.speed = 280.0f;
            stats.jumpForce = 420.0f;
            stats.dashSpeed = 550.0f;
            stats.damage = 0.8f; // Lower physical damage
            stats.maxJumps = 2;
            stats.maxDashCharges = 2;
            stats.dashCooldown = 2.5f;
            stats.dashDamage = false;
            stats.dashDamageAmount = 0.0f;
            stats.dashInvulnerable = true;
            stats.color = VIOLET;
            break;
        }

        return stats;
    }

    inline const char *GetDescription(CharacterClass charClass)
    {
        switch (charClass)
        {
        case CharacterClass::WARRIOR:
            return "Balanced fighter\nDouble jump, invulnerable dash";
        case CharacterClass::ROGUE:
            return "Speed demon\nTriple jump, 3 dash charges";
        case CharacterClass::KNIGHT:
            return "Heavy tank\nHigh HP, dash deals damage";
        case CharacterClass::ASSASSIN:
            return "Glass cannon\nHigh damage, risky dash";
        case CharacterClass::MAGE:
            return "Ranged specialist\nHigh stamina, magic focus";
        default:
            return "Unknown";
        }
    }
}
