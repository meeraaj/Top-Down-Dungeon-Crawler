# Dungeon Crawler — Software Design Document

> This document provides a visual and written explanation of the architecture
> of the **2D Top-Down Dungeon Crawler** built in C++ with Raylib.
> Each section contains a **Mermaid diagram** followed by a detailed explanation.

---

## Table of Contents

1. [Class Diagram](#1-class-diagram)
2. [Sequence Diagram — Game Loop](#2-sequence-diagram--game-loop)
3. [Sequence Diagram — Combat Flow](#3-sequence-diagram--combat-flow)
4. [Activity Diagram — Enemy AI](#4-activity-diagram--enemy-ai)
5. [Activity Diagram — Player Input](#5-activity-diagram--player-input)
6. [State Diagram — Entity States](#6-state-diagram--entity-states)
7. [Component Diagram](#7-component-diagram)
8. [Object Diagram — Runtime Snapshot](#8-object-diagram--runtime-snapshot)

---

## 1. Class Diagram

This diagram shows every class in the project, its attributes, methods,
and the relationships (inheritance, composition, dependency) between them.

```mermaid
classDiagram
    direction TB

    class GameObject {
        <<abstract>>
        #Vector2 m_position
        #bool m_active
        +~GameObject()* virtual
        +update(float deltaTime)* void
        +draw()* void
        +isActive() bool
        +getPosition() Vector2
        +setPosition(Vector2 pos) void
        +setActive(bool active) void
    }

    class Entity {
        <<abstract>>
        #int m_maxHealth
        #int m_health
        #float m_speed
        #Vector2 m_velocity
        #EntityState m_state
        #unique_ptr~Weapon~ m_equippedWeapon
        #float m_attackTimer
        #float m_attackCooldown
        #float m_invincibilityTimer
        #float INVINCIBILITY_DURATION$
        +Entity(Vector2, int, float)
        +takeDamage(int amount) void
        +heal(int amount) void
        +attack() void
        +equipWeapon(unique_ptr~Weapon~) void
        +getEquippedWeapon() const Weapon*
        +isAlive() bool
        +isInvincible() bool
        +getHealth() int
        +getMaxHealth() int
        +getSpeed() float
        +getState() EntityState
        +getVelocity() Vector2
    }

    class Player {
        -Inventory m_inventory
        -int m_level
        -int m_experience
        -int m_xpToNextLevel
        -float PLAYER_SIZE$
        +Player(Vector2)
        +update(float deltaTime) void
        +draw() void
        +handleInput() void
        +addItem(const Item&) void
        +getInventory() const Inventory&
        +gainExperience(int xp) void
        +getLevel() int
        +getExperience() int
    }

    class Enemy {
        -EnemyType m_type
        -float m_detectionRadius
        -float m_attackRange
        -Vector2 m_targetPosition
        -float ENEMY_SIZE$
        +Enemy(Vector2, EnemyType)
        +update(float deltaTime) void
        +draw() void
        +chaseTarget(Vector2, float) void
        +setTargetPosition(Vector2) void
        +getEnemyType() EnemyType
        -applyTypeStats() void
    }

    class Weapon {
        -string m_name
        -int m_damage
        -float m_range
        -float m_cooldown
        -WeaponType m_type
        +Weapon(string, int, float, float, WeaponType)
        +getName() const string&
        +getDamage() int
        +getRange() float
        +getCooldown() float
        +getType() WeaponType
    }

    class Item {
        -string m_name
        -string m_description
        -ItemType m_type
        +Item(string, string, ItemType)
        +getName() const string&
        +getDescription() const string&
        +getType() ItemType
    }

    class Inventory {
        -vector~Item~ m_items
        -int m_capacity
        +Inventory(int capacity)
        +addItem(const Item&) bool
        +removeItem(int index) void
        +getItem(int index) const Item&
        +isFull() bool
        +getSize() int
        +getCapacity() int
    }

    class Game {
        -vector~unique_ptr~GameObject~~ m_gameObjects
        -Player* m_playerRef
        -bool m_running
        -int m_screenWidth
        -int m_screenHeight
        -const char* m_title
        +Game(int, int, const char*)
        +~Game()
        +run() void
        -init() void
        -processInput() void
        -update(float) void
        -draw() void
        -cleanup() void
        -spawnEnemy(EnemyType, Vector2) void
        -checkCollisions() void
        -removeInactiveObjects() void
        -drawHUD() void
    }

    class EntityState {
        <<enumeration>>
        Idle
        Moving
        Attacking
        Dead
    }

    class EnemyType {
        <<enumeration>>
        Slime
        Skeleton
        Boss
    }

    class WeaponType {
        <<enumeration>>
        Sword
        Bow
        Staff
    }

    class ItemType {
        <<enumeration>>
        HealthPotion
        Key
        Treasure
    }

    GameObject <|-- Entity : Inheritance
    Entity <|-- Player : Inheritance
    Entity <|-- Enemy : Inheritance
    Entity *-- Weapon : Composition (owns via unique_ptr)
    Player *-- Inventory : Composition (owns)
    Inventory o-- Item : Aggregation (stores copies)
    Game *-- GameObject : Composition (owns via unique_ptr vector)
    Game ..> Player : Dependency (observer ptr)
    Game ..> Enemy : Dependency (dynamic_cast)
    Entity ..> EntityState : Uses
    Enemy ..> EnemyType : Uses
    Weapon ..> WeaponType : Uses
    Item ..> ItemType : Uses
```

### Explanation

| Relationship | From → To | Type | Why |
|---|---|---|---|
| `GameObject → Entity` | Inheritance | Entity **is-a** GameObject and inherits the `update()`/`draw()` contract (pure virtual). |
| `Entity → Player / Enemy` | Inheritance | Both are concrete entities that override `update()` and `draw()` (polymorphism). |
| `Entity → Weapon` | Composition | Entity **has-a** Weapon via `std::unique_ptr`. The Entity exclusively owns the weapon; when the Entity is destroyed, the Weapon is too (RAII). |
| `Player → Inventory` | Composition | Player **has-a** Inventory as a private member. Responsibilities are separated: Player handles combat, Inventory handles storage. |
| `Inventory → Item` | Aggregation | Inventory stores **copies** of Items in a `std::vector<Item>`. Items are value types. |
| `Game → GameObject` | Composition | Game owns all GameObjects in a `vector<unique_ptr<GameObject>>`. The Game is the single owner; destruction is automatic. |
| `Game ··> Player` | Dependency | Game holds a **non-owning raw pointer** (`m_playerRef`) for HUD queries and collision checks. |
| `Game ··> Enemy` | Dependency | Game uses `dynamic_cast` during collision detection to identify enemies. |

**OOP Pillars Demonstrated:**
- **Abstraction:** `GameObject` defines a pure-virtual interface (`update`, `draw`).
- **Inheritance:** `Entity` extends `GameObject`; `Player`/`Enemy` extend `Entity`.
- **Polymorphism:** The Game loop calls `obj->update()` / `obj->draw()` on `unique_ptr<GameObject>` — dynamic dispatch selects the correct override at runtime.
- **Encapsulation:** Health is never modified directly; it is mutated only through `takeDamage()` and `heal()`, preserving the invariant `0 ≤ health ≤ maxHealth`.

---

## 2. Sequence Diagram — Game Loop

Shows the frame-by-frame interaction between `main()`, `Game`, and the polymorphic game objects during one iteration of the game loop.

```mermaid
sequenceDiagram
    participant Main as main()
    participant G as Game
    participant Objs as GameObjects Vector
    participant P as Player
    participant E as Enemy

    Main->>G: Game game(1024, 768, "...")
    Main->>G: game.run()
    activate G

    G->>G: init()
    Note over G: InitWindow(), create Player,<br/>spawn 5 Enemies

    loop Every Frame (while !WindowShouldClose)
        G->>G: deltaTime = GetFrameTime()

        rect rgb(50, 50, 80)
            Note over G: Phase 1 — Input
            G->>G: processInput()
            Note over G: Check ESC (quit),<br/>Check E (spawn enemy)
        end

        rect rgb(50, 80, 50)
            Note over G: Phase 2 — Update
            G->>G: update(deltaTime)
            G->>Objs: Set enemy target positions
            loop For each obj in m_gameObjects
                G->>P: obj->update(dt) [virtual dispatch]
                P->>P: handleInput() → apply velocity
                G->>E: obj->update(dt) [virtual dispatch]
                E->>E: AI: detect → chase → attack
            end
            G->>G: checkCollisions()
            G->>G: removeInactiveObjects()
        end

        rect rgb(80, 50, 50)
            Note over G: Phase 3 — Draw
            G->>G: draw()
            G->>G: BeginDrawing() + ClearBackground()
            loop For each obj in m_gameObjects
                G->>P: obj->draw() [virtual dispatch]
                G->>E: obj->draw() [virtual dispatch]
            end
            G->>G: drawHUD()
            G->>G: EndDrawing()
        end
    end

    G->>G: cleanup()
    Note over G: CloseWindow()
    deactivate G
    G-->>Main: return
```

### Explanation

The game follows the classic **Input → Update → Draw** loop pattern:

1. **Input Phase:** `processInput()` checks for global keys (ESC to quit, E to spawn). Player-specific keys (WASD, Space) are handled inside `Player::handleInput()` during the update phase.
2. **Update Phase:** The polymorphic loop iterates over `m_gameObjects`. Each `obj->update(dt)` call triggers **dynamic dispatch** — the C++ vtable routes the call to `Player::update()` or `Enemy::update()` depending on the runtime type. After updates, collisions are checked and dead objects are removed.
3. **Draw Phase:** Similarly, `obj->draw()` uses virtual dispatch. Each object renders itself. The HUD overlay is drawn last.

This architecture means adding a new entity type (e.g., `Projectile`) requires **zero changes** to the Game loop — just create a new subclass of `GameObject`.

---

## 3. Sequence Diagram — Combat Flow

Shows what happens when the Player presses SPACE to attack and hits a nearby Enemy.

```mermaid
sequenceDiagram
    participant KB as Keyboard
    participant P as Player
    participant E as Entity (base)
    participant W as Weapon
    participant G as Game
    participant En as Enemy

    KB->>P: IsKeyPressed(KEY_SPACE)
    P->>E: attack()
    E->>W: getCooldown()
    W-->>E: 0.4f
    Note over E: m_state = Attacking<br/>m_attackTimer = 0.4f

    G->>G: checkCollisions()
    G->>P: getState() → Attacking
    G->>W: getRange() → 55.0f
    G->>En: getPosition()
    Note over G: Calculate distance²<br/>between centers

    alt distance² ≤ range²
        G->>En: takeDamage(15)
        En->>En: m_health -= 15<br/>m_invincibilityTimer = 0.8f
        alt enemy health ≤ 0
            Note over En: m_state = Dead<br/>m_active = false
            G->>P: gainExperience(25)
            P->>P: m_experience += 25
            alt experience ≥ xpToNextLevel
                Note over P: Level Up!<br/>m_maxHealth += 10<br/>Full heal
            end
        end
    else distance² > range²
        Note over G: No hit — enemy too far
    end
```

### Explanation

1. Player presses **SPACE** → `Player::handleInput()` calls inherited `Entity::attack()`.
2. `Entity::attack()` checks if the weapon cooldown has elapsed. If yes, sets state to `Attacking` and starts the cooldown timer.
3. `Game::checkCollisions()` runs every frame. It checks if the Player is in `Attacking` state, gets the weapon's range, and calculates the squared distance to each enemy.
4. If the enemy is within range, `Enemy::takeDamage()` is called. The base `Entity::takeDamage()` reduces HP, activates **invincibility frames** (0.8s), and if HP hits zero, marks the entity as dead.
5. On kill, the Player receives XP, and may **level up** (gaining +10 max HP and full heal).

---

## 4. Activity Diagram — Enemy AI

Shows the decision-making flow inside `Enemy::update()` each frame.

```mermaid
flowchart TD
    A([Enemy::update called]) --> B{isAlive?}
    B -- No --> Z([Return — do nothing])
    B -- Yes --> C[Tick attack cooldown timer]
    C --> D[Tick invincibility timer]
    D --> E[Calculate distance to Player]

    E --> F{distance ≤ detectionRadius?}

    F -- No --> G[Set velocity to 0,0]
    G --> H[Set state = Idle]
    H --> I([Clamp to screen bounds])

    F -- Yes --> J{distance ≤ attackRange?}

    J -- Yes --> K[Set velocity to 0,0]
    K --> L[Call attack]
    L --> M{Weapon equipped AND<br/>cooldown elapsed?}
    M -- Yes --> N[Set state = Attacking<br/>Reset cooldown timer]
    M -- No --> O[Stay in current state]
    N --> I
    O --> I

    J -- No --> P[chaseTarget]
    P --> Q[Normalize direction to Player]
    Q --> R[Move position by speed × dt]
    R --> S[Set state = Moving]
    S --> I
```

### Explanation

The Enemy AI is a simple **three-state machine** evaluated every frame:

| Condition | Behavior |
|---|---|
| Player **outside** detection radius | Enemy stays **Idle** (does nothing). |
| Player **inside** detection radius but **outside** attack range | Enemy **chases** the player by moving toward them at its configured speed. |
| Player **inside** attack range | Enemy **stops moving** and triggers `attack()`. Attack only fires if the weapon cooldown has elapsed. |

Each enemy type has different radii configured by `applyTypeStats()`:
- **Slime:** Detection 120px, Attack 25px, Speed 60
- **Skeleton:** Detection 180px, Attack 35px, Speed 90
- **Boss:** Detection 200px, Attack 45px, Speed 40

---

## 5. Activity Diagram — Player Input

Shows how `Player::handleInput()` and `Player::update()` process keyboard input.

```mermaid
flowchart TD
    A([Player::update called]) --> B{isAlive?}
    B -- No --> Z([Return])
    B -- Yes --> C[handleInput]

    C --> D[Reset velocity to 0,0]
    D --> E{W or UP pressed?}
    E -- Yes --> F["velocity.y = -1"]
    E -- No --> G{S or DOWN pressed?}
    F --> G
    G -- Yes --> H["velocity.y = +1"]
    G -- No --> I{A or LEFT pressed?}
    H --> I
    I -- Yes --> J["velocity.x = -1"]
    I -- No --> K{D or RIGHT pressed?}
    J --> K
    K -- Yes --> L["velocity.x = +1"]
    K -- No --> M[Normalize velocity vector]
    L --> M

    M --> N{SPACE pressed?}
    N -- Yes --> O[Call attack]
    N -- No --> P{State is NOT Attacking?}
    O --> P

    P -- Yes --> Q{velocity length > 0?}
    P -- No --> AA[Keep Attacking state]
    Q -- Yes --> R[State = Moving]
    Q -- No --> S[State = Idle]

    R --> T[Apply velocity × speed × dt]
    S --> T
    AA --> T
    T --> U[Clamp position to screen]
    U --> V[Tick attack cooldown]
    V --> W{Timer expired AND<br/>state is Attacking?}
    W -- Yes --> X[State = Idle]
    W -- No --> Y[Tick invincibility timer]
    X --> Y
    Y --> Z2([Done])
```

### Explanation

Key design decisions visible in this flow:

1. **Diagonal normalization:** When moving diagonally (e.g., W+D), the raw velocity vector has length √2. The code normalizes it to length 1 so diagonal movement isn't 41% faster.
2. **Attack state protection:** The movement state (`Moving`/`Idle`) is only set when the entity is **not** currently attacking. Without this guard, the Attacking state would be overwritten on the next frame — making attacks last only 1/60th of a second.
3. **Cooldown-based attack end:** The attack state persists until `m_attackTimer` reaches zero (weapon cooldown duration), giving the collision system enough frames to detect hits.

---

## 6. State Diagram — Entity States

Shows the finite state machine that governs every Entity (Player and Enemy).

```mermaid
stateDiagram-v2
    [*] --> Idle : Entity created

    Idle --> Moving : Velocity > 0<br/>(Player: WASD pressed)<br/>(Enemy: target detected)
    Idle --> Attacking : attack() called<br/>(Player: SPACE pressed)<br/>(Enemy: target in range)

    Moving --> Idle : Velocity = 0<br/>(Player: keys released)<br/>(Enemy: target lost)
    Moving --> Attacking : attack() called

    Attacking --> Idle : Attack timer expires
    Attacking --> Dead : HP reaches 0

    Idle --> Dead : HP reaches 0
    Moving --> Dead : HP reaches 0

    Dead --> [*] : Object removed by<br/>removeInactiveObjects()

    state Dead {
        [*] --> MarkedInactive
        MarkedInactive : m_active = false
        MarkedInactive : Erased from vector next frame
    }
```

### Explanation

| State | Behavior |
|---|---|
| **Idle** | Default state. No movement, no attack. Player shows SKYBLUE, enemies show their type color. |
| **Moving** | Entity has non-zero velocity. Player responds to WASD; enemies chase the player. |
| **Attacking** | Triggered by `Entity::attack()`. Lasts for the weapon's cooldown duration. Player turns GOLD and shows a yellow range circle. Enemies flash RED. Collision system checks for hits only in this state. |
| **Dead** | Health reached 0 via `takeDamage()`. `m_active` is set to `false`. The `Game::removeInactiveObjects()` method uses the erase-remove idiom to delete the object from the vector, and `unique_ptr` automatically frees the memory (RAII). |

**Invincibility frames** are orthogonal to this state machine. After taking damage, `m_invincibilityTimer` is set to 0.8 seconds. During this window, further `takeDamage()` calls are ignored. The Player blinks white to provide visual feedback.

---

## 7. Component Diagram

Shows the high-level file/module structure and their dependencies.

```mermaid
---
id: 5087d016-0d77-4245-8624-ff1025bf37aa
---
flowchart TB
    subgraph Entry["Entry Point"]
        MAIN["main.cpp"]
    end

    subgraph Engine["Engine Layer"]
        GAME_H["Game.h"]
        GAME_CPP["Game.cpp"]
    end

    subgraph Core["Core Abstractions"]
        GO_H["GameObject.h"]
        ENTITY_H["Entity.h"]
        ENTITY_CPP["Entity.cpp"]
        TYPES_H["Types.h"]
    end

    subgraph Entities["Concrete Entities"]
        PLAYER_H["Player.h"]
        PLAYER_CPP["Player.cpp"]
        ENEMY_H["Enemy.h"]
        ENEMY_CPP["Enemy.cpp"]
    end

    subgraph Items["Item System"]
        ITEM_H["Item.h"]
        WEAPON_H["Weapon.h"]
        INV_H["Inventory.h"]
    end

    subgraph External["External Library"]
        RAYLIB["Raylib (raylib.h, raymath.h)"]
    end

    MAIN --> GAME_H
    GAME_H --> GO_H
    GAME_H --> PLAYER_H
    GAME_H --> ENEMY_H
    GAME_H --> TYPES_H
    GAME_CPP --> RAYLIB

    GO_H --> RAYLIB
    ENTITY_H --> GO_H
    ENTITY_H --> WEAPON_H
    ENTITY_H --> TYPES_H

    PLAYER_H --> ENTITY_H
    PLAYER_H --> INV_H
    PLAYER_CPP --> RAYLIB

    ENEMY_H --> ENTITY_H
    ENEMY_H --> TYPES_H
    ENEMY_CPP --> RAYLIB

    INV_H --> ITEM_H
    ITEM_H --> TYPES_H
    WEAPON_H --> TYPES_H
```

### Explanation

The codebase is organized into **four layers**:

| Layer | Files | Responsibility |
|---|---|---|
| **Entry Point** | `main.cpp` | Creates a `Game` object and calls `run()`. Minimal code. |
| **Engine** | `Game.h/cpp` | Window management, game loop, collision detection, HUD rendering, object lifecycle. |
| **Core Abstractions** | `GameObject.h`, `Entity.h/cpp`, `Types.h` | Abstract base classes defining the polymorphic interface. `Types.h` provides scoped enums. |
| **Concrete Entities** | `Player.h/cpp`, `Enemy.h/cpp` | Final classes with specific behavior (input, AI, rendering). |
| **Item System** | `Item.h`, `Weapon.h`, `Inventory.h` | Header-only value types. No `.cpp` files needed — all logic is inline. |

**Dependency flow is top-down:** `main` depends on `Game`, `Game` depends on entities, entities depend on core abstractions. No circular dependencies exist.

---

## 8. Object Diagram — Runtime Snapshot

Shows the actual objects in memory after `Game::init()` completes.

```mermaid
flowchart TB
    subgraph GameInstance["game : Game"]
        direction TB
        GS["m_screenWidth = 1024<br/>m_screenHeight = 768<br/>m_running = true"]

        subgraph Vector["m_gameObjects : vector of unique_ptr"]
            direction LR
            UP0["unique_ptr[0]"]
            UP1["unique_ptr[1]"]
            UP2["unique_ptr[2]"]
            UP3["unique_ptr[3]"]
            UP4["unique_ptr[4]"]
            UP5["unique_ptr[5]"]
        end
    end

    subgraph P1["Player"]
        PP["pos=(512, 384)<br/>HP=100/100<br/>speed=200<br/>level=1, xp=0"]
        subgraph PW["Weapon (owned)"]
            PWD["Rusty Sword<br/>DMG=15, Range=55<br/>Cooldown=0.4s"]
        end
        subgraph PI["Inventory"]
            PID["capacity=20<br/>items=0"]
        end
    end

    subgraph E1["Enemy : Slime"]
        E1D["pos=(150, 150)<br/>HP=30/30, speed=60<br/>detect=120, atk=25"]
        subgraph E1W["Weapon"]
            E1WD["Slime Touch<br/>DMG=5"]
        end
    end

    subgraph E2["Enemy : Slime"]
        E2D["pos=(700, 200)<br/>HP=30/30, speed=60"]
    end

    subgraph E3["Enemy : Skeleton"]
        E3D["pos=(300, 500)<br/>HP=50/50, speed=90<br/>detect=180, atk=35"]
        subgraph E3W["Weapon"]
            E3WD["Bone Club<br/>DMG=12"]
        end
    end

    subgraph E4["Enemy : Skeleton"]
        E4D["pos=(800, 400)<br/>HP=50/50, speed=90"]
    end

    subgraph E5["Enemy : Boss"]
        E5D["pos=(500, 100)<br/>HP=120/120, speed=40<br/>detect=200, atk=45"]
        subgraph E5W["Weapon"]
            E5WD["Dark Cleave<br/>DMG=8"]
        end
    end

    UP0 -.->|"owns"| P1
    UP1 -.->|"owns"| E1
    UP2 -.->|"owns"| E2
    UP3 -.->|"owns"| E3
    UP4 -.->|"owns"| E4
    UP5 -.->|"owns"| E5

    GameInstance -.->|"m_playerRef (observer)"| P1
```

### Explanation

After initialization, the `Game` object contains a vector of 6 `unique_ptr<GameObject>` entries:

| Index | Runtime Type | Key Stats |
|---|---|---|
| 0 | `Player` | HP 100, Speed 200, Rusty Sword (DMG 15, Range 55) |
| 1 | `Enemy (Slime)` | HP 30, Speed 60, Slime Touch (DMG 5) |
| 2 | `Enemy (Slime)` | HP 30, Speed 60, Slime Touch (DMG 5) |
| 3 | `Enemy (Skeleton)` | HP 50, Speed 90, Bone Club (DMG 12) |
| 4 | `Enemy (Skeleton)` | HP 50, Speed 90, Bone Club (DMG 12) |
| 5 | `Enemy (Boss)` | HP 120, Speed 40, Dark Cleave (DMG 8) |

**Memory ownership:** Each `unique_ptr` exclusively owns its pointed-to object. `m_playerRef` is a **non-owning observer pointer** — it does not participate in ownership or deletion. When an enemy dies, its `unique_ptr` is erased from the vector, and the destructor chain runs automatically (`Enemy → Entity → GameObject`), cleaning up the `Weapon` unique_ptr along the way. This is **RAII** in action — zero manual `delete` calls in the entire codebase.

---

## Design Patterns Summary

| Pattern | Where Used | Purpose |
|---|---|---|
| **Template Method** | `Game::run()` calls `init → loop → cleanup` | Fixed algorithm skeleton with overridable steps |
| **Polymorphic Collection** | `vector<unique_ptr<GameObject>>` | Store heterogeneous objects, dispatch via vtable |
| **Factory Method** | `Game::spawnEnemy()` | Encapsulates object creation and ownership transfer |
| **State Pattern (implicit)** | `EntityState` enum + behavior switches | Entity behavior changes based on current state |
| **Composition over Inheritance** | Entity has-a Weapon, Player has-a Inventory | Flexible object assembly without deep hierarchies |
| **RAII** | `unique_ptr` everywhere | Automatic resource cleanup, no memory leaks |
| **Observer (lightweight)** | `m_playerRef` raw pointer | Non-owning reference for cross-object queries |
