# Dungeon Descent

**Enter the dungeon. Choose your weapon. Earn your way out.**

Dungeon Descent is a top-down 2D action dungeon crawler developed in C++ using raylib. The game is inspired by the storyline of *Dungeon Crawler Carl* by Matt Dinniman.

## Gameplay

<p align="center">
  <img src="media/dungeonCombat.gif" width="48%">
  <img src="media/bossBattle.gif" width="48%">
</p>

<p align="center">
  Dungeon Combat &nbsp; | &nbsp; Final Boss Battle
</p>

## Overview

Fight your way through the dungeon, defeat enemies, collect gold, and upgrade your chances of survival through consumable items.

The System AI is charging the Chaos Crystal. Destroy the crystal before it becomes fully charged.

## Game Features

- Multiple dungeon levels and a final boss encounter
- Three weapon choices with unique combat mechanics
- Real-time combat with ability cooldowns and health management
- Unique enemies with different combat behaviors
- Status effects, including poison, freeze, blindness, and strength enhancement
- Consumable inventory and interactive store system

## Technical Implementation

- **Object-Oriented Design:** Modular class architecture utilizing inheritance, polymorphism, and encapsulation for entities, weapons, consumables, and scenes
- **Enemy AI:** State-based behaviors for target detection, pursuit, and combat.
- **Scene Management:** Independent gameplay levels, menus, store, tutorial, and boss encounter.
- **Shader Programming:** Custom GLSL shaders for player status conditions.
- **Animation & Rendering:** Directional sprite animations, camera tracking, and real-time HUD rendering

## Controls

| Input | Action |
|---|---|
| W, A, S, D | Move |
| Mouse Cursor | Aim |
| Left Click | Basic Attack |
| E | Weapon Ability |
| Q | Restore Health |
| R | Quick Dash |
| Number Keys | Use Consumables |
| B | Open/Close Store |
| H | Open/Close Tutorial |
| TAB | Quit Game |

## Weapons

Choose from three weapons, each with a different combat style and ability.

| Weapon | Combat Style |
|---|---|
| Fire Sword | Offensive melee combat and area-of-effect fire attacks |
| Frost Scythe | Crowd control with enemy-freezing abilities |
| Lightning Flail | Fast-paced combat with lightning-based attacks and movement |

## Technologies Used

**C++ · raylib · GLSL · CMake · Git**

## Screenshots

Coming soon!

## Credits

- Developed by Xiyou Liao
- Game framework: raylib
- Game artwork and sprite assets created with AI-assisted image generation
- Music: 
  - *Evening* by Kevin MacLeod
  - *Burnt Spirit* by Kevin MacLeod
  - *Leaving Home* by Kevin MacLeod

---

**Good luck, Descender.**

