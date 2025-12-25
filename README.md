# Endless Dungeon - Roguelike Action Game

A Dead Cells-inspired roguelike action game with dynamic 2D combat, procedural generation, and endless gameplay.

## 📁 Project Structure

```
D:/game/A/
├── raylib/              (raylib library)
├── src/                 (game source code)
│   ├── main.cpp         (main game loop & integration)
│   ├── Config.h         (✨ game balance & settings)
│   ├── GameEnums.h      (✨ all enums & types)
│   ├── Player.h         (✨ player system)
│   ├── Enemy.h          (✨ enemy system with AI)
│   ├── Weapon.h         (✨ weapon system)
│   ├── Item.h           (✨ item & pickup system)
│   └── ParticleSystem.h (✨ visual effects)
├── build/               (compiled executables)
│   └── game.exe
└── Makefile            (build configuration)
```

## 🎮 Game Features

### Core Systems

- **Dynamic Combat**: Fast-paced action with dash, jump, and attack mechanics
- **Procedural Generation**: Endless randomly generated dungeon rooms
- **Enemy AI**: Multiple enemy types with unique behaviors
- **Weapon System**: Upgradeable weapons (Sword, Bow, Spear)
- **Item System**: Health potions, power-ups, and weapon upgrades
- **Particle Effects**: Visual feedback for combat and effects
- **Difficulty Scaling**: Enemies get stronger as you progress

### Controls

- **A/D or Arrow Keys**: Move left/right
- **SPACE or W**: Jump
- **LEFT SHIFT**: Dash (costs stamina, grants invulnerability)
- **LEFT CLICK or J**: Attack
- **ESC**: Pause game

## 🔧 Building & Running

```bash
# Build the game
mingw32-make

# Run the game
mingw32-make run
# or
./build/game.exe

# Clean build files
mingw32-make clean
```

## 🎨 Modular Architecture

The game is designed with extensibility in mind:

### Config.h

Centralized configuration for easy game balance:

- Player stats (speed, jump force, health)
- Combat values (damage, attack speed)
- Difficulty scaling parameters
- Drop rates and spawn chances
- Color themes

### Factory Patterns

Easy addition of new content:

- `WeaponFactory`: Add new weapon types
- `EnemyFactory`: Add new enemy types with custom AI
- `ItemFactory`: Add new items and power-ups

### Extensible Systems

Ready for expansion with commented placeholders:

- Skills system (double jump, wall climb, etc.)
- Boss system (multi-phase bosses)
- Room types (treasure, shop, challenge)
- Environmental hazards
- Inventory system

## 📝 Adding New Content

### Adding a New Weapon

1. Add enum to `GameEnums.h`: `WeaponType::NEW_WEAPON`
2. Add case in `WeaponFactory::GetWeaponStats()`
3. Add visual in `WeaponFactory::GetWeaponColor()`

### Adding a New Enemy

1. Add enum to `GameEnums.h`: `EnemyType::NEW_ENEMY`
2. Add case in `EnemyFactory::GetEnemyStats()`
3. Customize AI in `Enemy::UpdateAI()`

### Adding a New Item

1. Add enum to `GameEnums.h`: `ItemType::NEW_ITEM`
2. Add case in `ItemFactory::GetItemData()`
3. Handle effect in game logic

### Adjusting Difficulty

Edit values in `Config.h`:

- `ENEMY_HEALTH_SCALE_PER_ROOM`: Health multiplier
- `ENEMY_DAMAGE_SCALE_PER_ROOM`: Damage multiplier
- `ITEM_DROP_CHANCE`: Drop rate (0.0-1.0)

## 🎯 Future Expansion Ideas

**Already Structured For:**

- Skill trees and unlockable abilities
- Boss fights with multiple phases
- Different room types (treasure, shop, safe rooms)
- Environmental hazards (spikes, fire, traps)
- More weapon types (dual blades, hammer, whip)
- More enemy types (assassins, mages, flying enemies)
- Persistent upgrades between runs
- Save system
- Multiple characters/classes

## 🐛 Development

The code uses modern C++ with clean architecture:

- Header-only components for easy integration
- Factory patterns for content creation
- Const-correctness for safer code
- Clear separation of concerns
- Extensive comments for guidance

Happy coding! 🎮✨
