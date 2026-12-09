# Arena Survivor — Game Design Document

**Version:** 1.0  
**Genre:** 2D top-down arena survival shooter  
**Platform:** Windows 10/11  
**Target resolution:** 1280 × 720  
**Technology:** C++17, Raylib, CMake

## 1. Game concept

Arena Survivor is a single-player 2D survival shooter. The player is placed in an arena while enemies continuously enter from its four edges and pursue them. The player moves around the arena, aims with the mouse, and shoots to survive for as long as possible.

The game uses an **endless wave structure**. Each new wave increases the pressure through more enemies and gradually stronger opponents. A run ends when the player's health reaches zero. There is no final boss or victory ending in version 1.0.

## 2. Core gameplay loop

1. Start a new run.
2. Enemies spawn just outside the arena edges.
3. Move to avoid enemies using WASD.
4. Aim with the mouse and shoot with the left mouse button.
5. Defeat enemies to earn points.
6. Survive increasingly difficult waves.
7. When health reaches zero, show the Game Over screen and final run statistics.
8. Restart or return to the main menu.

## 3. Player controls and rules

| Input | Action |
|---|---|
| W / A / S / D | Move up / left / down / right |
| Mouse | Aim toward cursor |
| Left mouse button | Fire toward cursor |
| Escape | Pause / resume |

The player has a health value. Contact with enemies causes damage. After taking damage, the player receives a brief invulnerability period to prevent multiple immediate hits while overlapping an enemy. The player cannot move outside the arena boundaries.

## 4. Enemy archetypes

- **Basic chaser:** Balanced health and movement speed; continuously pursues the player.
- **Fast enemy:** Moves quickly but has low health, creating pressure through speed.
- **Tank enemy:** Moves slowly, has high health and takes multiple shots to defeat.

All three enemy types use straightforward pursuit behaviour. Their initial stats will be tuned during playtesting.

## 5. Waves and difficulty

Waves continue indefinitely until the player dies. Difficulty increases gradually through:

- Increasing the number of enemies in each wave.
- Shortening spawn intervals where appropriate.
- Gradually scaling enemy health and movement speed.
- Introducing stronger enemy archetypes in later waves.

The wave system should avoid sudden unfair difficulty spikes. Exact spawn counts, intervals and stat-scaling values will be tuned during implementation and playtesting.

## 6. Scoring and run statistics

Defeating enemies awards points. The game tracks:

- Current score.
- Current wave.
- Survival time.
- Final score and run statistics after death.

Score values and enemy-specific rewards will be tuned during implementation.

## 7. Visual and audio direction

**Visual perspective:** Top-down, viewed from above. Use a clean, readable arcade style. During early development, use simple geometric placeholders; replace them later with sprites and modest effects. The player, enemy types, bullets and arena boundaries must remain easy to distinguish during busy combat.

**Audio:** Include shooting, hit, enemy-death and player-damage sound effects, plus background music. Use assets whose licences permit inclusion in a free downloadable game and record required credits.

## 8. Version 1.0 scope

### Included

- Player movement, mouse aiming and shooting.
- Projectiles and firing cooldown.
- Three enemy archetypes and edge spawning.
- Enemy pursuit, collision and combat.
- Player health, damage and temporary post-hit invulnerability.
- Endless waves with gradually increasing difficulty.
- Score and survival-time tracking.
- Main menu, pause/resume, settings, HUD, Game Over and restart.
- Readable 2D visuals, basic effects, sound effects and background music.
- Windows Release build packaged as a ZIP and published free on itch.io with optional donations.

### Explicitly excluded from version 1.0

- Multiplayer.
- Online leaderboards.
- Cloud saves.
- Controller support.
- Complex inventory or skill trees.
- Multiple playable characters.
- Procedurally generated maps.
- A final boss or victory ending.

These features are deferred unless a core requirement makes a scope change necessary. Any proposed change should be considered deliberately rather than added during implementation by default.

## 9. Development objective

Deliver a complete, stable and enjoyable small game that players can download and run on Windows. Prioritize a satisfying core gameplay loop and a reliable release over adding optional features.
