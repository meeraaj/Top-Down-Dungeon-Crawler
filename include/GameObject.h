#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "raylib.h"

// ============================================================================
// GameObject.h — Abstract base class for ALL objects in the game world.
//
// ╔══════════════════════════════════════════════════════════════════════╗
// ║  ABSTRACTION (OOP Pillar #1)                                       ║
// ║                                                                    ║
// ║  This class defines a CONTRACT that all game objects must follow:  ║
// ║    • update(float deltaTime) — advance your state each frame       ║
// ║    • draw()                  — render yourself to the screen       ║
// ║                                                                    ║
// ║  These are PURE VIRTUAL (= 0), meaning:                           ║
// ║    1. You cannot instantiate a GameObject directly.                ║
// ║    2. Every subclass MUST provide its own implementation.          ║
// ║    3. Callers can use the interface without knowing the type.      ║
// ╚══════════════════════════════════════════════════════════════════════╝
//
// The virtual destructor is CRITICAL: without it, deleting a derived
// object through a base pointer (e.g., unique_ptr<GameObject>) would
// skip the derived destructor, causing resource leaks.
// ============================================================================

class GameObject {
public:
    /// Virtual destructor — required for safe polymorphic deletion via base pointer.
    virtual ~GameObject() = default;

    // --- Pure Virtual Interface (the "contract") ---

    /// Called once per frame. deltaTime = seconds since last frame.
    virtual void update(float deltaTime) = 0;

    /// Called once per frame after update. Renders the object.
    virtual void draw() = 0;

    // --- Common interface (shared by ALL game objects) ---

    bool    isActive()              const { return m_active; }
    Vector2 getPosition()           const { return m_position; }
    void    setPosition(Vector2 pos)      { m_position = pos; }
    void    setActive(bool active)        { m_active = active; }

protected:
    // Protected, not private: subclasses (Entity, Player, Enemy) need
    // direct access to position for physics/rendering calculations.
    // External code MUST use getters/setters.
    Vector2 m_position = {0.0f, 0.0f};
    bool    m_active   = true;
};

#endif // GAME_OBJECT_H
