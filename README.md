# 🏰 Top-Down Dungeon Crawler

> A modular **2D top-down dungeon crawler** built in **C++17** with [Raylib](https://www.raylib.com/), demonstrating professional object-oriented design patterns including abstraction, inheritance, polymorphism, encapsulation, and composition.

---

## 🎮 Gameplay

Fight through procedurally spawned enemies — **Slimes**, **Skeletons**, and a fearsome **Boss** — using melee combat with invincibility frames, an experience/leveling system, and a modular inventory.

### Controls

| Key | Action |
|-----|--------|
| **WASD** / **Arrow Keys** | Move the player |
| **Space** | Attack (melee swing) |
| **E** | Spawn a random enemy |
| **ESC** | Quit |

---

## 🛠️ Building & Running

### Prerequisites

- **CMake 3.16+**
- **C++17** compiler (MSVC, GCC, or Clang)
- Raylib is fetched **automatically** via CMake `FetchContent` — no manual installation needed.

### Build

```bash
# Configure
cmake -B build -S .

# Build
cmake --build build

# Run
./build/DungeonCrawler          # Linux / macOS
.\build\Debug\DungeonCrawler    # Windows
```

---

## 📁 Project Structure

```
Top-Down-Dungeon-Crawler/
├── main.cpp                 # Entry point (minimal — delegates to Game)
├── CMakeLists.txt           # Build config (auto-fetches Raylib)
├── design.md                # Full software design document with UML diagrams
│
├── include/                 # Header files
│   ├── Types.h              # Scoped enum definitions (EntityState, EnemyType, etc.)
│   ├── GameObject.h         # Abstract base class — defines update/draw contract
│   ├── Entity.h             # Abstract entity — health, weapon, combat system
│   ├── Player.h             # Concrete player — input, inventory, XP
│   ├── Enemy.h              # Concrete enemy — AI, detection, chase behavior
│   ├── Weapon.h             # Weapon component (composition)
│   ├── Item.h               # Item value type
│   ├── Inventory.h          # Inventory container
│   └── Game.h               # Engine controller — game loop, collisions, HUD
│
└── src/                     # Implementation files
    ├── Entity.cpp           # Shared combat logic (takeDamage, heal, attack)
    ├── Player.cpp           # Input handling, movement, rendering
    ├── Enemy.cpp            # AI behavior, type-based stats
    └── Game.cpp             # Game loop, collision detection, HUD rendering
```

---

## 📐 Architecture — OOP Pillars

The codebase is organized around a clean **engine-based architecture** with a four-layer dependency hierarchy:

```
main.cpp  →  Game (Engine)  →  Player / Enemy (Entities)  →  GameObject (Abstraction)
```

### Class Hierarchy

```
GameObject              ← Abstract base (pure virtual update/draw)
  └── Entity            ← Abstract entity (health, weapon, combat)
       ├── Player       ← Concrete (input, inventory, XP/leveling)
       └── Enemy        ← Concrete (AI, detection, chase, attack)
```

### 1. Abstraction

`GameObject` defines a **pure virtual interface** — every game object *must* implement `update()` and `draw()`. The Game loop calls these through base pointers without knowing the concrete type.

### 2. Inheritance

`Entity` extends `GameObject` with shared combat mechanics (health, damage, invincibility frames). `Player` and `Enemy` inherit from `Entity`, each adding their specific behavior.

### 3. Polymorphism

The Game stores all objects in a single `vector<unique_ptr<GameObject>>`. Each frame, `obj->update(dt)` and `obj->draw()` use **dynamic dispatch** via the C++ vtable to call the correct override at runtime.

### 4. Encapsulation

Health is never modified directly — it flows through `takeDamage()` and `heal()`, enforcing the invariant `0 ≤ health ≤ maxHealth`. Member variables are `protected`/`private` with controlled access.

### 5. Composition

Entities **own** weapons via `unique_ptr<Weapon>` (composition, not inheritance). Players **own** an `Inventory` object. This follows the "composition over inheritance" principle.

---

## 🔑 Key C++ Concepts

| Concept | Where to Look |
|---------|---------------|
| `virtual` / `override` | `GameObject.h`, `Player.h`, `Enemy.h` |
| Pure virtual (`= 0`) | `GameObject.h` |
| `std::unique_ptr` / RAII | `Game.h`, `Entity.h` |
| `enum class` | `Types.h` |
| `std::move` | `Game.cpp` (spawnEnemy, init) |
| `dynamic_cast` | `Game.cpp` (collision detection) |
| Erase-remove idiom | `Game.cpp` (removeInactiveObjects) |
| Virtual destructor | `GameObject.h` |

---

## 📊 Design Documentation

The full software design document is available in [**`design.md`**](design.md). It includes 8 Mermaid diagrams with detailed explanations:

| # | Diagram | Description |
|---|---------|-------------|
| 1 | **Class Diagram** | Complete class hierarchy with attributes, methods, and relationships (inheritance, composition, aggregation, dependency) |
| 2 | **Sequence Diagram — Game Loop** | Frame-by-frame interaction flow: Input → Update → Draw with virtual dispatch |
| 3 | **Sequence Diagram — Combat Flow** | Full attack sequence: keypress → damage calculation → XP/level-up |
| 4 | **Activity Diagram — Enemy AI** | Three-state decision tree: Idle → Chase → Attack based on detection radius |
| 5 | **Activity Diagram — Player Input** | WASD movement with diagonal normalization and attack state protection |
| 6 | **State Diagram — Entity States** | Finite state machine: Idle ↔ Moving ↔ Attacking → Dead |
| 7 | **Component Diagram** | Four-layer file/module architecture with dependency flow |
| 8 | **Object Diagram — Runtime Snapshot** | Memory layout after `Game::init()` showing `unique_ptr` ownership |

### Design Patterns Used

| Pattern | Where | Purpose |
|---------|-------|---------|
| **Template Method** | `Game::run()` | Fixed algorithm skeleton (init → loop → cleanup) |
| **Polymorphic Collection** | `vector<unique_ptr<GameObject>>` | Heterogeneous storage with vtable dispatch |
| **Factory Method** | `Game::spawnEnemy()` | Encapsulated object creation and ownership transfer |
| **State Pattern** | `EntityState` enum | Behavior switching based on current state |
| **Composition over Inheritance** | Entity→Weapon, Player→Inventory | Flexible assembly without deep hierarchies |
| **RAII** | `unique_ptr` everywhere | Automatic resource cleanup, zero manual `delete` |

---

## 📄 License

This project is for educational/demonstration purposes.
