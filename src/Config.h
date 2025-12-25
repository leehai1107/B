#pragma once
#include "raylib.h"

// ============================================================================
// GAME CONFIGURATION - Easily modify game balance and settings
// ============================================================================

namespace Config
{
    // Screen
    const int SCREEN_WIDTH = 1280;
    const int SCREEN_HEIGHT = 720;
    const int TARGET_FPS = 60;

    // Physics
    const float GRAVITY = 800.0f;

    // Player
    const float PLAYER_SPEED = 300.0f;
    const float PLAYER_JUMP_FORCE = 400.0f;
    const float PLAYER_DASH_SPEED = 600.0f;
    const float PLAYER_DASH_DURATION = 0.2f;
    const float PLAYER_DASH_COST = 20.0f;
    const float PLAYER_JUMP_COST = 10.0f;
    const float PLAYER_MAX_HEALTH = 100.0f;
    const float PLAYER_MAX_STAMINA = 100.0f;
    const float PLAYER_STAMINA_REGEN = 20.0f;

    // Skills & Abilities
    const float DASH_CHARGE_REGEN = 2.0f;   // Time to recharge one dash charge
    const float AIR_JUMP_COST = 15.0f;      // Extra cost for mid-air jumps
    const float DASH_DAMAGE_RADIUS = 40.0f; // Range for dash damage

    // Combat
    const float SWORD_DAMAGE = 20.0f;
    const float SWORD_SPEED = 0.5f;
    const float SWORD_RANGE = 50.0f;

    const float BOW_DAMAGE = 15.0f;
    const float BOW_SPEED = 0.8f;
    const float BOW_RANGE = 300.0f;

    const float SPEAR_DAMAGE = 25.0f;
    const float SPEAR_SPEED = 0.7f;
    const float SPEAR_RANGE = 80.0f;

    // Difficulty Scaling
    const float ENEMY_HEALTH_SCALE_PER_ROOM = 1.1f;
    const float ENEMY_DAMAGE_SCALE_PER_ROOM = 1.05f;
    const int BOSS_ROOM_INTERVAL = 10;
    const int TREASURE_ROOM_INTERVAL = 5;

    // Drop Rates (0.0 to 1.0)
    const float ITEM_DROP_CHANCE = 0.33f;
    const float RARE_ITEM_CHANCE = 0.15f;
    const float WEAPON_UPGRADE_CHANCE = 0.20f;

    // Room Generation
    const int MIN_PLATFORMS = 3;
    const int MAX_PLATFORMS = 7;
    const int MIN_ENEMIES = 2;
    const int MAX_ENEMIES = 6;
    const int ENEMY_INCREASE_PER_5_ROOMS = 1;

    // Powerup Durations
    const float DAMAGE_BOOST_DURATION = 10.0f;
    const float SPEED_BOOST_DURATION = 10.0f;
    const float INVINCIBILITY_DURATION = 5.0f;

    // Colors (for theming)
    namespace Colors
    {
        const Color PLAYER_NORMAL = BLUE;
        const Color PLAYER_DASHING = SKYBLUE;
        const Color PLAYER_DAMAGE_BOOST = RED;
        const Color PLAYER_SPEED_BOOST = GREEN;

        const Color ENEMY_GRUNT = MAROON;
        const Color ENEMY_ARCHER = PURPLE;
        const Color ENEMY_BRUTE = DARKBROWN;
        const Color ENEMY_BOSS = {139, 0, 0, 255}; // Dark red

        const Color ITEM_HEALTH = RED;
        const Color ITEM_WEAPON = GOLD;
        const Color ITEM_DAMAGE = ORANGE;
        const Color ITEM_SPEED = SKYBLUE;
    }
}
