#pragma once
#include "raylib.h"
#include "GameEnums.h"
#include "Config.h"

// ============================================================================
// ENEMY SYSTEM
// ============================================================================

struct EnemyStats
{
    float maxHealth;
    float damage;
    float attackCooldown;
    float detectionRange;
    float moveSpeed;
    float width, height;
    Color color;

    EnemyStats(float hp, float dmg, float cooldown, float range, float speed, float w, float h, Color c)
        : maxHealth(hp), damage(dmg), attackCooldown(cooldown), detectionRange(range),
          moveSpeed(speed), width(w), height(h), color(c) {}
};

class Enemy
{
public:
    Vector2 position;
    Vector2 velocity;
    EnemyType type;
    EnemyStats stats;

    float health;
    bool isGrounded;
    float attackTimer;
    bool isDead;
    float deathAnimTimer;

    // Extensible: Boss features
    // bool isBoss;
    // int phase;
    // std::vector<std::string> specialAbilities;
    // float rageThreshold;

    Enemy(Vector2 pos, EnemyType t, int roomNumber = 1);

    void Update(float dt, Vector2 playerPos);
    void TakeDamage(float dmg);
    bool CanAttack() const;
    void Attack();
    bool ShouldRemove() const;

    Rectangle GetBounds() const;
    Color GetColor() const;
    void Draw() const;

private:
    void UpdateAI(float dt, Vector2 playerPos);
    void ApplyDifficultyScaling(int roomNumber);
};

// ============================================================================
// ENEMY FACTORY - Easy to add new enemy types
// ============================================================================

class EnemyFactory
{
public:
    static EnemyStats GetEnemyStats(EnemyType type)
    {
        switch (type)
        {
        case EnemyType::GRUNT:
            return EnemyStats(30.0f, 10.0f, 1.5f, 300.0f, 150.0f, 25, 40, Config::Colors::ENEMY_GRUNT);

        case EnemyType::ARCHER:
            return EnemyStats(20.0f, 8.0f, 2.0f, 400.0f, 100.0f, 25, 40, Config::Colors::ENEMY_ARCHER);

        case EnemyType::BRUTE:
            return EnemyStats(60.0f, 20.0f, 2.5f, 250.0f, 100.0f, 35, 50, Config::Colors::ENEMY_BRUTE);

            // Add new enemy types here:
            // case EnemyType::ASSASSIN:
            //     return EnemyStats(15.0f, 15.0f, 1.0f, 350.0f, 250.0f, 20, 35, PURPLE);
            //
            // case EnemyType::MAGE:
            //     return EnemyStats(25.0f, 12.0f, 3.0f, 500.0f, 80.0f, 25, 45, DARKBLUE);
            //
            // case EnemyType::BOSS_KNIGHT:
            //     return EnemyStats(200.0f, 30.0f, 2.0f, 400.0f, 120.0f, 50, 70, Config::Colors::ENEMY_BOSS);

        default:
            return EnemyStats(30.0f, 10.0f, 1.5f, 300.0f, 150.0f, 25, 40, RED);
        }
    }

    static Enemy CreateRandomEnemy(Vector2 pos, int roomNumber)
    {
        // Weight distribution changes with room number
        int roll = rand() % 100;

        if (roomNumber < 5)
        {
            // Early game: mostly grunts
            if (roll < 70)
                return Enemy(pos, EnemyType::GRUNT, roomNumber);
            else if (roll < 90)
                return Enemy(pos, EnemyType::ARCHER, roomNumber);
            else
                return Enemy(pos, EnemyType::BRUTE, roomNumber);
        }
        else if (roomNumber < 10)
        {
            // Mid game: balanced
            if (roll < 40)
                return Enemy(pos, EnemyType::GRUNT, roomNumber);
            else if (roll < 70)
                return Enemy(pos, EnemyType::ARCHER, roomNumber);
            else
                return Enemy(pos, EnemyType::BRUTE, roomNumber);
        }
        else
        {
            // Late game: more challenging enemies
            if (roll < 30)
                return Enemy(pos, EnemyType::GRUNT, roomNumber);
            else if (roll < 60)
                return Enemy(pos, EnemyType::ARCHER, roomNumber);
            else
                return Enemy(pos, EnemyType::BRUTE, roomNumber);
            // Add boss chance: if (roll >= 95) return Boss...
        }
    }
};

// Implementation
inline Enemy::Enemy(Vector2 pos, EnemyType t, int roomNumber)
    : position(pos), velocity({0, 0}), type(t), stats(EnemyFactory::GetEnemyStats(t)),
      health(0), isGrounded(false), attackTimer(0), isDead(false), deathAnimTimer(0)
{

    health = stats.maxHealth;
    ApplyDifficultyScaling(roomNumber);
}

inline void Enemy::ApplyDifficultyScaling(int roomNumber)
{
    if (roomNumber > 1)
    {
        float healthScale = powf(Config::ENEMY_HEALTH_SCALE_PER_ROOM, (float)(roomNumber - 1));
        float damageScale = powf(Config::ENEMY_DAMAGE_SCALE_PER_ROOM, (float)(roomNumber - 1));

        stats.maxHealth *= healthScale;
        health = stats.maxHealth;
        stats.damage *= damageScale;
    }
}

inline void Enemy::Update(float dt, Vector2 playerPos)
{
    if (isDead)
    {
        deathAnimTimer += dt;
        return;
    }

    if (attackTimer > 0)
        attackTimer -= dt;

    UpdateAI(dt, playerPos);

    // Apply gravity
    if (!isGrounded)
    {
        velocity.y += Config::GRAVITY * dt;
    }

    // Update position
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;

    // Ground collision (simplified)
    if (position.y >= Config::SCREEN_HEIGHT - 100 - stats.height / 2)
    {
        position.y = Config::SCREEN_HEIGHT - 100 - stats.height / 2;
        velocity.y = 0;
        isGrounded = true;
    }

    // Screen bounds
    if (position.x < stats.width / 2)
        position.x = stats.width / 2;
    if (position.x > Config::SCREEN_WIDTH - stats.width / 2)
        position.x = Config::SCREEN_WIDTH - stats.width / 2;
}

inline void Enemy::UpdateAI(float dt, Vector2 playerPos)
{
    float distToPlayer = Vector2Distance(position, playerPos);

    if (distToPlayer < stats.detectionRange)
    {
        float dir = (playerPos.x > position.x) ? 1.0f : -1.0f;

        switch (type)
        {
        case EnemyType::GRUNT:
            // Melee - chase player
            if (distToPlayer > 50)
            {
                velocity.x = dir * stats.moveSpeed;
            }
            else
            {
                velocity.x = 0;
            }
            break;

        case EnemyType::ARCHER:
            // Ranged - keep distance
            if (distToPlayer < 200)
            {
                velocity.x = -dir * stats.moveSpeed;
            }
            else if (distToPlayer > 300)
            {
                velocity.x = dir * stats.moveSpeed;
            }
            else
            {
                velocity.x = 0;
            }
            break;

        case EnemyType::BRUTE:
            // Tank - slow approach
            if (distToPlayer > 40)
            {
                velocity.x = dir * stats.moveSpeed;
            }
            else
            {
                velocity.x = 0;
            }
            break;
        }
    }
    else
    {
        velocity.x *= 0.9f;
    }
}

inline void Enemy::TakeDamage(float dmg)
{
    if (isDead)
        return;
    health -= dmg;
    if (health <= 0)
    {
        health = 0;
        isDead = true;
    }
}

inline bool Enemy::CanAttack() const
{
    return attackTimer <= 0 && !isDead;
}

inline void Enemy::Attack()
{
    attackTimer = stats.attackCooldown;
}

inline bool Enemy::ShouldRemove() const
{
    return isDead && deathAnimTimer > 0.5f;
}

inline Rectangle Enemy::GetBounds() const
{
    return {position.x - stats.width / 2, position.y - stats.height / 2, stats.width, stats.height};
}

inline Color Enemy::GetColor() const
{
    return stats.color;
}

inline void Enemy::Draw() const
{
    if (isDead)
    {
        // Death animation
        float fade = 1.0f - (deathAnimTimer / 0.5f);
        Color c = GetColor();
        c.a = (unsigned char)(fade * 255);
        DrawRectangleRec(GetBounds(), c);
        return;
    }

    Rectangle body = GetBounds();
    DrawRectangleRec(body, GetColor());
    DrawRectangleLinesEx(body, 2, WHITE);

    // Health bar
    float healthPercent = health / stats.maxHealth;
    float barY = position.y - stats.height / 2 - 10;
    DrawRectangle((int)(position.x - stats.width / 2), (int)barY,
                  (int)(stats.width * healthPercent), 4, RED);
    DrawRectangleLines((int)(position.x - stats.width / 2), (int)barY,
                       (int)stats.width, 4, WHITE);
}
