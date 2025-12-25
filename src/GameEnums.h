#pragma once

// ============================================================================
// GAME ENUMS - All game state definitions
// ============================================================================

enum class GameState
{
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

enum class EnemyType
{
    GRUNT,
    ARCHER,
    BRUTE,
    // Extensible: Add more enemy types here
    // ASSASSIN,    // Fast, low health, high damage
    // MAGE,        // Ranged, magic attacks
    // TANK,        // Slow, high health
    // FLYING,      // Airborne enemy
    // NECROMANCER, // Summons other enemies
    // BOSS_KNIGHT, // Boss variant
    // BOSS_DRAGON  // Flying boss
};

enum class WeaponType
{
    SWORD,
    BOW,
    SPEAR,
    // Extensible: Add more weapons here
    // DUAL_BLADES, // Fast attacks, lower damage
    // HAMMER,      // Slow, high damage, AOE
    // WHIP,        // Long range melee
    // CROSSBOW,    // Piercing projectiles
    // MAGIC_STAFF, // Elemental damage
    // SCYTHE       // Lifesteal weapon
};

enum class ItemType
{
    HEALTH_POTION,
    WEAPON_UPGRADE,
    DAMAGE_BOOST,
    SPEED_BOOST,
    // Extensible: Add more items here
    // SHIELD,          // Damage reduction
    // ARMOR,           // Permanent defense
    // CRITICAL_BOOST,  // Increased crit chance
    // LIFESTEAL,       // Heal on hit
    // MULTI_JUMP,      // Extra jump ability
    // INVINCIBILITY,   // Temporary invulnerability
    // MAX_HEALTH_UP,   // Increase max health
    // MAX_STAMINA_UP   // Increase max stamina
};

enum class SkillType
{
    // Movement Skills
    DOUBLE_JUMP,
    AIR_DASH,
    WALL_CLIMB,
    GROUND_SLAM,

    // Combat Skills
    CHAIN_ATTACK,
    CRITICAL_HIT,
    LIFESTEAL,
    AREA_DAMAGE,

    // Defensive Skills
    PARRY,
    ROLL_DODGE,
    SHIELD_BLOCK,

    // Special Skills
    TIME_SLOW,
    TELEPORT,
    SUMMON_ALLY

    // Add more as needed
};

enum class RoomType
{
    NORMAL,
    TREASURE,
    BOSS,
    CHALLENGE,
    SHOP,
    SECRET,
    SAFE_ROOM // No enemies, healing
};

enum class RoomTheme
{
    DUNGEON,
    CAVE,
    TEMPLE,
    FOREST,
    LAVA,
    ICE,
    CORRUPTED
    // Different themes can have different colors, enemies, hazards
};

enum class HazardType
{
    SPIKES,
    FIRE,
    POISON,
    MOVING_PLATFORM,
    CRUSHING_TRAP,
    LASER
};

enum class ParticleType
{
    EXPLOSION,
    BLOOD,
    MAGIC,
    SMOKE,
    SPARKLE,
    TRAIL
};
