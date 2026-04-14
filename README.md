# Echoes of the Last Signal

A production-ready 2D sci-fi action/exploration game framework built with SDL2 and modern C++.

## Features

- **Modular ECS Architecture** - Clean separation of components, entities, and systems
- **Procedural Level Generation** - Cellular automata caves, room-based dungeons, Perlin terrain
- **Behavior Tree AI** - Enemies with patrol, chase, and attack behaviors
- **Lua Scripting** - Full scripting API for game logic and events
- **In-Game Level Editor** - Edit tiles, place entities, save/load levels
- **Signal Vision Mechanic** - Unique gameplay feature for detecting hidden elements

## Build Instructions

### Prerequisites

```bash
# Ubuntu/Debian
sudo apt-get install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev liblua5.3-dev

# Arch Linux
sudo pacman -S sdl2 sdl2_image sdl2_ttf sdl2_mixer lua

# macOS
brew install sdl2 sdl2_image sdl2_ttf sdl2_mixer lua
```

### Build

```bash
cd game
mkdir build && cd build
cmake ..
make -j$(nproc)
./EchoesOfTheLastSignal
```

## Controls

| Key | Action |
|-----|--------|
| WASD / Arrows | Move |
| Shift | Sprint |
| F | Toggle Signal Vision |
| Tab | Toggle Level Editor |
| Escape | Quit |

### Level Editor Controls

| Key | Action |
|-----|--------|
| Mouse Click | Place tile |
| Right Click | Pick tile type |
| 1-4 | Select tile type |
| Ctrl+S | Save level |
| Ctrl+O | Load level |
| E | Exit editor |

## Project Structure

```
game/
├── CMakeLists.txt          # Build configuration
├── src/
│   ├── main.cpp            # Entry point
│   ├── core/               # Engine core (Game, Timer, Logger, Events)
│   ├── ecs/                # Entity Component System
│   ├── input/              # Input handling
│   ├── render/             # Rendering, Camera, Textures
│   ├── world/              # Level generation, Perlin noise
│   ├── ai/                 # Behavior trees, Enemy AI
│   ├── scripting/          # Lua integration
│   ├── audio/              # Sound effects and music
│   ├── editor/             # In-game level editor
│   └── game/               # Game-specific systems
├── scripts/                # Lua scripts
└── assets/                 # Sprites, sounds (create this folder)
```

## Architecture Overview

### Core Systems
- **Game Loop** - Manages states, timing, and rendering
- **Event System** - Decoupled communication between systems
- **Logger** - Centralized logging with levels

### ECS
- **Components** - Pure data (Transform, Render, Physics, Health, AI, Script)
- **Entities** - Unique IDs with component collections
- **Systems** - Logic processors (Movement, Render, Physics)

### AI System
Behavior trees with four node types:
- Selector (tries children until success)
- Sequence (runs children until failure)
- Condition (boolean check)
- Action (performs behavior)

### Level Generation
Three algorithms available:
1. **Cellular Automata** - Smooth cave-like structures
2. **Room-Based** - Roguelike corridors and rooms
3. **Perlin Terrain** - Natural-looking landscapes

## Extending the Engine

### Adding a Component
```cpp
struct MyComponent : Component {
    int value;
    float timer;
};
```

### Adding a System
```cpp
class MySystem : public System {
    void update(float dt) override {
        auto entities = EntityManager::instance().getEntitiesWithComponent<MyComponent>();
        // Process entities
    }
    void render(SDL_Renderer* r) override {}
};
```

### Lua Script Example
```lua
function onUpdate(entity, dt)
    local x, y = Entity.getPosition(entity)
    Entity.setVelocity(entity, 100, 0)
end
```

## Network Architecture (Design Notes)

For future multiplayer implementation:

1. **Entity Sync Model**
   - Server authoritative state
   - Client-side prediction for player
   - Entity interpolation for other players

2. **Data to Sync**
   - Position/velocity (high frequency)
   - Animation state (medium frequency)
   - Health/inventory (low frequency)

3. **Prediction/Lag Compensation**
   - Client predicts movement locally
   - Server reconciles and corrects
   - Rubber-banding prevention via interpolation

## License

MIT License - Use freely for personal and commercial projects.
