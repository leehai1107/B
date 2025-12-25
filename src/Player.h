#pragma once
#include "raylib.h"
#include "Weapon.h"
#include "Config.h"
#include "GameEnums.h"
#include "Character.h"
#include <memory>

// Forward declaration
class ParticleSystem;

// ============================================================================
// PLAYER CLASS
// ============================================================================

class Player
{
public:
    // Core properties
    Vector2 position;
    Vector2 velocity;
    float width, height;

    // Stats
    float health, maxHealth;
    float stamina, maxStamina;

    // State
    bool isGrounded;
    bool facingRight;
    bool isDashing;
    bool isAttacking;

    // Timers
    float dashTimer;
    float attackAnimTimer;
    float damageBoostTimer;
    float speedBoostTimer;

    // Equipment & Stats
    Weapon weapon;
    int kills;

    // Character & Skills (OOP)
    std::unique_ptr<Character> character;
    int jumpsRemaining;       // Jumps left before touching ground
    int dashChargesRemaining; // Dash charges left
    float dashChargeTimer;    // Timer for dash recharge

    Player(Vector2 pos, CharacterClass charClass = CharacterClass::WARRIOR);

    void Update(float dt, ParticleSystem *particles = nullptr);
    void Attack();
    void TakeDamage(float damage);
    void Heal(float amount);
    void ApplyDamageBoost(float duration);
    void ApplySpeedBoost(float duration);
    float GetDamage() const;

    Rectangle GetBounds() const;
    Rectangle GetAttackBounds() const;

    void Draw() const;

private:
    void UpdateMovement(float dt);
    void UpdateTimers(float dt);
    void RegenerateStamina(float dt);
    void RegenerateDashCharges(float dt);
};

// Implementation
inline Player::Player(Vector2 pos, CharacterClass charClass)
    : position(pos), velocity({0, 0}), width(30), height(50),
      isGrounded(false), facingRight(true), isDashing(false), isAttacking(false),
      dashTimer(0), attackAnimTimer(0), damageBoostTimer(0), speedBoostTimer(0),
      weapon(WeaponType::SWORD), kills(0), dashChargeTimer(0.0f)
{
    character = CharacterFactory::Create(charClass);
    health = character->GetMaxHealth();
    maxHealth = character->GetMaxHealth();
    stamina = character->GetMaxStamina();
    maxStamina = character->GetMaxStamina();
    jumpsRemaining = character->GetMaxJumps();
    dashChargesRemaining = character->GetMaxDashCharges();
}

inline void Player::Update(float dt, ParticleSystem *particles)
{
    weapon.Update(dt);
    character->skillManager.Update(dt);
    UpdateTimers(dt);
    RegenerateStamina(dt);
    RegenerateDashCharges(dt);
    UpdateMovement(dt);
}

inline void Player::UpdateTimers(float dt)
{
    if (damageBoostTimer > 0)
        damageBoostTimer -= dt;
    if (speedBoostTimer > 0)
        speedBoostTimer -= dt;
    if (attackAnimTimer > 0)
        attackAnimTimer -= dt;
    else
        isAttacking = false;

    if (dashTimer > 0)
    {
        dashTimer -= dt;
        isDashing = true;
    }
    else
    {
        isDashing = false;
    }
}

inline void Player::RegenerateStamina(float dt)
{
    if (stamina < maxStamina)
    {
        stamina += Config::PLAYER_STAMINA_REGEN * dt;
        if (stamina > maxStamina)
            stamina = maxStamina;
    }
}

inline void Player::RegenerateDashCharges(float dt)
{
    int maxCharges = character->GetMaxDashCharges();
    if (dashChargesRemaining < maxCharges)
    {
        dashChargeTimer += dt;
        float cooldown = character->GetDashCooldown();
        if (dashChargeTimer >= cooldown)
        {
            dashChargesRemaining++;
            dashChargeTimer = 0.0f;
        }
    }
    else
    {
        dashChargeTimer = 0.0f;
    }
}

inline void Player::UpdateMovement(float dt)
{
    float speed = character->GetSpeed();
    if (speedBoostTimer > 0)
        speed *= 1.5f;

    if (!isDashing)
    {
        // Horizontal movement
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        {
            velocity.x = -speed;
            facingRight = false;
        }
        else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        {
            velocity.x = speed;
            facingRight = true;
        }
        else
        {
            velocity.x *= 0.8f;
        }

        // Multi-jump system
        if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_W))
        {
            // Ground jump
            if (isGrounded && stamina >= Config::PLAYER_JUMP_COST)
            {
                velocity.y = -character->GetJumpForce();
                isGrounded = false;
                stamina -= Config::PLAYER_JUMP_COST;
                jumpsRemaining = character->GetMaxJumps() - 1; // Used first jump
            }
            // Air jump (double/triple jump)
            else if (!isGrounded && jumpsRemaining > 0 && stamina >= Config::AIR_JUMP_COST)
            {
                velocity.y = -character->GetJumpForce() * 0.9f; // Slightly weaker air jump
                stamina -= Config::AIR_JUMP_COST;
                jumpsRemaining--;
            }
        }

        // Dash with charges
        if (IsKeyPressed(KEY_LEFT_SHIFT) && dashChargesRemaining > 0)
        {
            dashTimer = Config::PLAYER_DASH_DURATION;
            velocity.x = (facingRight ? 1 : -1) * character->GetDashSpeed();
            velocity.y = 0;
            dashChargesRemaining--;
            dashChargeTimer = 0.0f; // Reset charge timer
        }
    }

    // Apply gravity
    if (!isGrounded)
    {
        velocity.y += Config::GRAVITY * dt;
    }

    // Update position
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;

    // Screen bounds
    if (position.x < width / 2)
        position.x = width / 2;
    if (position.x > Config::SCREEN_WIDTH - width / 2)
        position.x = Config::SCREEN_WIDTH - width / 2;

    // Reset jumps when grounded
    if (isGrounded)
    {
        jumpsRemaining = character->GetMaxJumps();
    }
}

inline void Player::Attack()
{
    if (weapon.CanAttack() && !isAttacking)
    {
        weapon.Attack();
        isAttacking = true;
        attackAnimTimer = 0.3f;
    }
}

inline void Player::TakeDamage(float damage)
{
    // Check dash invulnerability based on character
    if (isDashing && character->HasDashInvulnerability())
        return;

    health -= damage;
    if (health < 0)
        health = 0;
}

inline void Player::Heal(float amount)
{
    health += amount;
    if (health > maxHealth)
        health = maxHealth;
}

inline void Player::ApplyDamageBoost(float duration)
{
    damageBoostTimer = duration;
}

inline void Player::ApplySpeedBoost(float duration)
{
    speedBoostTimer = duration;
}

inline float Player::GetDamage() const
{
    float dmg = weapon.GetDamage() * character->GetDamageMultiplier();
    if (damageBoostTimer > 0)
        dmg *= 1.5f;

    // Apply critical strike chance if character has it
    if (auto *critSkill = const_cast<Character *>(character.get())->skillManager.GetSkill<CriticalStrikeSkill>())
    {
        if ((rand() % 100) < (critSkill->critChance * 100))
        {
            dmg *= critSkill->critMultiplier;
        }
    }

    return dmg;
}

inline Rectangle Player::GetBounds() const
{
    return {position.x - width / 2, position.y - height / 2, width, height};
}

inline Rectangle Player::GetAttackBounds() const
{
    float offsetX = facingRight ? width / 2 : -weapon.stats.range - width / 2;
    return {position.x + offsetX, position.y - height / 2, weapon.stats.range, height};
}

inline void Player::Draw() const
{
    // Body color based on character class and state
    Color bodyColor = character->GetColor();
    if (isDashing)
        bodyColor = ColorBrightness(character->GetColor(), 0.5f);
    if (damageBoostTimer > 0)
        bodyColor = Config::Colors::PLAYER_DAMAGE_BOOST;
    if (speedBoostTimer > 0)
        bodyColor = Config::Colors::PLAYER_SPEED_BOOST;

    Rectangle body = GetBounds();
    DrawRectangleRec(body, bodyColor);
    DrawRectangleLinesEx(body, 2, WHITE);

    // Face direction indicator
    float eyeX = position.x + (facingRight ? 8 : -8);
    DrawCircle((int)eyeX, (int)(position.y - 10), 4, WHITE);

    // Attack animation
    if (isAttacking)
    {
        Rectangle attackBox = GetAttackBounds();
        DrawRectangleLinesEx(attackBox, 2, YELLOW);
    }

    // Weapon
    Vector2 weaponPos = {position.x + (facingRight ? width / 2 + 5 : -width / 2 - 15), position.y};
    Color weaponColor = WeaponFactory::GetWeaponColor(weapon.type);

    switch (weapon.type)
    {
    case WeaponType::SWORD:
        DrawRectangle((int)weaponPos.x, (int)weaponPos.y - 15, 10, 30, weaponColor);
        break;
    case WeaponType::BOW:
        DrawCircle((int)weaponPos.x, (int)weaponPos.y, 8, weaponColor);
        break;
    case WeaponType::SPEAR:
        DrawRectangle((int)weaponPos.x, (int)weaponPos.y - 20, 8, 40, weaponColor);
        break;
    }
}
