# SFML ECS Game Engine

A 2D game engine built with **C++**, **SFML**, and **Dear ImGui**, using the **Entity-Component-System (ECS)** architecture. Includes two playable projects: a Mario-style platformer and a top-down shooter.

## 🎮 Features

- **ECS Architecture**: Clean separation of data (components) and logic (systems)
- **Level Editor**: Built with ImGui — create, edit, and save levels visually
- **Physics**: Gravity, collisions, raycasting for AI visibility
- **Game Systems**:
  - Animation manager with frame control
  - Asset manager (textures, animations, fonts)
  - Input handling, state machines, inventory
  - Shaders, parallax backgrounds, status effects
- **Multi-Scene**: Main menu, overworld map, gameplay, game over

## 🛠️ Projects Included

1. **Mario_Clone**: 2D platformer with double jump, dash, wall jump, and boss battle
2. **ShootBullets**: Top-down shooter with weapon swapping and enemy AI

## 📦 Dependencies

- [SFML 3.0+](https://www.sfml-dev.org/)
- [Dear ImGui](https://github.com/ocornut/imgui)
- [ImGui-SFML](https://github.com/SFML/imgui-sfml)

> 💡 **Note**: These are **not included** in this repo. See [Build Instructions](#-build-instructions).

## 🔧 Build Instructions

### Windows (Visual Studio)

1. Install **SFML** and **ImGui-SFML** (follow their official guides)
2. Clone this repo:
   ```bash
   git clone https://github.com/behradkamyab/sfml-ecs-game-engine.git
   ```
