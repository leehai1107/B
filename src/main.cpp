#include "raylib.h"
#include "raymath.h"
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>

// Include our modular headers
#include "Config.h"
#include "GameEnums.h"
#include "Character.h"
#include "ParticleSystem.h"
#include "Weapon.h"
#include "Item.h"
#include "Player.h"
#include "Enemy.h"

// ============================================================================
// PLATFORM / ROOM STRUCTURES
// ============================================================================

struct Platform
{
    Rectangle rect;

    Platform(float x, float y, float w, float h)
    {
        rect = {x, y, w, h};
    }

    void Draw() const
    {
        DrawRectangleRec(rect, DARKGRAY);
        DrawRectangleLinesEx(rect, 2, GRAY);
    }
};

class Room
{
public:
    std::vector<Platform> platforms;
    std::vector<Enemy> enemies;
    std::vector<Item> items;
    bool cleared;
    int roomNumber;

    Room(int num) : cleared(false), roomNumber(num)
    {
        GenerateRoom();
    }

    void GenerateRoom()
    {
        // Ground
        platforms.push_back(Platform(0, Config::SCREEN_HEIGHT - 100, Config::SCREEN_WIDTH, 100));

        // Generate random platforms
        int numPlatforms = Config::MIN_PLATFORMS + (rand() % (Config::MAX_PLATFORMS - Config::MIN_PLATFORMS));
        for (int i = 0; i < numPlatforms; i++)
        {
            float x = 100 + (rand() % (Config::SCREEN_WIDTH - 300));
            float y = 200 + (rand() % 300);
            float w = 100 + (rand() % 200);
            platforms.push_back(Platform(x, y, w, 20));
        }

        // Generate enemies (scales with room number)
        int numEnemies = Config::MIN_ENEMIES + (rand() % (Config::MAX_ENEMIES - Config::MIN_ENEMIES));
        numEnemies += (roomNumber / 5) * Config::ENEMY_INCREASE_PER_5_ROOMS;

        for (int i = 0; i < numEnemies; i++)
        {
            float x = 200 + (rand() % (Config::SCREEN_WIDTH - 400));
            enemies.push_back(EnemyFactory::CreateRandomEnemy({x, 300}, roomNumber));
        }
    }

    void SpawnItem(Vector2 pos)
    {
        items.push_back(ItemFactory::CreateRandomItem(pos));
    }

    void Update(float dt, Player &player, ParticleSystem &particles)
    {
        // Update enemies
        for (auto &enemy : enemies)
        {
            enemy.Update(dt, player.position);
        }

        // Update items
        for (auto &item : items)
        {
            item.Update(dt);
        }

        // Remove dead enemies and spawn items
        enemies.erase(
            std::remove_if(enemies.begin(), enemies.end(),
                           [&](Enemy &e)
                           {
                               if (e.ShouldRemove())
                               {
                                   particles.AddBloodSplatter(e.position);
                                   particles.AddExplosion(e.position, e.GetColor());

                                   // Chance to drop item
                                   if ((rand() % 100) < (Config::ITEM_DROP_CHANCE * 100))
                                   {
                                       SpawnItem(e.position);
                                   }
                                   return true;
                               }
                               return false;
                           }),
            enemies.end());

        // Remove expired items
        items.erase(
            std::remove_if(items.begin(), items.end(),
                           [](const Item &i)
                           { return i.IsExpired(); }),
            items.end());

        // Check if room cleared
        if (!cleared && enemies.empty())
        {
            cleared = true;
        }
    }

    void HandleCollisions(Player &player)
    {
        Rectangle playerBounds = player.GetBounds();

        // Platform collisions
        player.isGrounded = false;
        for (auto &platform : platforms)
        {
            if (CheckCollisionRecs(playerBounds, platform.rect))
            {
                if (player.velocity.y >= 0)
                { // Changed from > to >= to catch standing still
                    player.position.y = platform.rect.y - player.height / 2;
                    player.velocity.y = 0;
                    player.isGrounded = true;
                }
            }
        }
    }

    void Draw() const
    {
        // Draw platforms
        for (const auto &platform : platforms)
        {
            platform.Draw();
        }

        // Draw enemies
        for (const auto &enemy : enemies)
        {
            enemy.Draw();
        }

        // Draw items
        for (const auto &item : items)
        {
            item.Draw();
        }

        // Draw portal if cleared
        if (cleared)
        {
            DrawCircle(Config::SCREEN_WIDTH - 80, Config::SCREEN_HEIGHT - 180, 40, ColorAlpha(GOLD, 0.7f));
            DrawText("NEXT", Config::SCREEN_WIDTH - 105, Config::SCREEN_HEIGHT - 190, 20, WHITE);
        }
    }
};

// ============================================================================
// GAME CLASS
// ============================================================================

class Game
{
public:
    Player player;
    GameState state;
    Room *currentRoom;
    ParticleSystem particles;
    int currentRoomNumber;
    float gameTimer;
    CharacterClass selectedClass;

    Game() : player({Config::SCREEN_WIDTH / 2, Config::SCREEN_HEIGHT / 2}, CharacterClass::WARRIOR),
             state(GameState::MENU),
             currentRoomNumber(1),
             gameTimer(0),
             selectedClass(CharacterClass::WARRIOR)
    {
        currentRoom = new Room(currentRoomNumber);
    }

    ~Game()
    {
        delete currentRoom;
    }

    void NextRoom()
    {
        delete currentRoom;
        currentRoomNumber++;
        currentRoom = new Room(currentRoomNumber);
        player.position = {100, Config::SCREEN_HEIGHT / 2};
        player.velocity = {0, 0};
    }

    void Reset()
    {
        delete currentRoom;
        currentRoomNumber = 1;
        currentRoom = new Room(currentRoomNumber);
        player = Player({Config::SCREEN_WIDTH / 2, Config::SCREEN_HEIGHT / 2}, selectedClass);
        gameTimer = 0;
        particles.Clear();
    }

    void Update(float dt)
    {
        if (state == GameState::MENU)
        {
            // Character selection
            if (IsKeyPressed(KEY_ONE))
                selectedClass = CharacterClass::WARRIOR;
            if (IsKeyPressed(KEY_TWO))
                selectedClass = CharacterClass::ROGUE;
            if (IsKeyPressed(KEY_THREE))
                selectedClass = CharacterClass::KNIGHT;
            if (IsKeyPressed(KEY_FOUR))
                selectedClass = CharacterClass::ASSASSIN;
            if (IsKeyPressed(KEY_FIVE))
                selectedClass = CharacterClass::MAGE;

            if (IsKeyPressed(KEY_ENTER))
            {
                state = GameState::PLAYING;
                Reset();
            }
            return;
        }

        if (state == GameState::GAME_OVER)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                state = GameState::PLAYING;
                Reset();
            }
            return;
        }

        if (state == GameState::PAUSED)
        {
            if (IsKeyPressed(KEY_ESCAPE))
            {
                state = GameState::PLAYING;
            }
            return;
        }

        if (state == GameState::PLAYING)
        {
            if (IsKeyPressed(KEY_ESCAPE))
            {
                state = GameState::PAUSED;
                return;
            }

            gameTimer += dt;

            // Update game objects
            player.Update(dt, &particles);
            currentRoom->Update(dt, player, particles);

            // Handle collisions after movement
            currentRoom->HandleCollisions(player);
            particles.Update(dt);

            // Player attack
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) || IsKeyPressed(KEY_J))
            {
                player.Attack();
                particles.AddExplosion(player.position, YELLOW, 10);
            }

            // Combat - Player attacks enemies
            if (player.isAttacking)
            {
                Rectangle attackBox = player.GetAttackBounds();
                for (auto &enemy : currentRoom->enemies)
                {
                    if (!enemy.isDead && CheckCollisionRecs(attackBox, enemy.GetBounds()))
                    {
                        enemy.TakeDamage(player.GetDamage());
                        particles.AddExplosion(enemy.position, RED);
                        particles.AddBloodSplatter(enemy.position, 8);
                        if (enemy.isDead)
                        {
                            player.kills++;
                        }
                    }
                }
            }

            // Dash damage (if character has this ability)
            if (player.isDashing && player.character->HasDashDamage())
            {
                for (auto &enemy : currentRoom->enemies)
                {
                    if (!enemy.isDead)
                    {
                        float dist = Vector2Distance(player.position, enemy.position);
                        if (dist < Config::DASH_DAMAGE_RADIUS)
                        {
                            enemy.TakeDamage(player.character->GetDashDamage());
                            particles.AddExplosion(enemy.position, ORANGE);
                            particles.AddBloodSplatter(enemy.position, 12);
                            if (enemy.isDead)
                            {
                                player.kills++;
                            }
                        }
                    }
                }
            }

            // Enemy attacks player
            for (auto &enemy : currentRoom->enemies)
            {
                if (!enemy.isDead)
                {
                    float dist = Vector2Distance(enemy.position, player.position);
                    if (dist < 60 && enemy.CanAttack())
                    {
                        enemy.Attack();
                        player.TakeDamage(enemy.stats.damage);
                        particles.AddExplosion(player.position, RED, 15);
                    }
                }
            }

            // Item collection
            Rectangle playerBounds = player.GetBounds();
            for (auto &item : currentRoom->items)
            {
                if (!item.collected && CheckCollisionRecs(playerBounds, item.GetBounds()))
                {
                    item.collected = true;
                    particles.AddExplosion(item.position, GOLD);

                    switch (item.type)
                    {
                    case ItemType::HEALTH_POTION:
                        player.Heal(item.data.value);
                        break;
                    case ItemType::WEAPON_UPGRADE:
                        player.weapon.Upgrade();
                        break;
                    case ItemType::DAMAGE_BOOST:
                        player.ApplyDamageBoost(item.data.value);
                        break;
                    case ItemType::SPEED_BOOST:
                        player.ApplySpeedBoost(item.data.value);
                        break;
                    }
                }
            }

            // Check for next room
            if (currentRoom->cleared)
            {
                Vector2 portalPos = {Config::SCREEN_WIDTH - 80.0f, Config::SCREEN_HEIGHT - 180.0f};
                if (Vector2Distance(player.position, portalPos) < 50)
                {
                    NextRoom();
                }
            }

            // Game over
            if (player.health <= 0)
            {
                state = GameState::GAME_OVER;
            }
        }
    }

    void Draw()
    {
        ClearBackground(BLACK);

        if (state == GameState::MENU)
        {
            DrawText("ENDLESS DUNGEON", Config::SCREEN_WIDTH / 2 - 200, 80, 50, GOLD);
            DrawText("A Dead Cells-Inspired Roguelike", Config::SCREEN_WIDTH / 2 - 180, 140, 25, LIGHTGRAY);

            // Character selection
            DrawText("SELECT YOUR CHARACTER:", Config::SCREEN_WIDTH / 2 - 160, 200, 25, WHITE);

            int startY = 250;
            int spacing = 80;
            for (int i = 0; i < 5; i++)
            {
                CharacterClass charClass = (CharacterClass)i;
                auto character = CharacterFactory::Create(charClass);
                Color color = (charClass == selectedClass) ? character->GetColor() : GRAY;

                DrawText(TextFormat("[%d] %s", i + 1, character->GetName().c_str()),
                         Config::SCREEN_WIDTH / 2 - 300, startY + i * spacing, 25, color);
                DrawText(character->GetDescription(),
                         Config::SCREEN_WIDTH / 2 - 100, startY + i * spacing, 18, color);
            }

            DrawText("Press ENTER to Start", Config::SCREEN_WIDTH / 2 - 140, Config::SCREEN_HEIGHT - 80, 30, WHITE);
            DrawText("A/D - Move  |  SPACE - Jump  |  SHIFT - Dash  |  CLICK/J - Attack",
                     Config::SCREEN_WIDTH / 2 - 300, Config::SCREEN_HEIGHT - 40, 18, GRAY);
            return;
        }

        if (state == GameState::GAME_OVER)
        {
            DrawText("GAME OVER", Config::SCREEN_WIDTH / 2 - 180, Config::SCREEN_HEIGHT / 2 - 80, 60, RED);
            DrawText(TextFormat("Rooms Cleared: %d", currentRoomNumber - 1),
                     Config::SCREEN_WIDTH / 2 - 120, Config::SCREEN_HEIGHT / 2, 30, WHITE);
            DrawText(TextFormat("Kills: %d", player.kills),
                     Config::SCREEN_WIDTH / 2 - 60, Config::SCREEN_HEIGHT / 2 + 40, 30, WHITE);
            DrawText(TextFormat("Time: %.1fs", gameTimer),
                     Config::SCREEN_WIDTH / 2 - 80, Config::SCREEN_HEIGHT / 2 + 80, 30, WHITE);
            DrawText("Press ENTER to Restart", Config::SCREEN_WIDTH / 2 - 140, Config::SCREEN_HEIGHT / 2 + 140, 25, LIGHTGRAY);
            return;
        }

        // Draw game
        currentRoom->Draw();
        player.Draw();
        particles.Draw();

        // HUD
        DrawHUD();

        if (state == GameState::PAUSED)
        {
            DrawRectangle(0, 0, Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT, ColorAlpha(BLACK, 0.7f));
            DrawText("PAUSED", Config::SCREEN_WIDTH / 2 - 100, Config::SCREEN_HEIGHT / 2 - 40, 50, WHITE);
            DrawText("Press ESC to Continue", Config::SCREEN_WIDTH / 2 - 130, Config::SCREEN_HEIGHT / 2 + 20, 25, LIGHTGRAY);
        }
    }

    void DrawHUD()
    {
        // Character name
        DrawText(player.character->GetName().c_str(), 20, 10, 22, player.character->GetColor());

        // Health bar
        DrawText("HP", 20, 35, 18, WHITE);
        DrawRectangle(55, 35, 180, 20, DARKGRAY);
        float healthPercent = player.health / player.maxHealth;
        DrawRectangle(55, 35, (int)(180 * healthPercent), 20, RED);
        DrawRectangleLines(55, 35, 180, 20, WHITE);
        DrawText(TextFormat("%.0f/%.0f", player.health, player.maxHealth), 60, 37, 16, WHITE);

        // Stamina bar
        DrawText("SP", 20, 60, 18, WHITE);
        DrawRectangle(55, 60, 180, 15, DARKGRAY);
        float staminaPercent = player.stamina / player.maxStamina;
        DrawRectangle(55, 60, (int)(180 * staminaPercent), 15, SKYBLUE);
        DrawRectangleLines(55, 60, 180, 15, WHITE);

        // Dash charges
        DrawText("DASH", 20, 85, 18, ORANGE);
        for (int i = 0; i < player.character->GetMaxDashCharges(); i++)
        {
            Color chargeColor = (i < player.dashChargesRemaining) ? ORANGE : DARKGRAY;
            DrawRectangle(55 + i * 25, 85, 20, 20, chargeColor);
            DrawRectangleLines(55 + i * 25, 85, 20, 20, WHITE);
        }
        if (player.dashChargesRemaining < player.character->GetMaxDashCharges())
        {
            float rechargePercent = player.dashChargeTimer / player.character->GetDashCooldown();
            DrawRectangle(55 + player.dashChargesRemaining * 25, 85, (int)(20 * rechargePercent), 20, YELLOW);
        }

        // Jump indicator
        if (!player.isGrounded)
        {
            DrawText(TextFormat("Jumps: %d", player.jumpsRemaining), 20, 115, 18, GREEN);
        }

        // Room info
        DrawText(TextFormat("Room: %d", currentRoomNumber), Config::SCREEN_WIDTH - 150, 20, 25, GOLD);
        DrawText(TextFormat("Kills: %d", player.kills), Config::SCREEN_WIDTH - 150, 50, 20, WHITE);
        DrawText(TextFormat("Time: %.0fs", gameTimer), Config::SCREEN_WIDTH - 150, 75, 20, WHITE);

        // Weapon info
        const char *weaponName = WeaponFactory::GetWeaponName(player.weapon.type);
        DrawText(TextFormat("Weapon: %s Lv.%d", weaponName, player.weapon.level),
                 20, Config::SCREEN_HEIGHT - 60, 20, YELLOW);
        DrawText(TextFormat("DMG: %.0f", player.weapon.GetDamage()),
                 20, Config::SCREEN_HEIGHT - 35, 18, WHITE);

        // Active buffs
        int buffY = 140;
        if (player.damageBoostTimer > 0)
        {
            DrawText(TextFormat("DMG BOOST: %.1fs", player.damageBoostTimer), 20, buffY, 18, ORANGE);
            buffY += 25;
        }
        if (player.speedBoostTimer > 0)
        {
            DrawText(TextFormat("SPEED: %.1fs", player.speedBoostTimer), 20, buffY, 18, GREEN);
        }

        // Enemies remaining
        if (!currentRoom->cleared)
        {
            int enemiesLeft = (int)currentRoom->enemies.size();
            DrawText(TextFormat("Enemies: %d", enemiesLeft), Config::SCREEN_WIDTH / 2 - 60, 20, 25, RED);
        }
        else
        {
            DrawText("ROOM CLEARED!", Config::SCREEN_WIDTH / 2 - 100, 20, 30, GOLD);
        }

        // FPS (debug)
        DrawText(TextFormat("FPS: %d", GetFPS()), Config::SCREEN_WIDTH - 100, Config::SCREEN_HEIGHT - 30, 20, LIME);
    }
};

// ============================================================================
// MAIN
// ============================================================================

int main()
{
    srand((unsigned int)time(nullptr));

    InitWindow(Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT, "Endless Dungeon - Roguelike Action");
    SetTargetFPS(Config::TARGET_FPS);

    Game game;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        game.Update(dt);

        BeginDrawing();
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
