#ifndef ENTITY_H
#define ENTITY_H

#include <memory>
#include "GameObject.h"
#include "Weapon.h"
#include "Types.h"

// ============================================================================
// Entity.h — Abstract intermediate class in the hierarchy.
//
// ╔══════════════════════════════════════════════════════════════════════╗
// ║  INHERITANCE (OOP Pillar #2)                                       ║
// ║                                                                    ║
// ║  GameObject  →  Entity  →  Player / Enemy                          ║
// ║                                                                    ║
// ║  Entity inherits the update/draw contract from GameObject and      ║
// ║  ADDS its own data (health, speed, weapon) and behavior            ║
// ║  (takeDamage, heal, attack). It does NOT implement update/draw     ║
// ║  — those remain pure virtual for Player and Enemy to override.     ║
// ╚══════════════════════════════════════════════════════════════════════╝
//
// ╔══════════════════════════════════════════════════════════════════════╗
// ║  ENCAPSULATION (OOP Pillar #4)                                     ║
// ║                                                                    ║
// ║  Health is NEVER modified directly. External code must call:       ║
// ║    • takeDamage(int amount) — decrements health, clamps to 0       ║
// ║    • heal(int amount)       — increments health, clamps to max     ║
// ║                                                                    ║
// ║  This ensures invariants (0 ≤ health ≤ maxHealth) can NEVER be     ║
// ║  violated, no matter what calling code does.                       ║
// ╚══════════════════════════════════════════════════════════════════════╝
// ============================================================================

class Entity : public GameObject {
public:
    Entity(Vector2 position, int health, float speed);
    ~Entity() override = default;

    // Entity is still abstract — update() and draw() are NOT implemented here.
    // Subclasses (Player, Enemy) MUST override them.

    // --- Combat interface (Encapsulation: controlled state mutation) ---

    void takeDamage(int amount);
    void heal(int amount);
    void attack();

    // --- Equipment (Composition: Entity "has-a" Weapon) ---

    void equipWeapon(std::unique_ptr<Weapon> weapon);
    const Weapon* getEquippedWeapon() const;

    // --- Getters (read-only access to private state) ---

    bool        isAlive()      const { return m_health > 0; }
    bool        isInvincible() const { return m_invincibilityTimer > 0.0f; }
    int         getHealth()    const { return m_health; }
    int         getMaxHealth() const { return m_maxHealth; }
    float       getSpeed()     const { return m_speed; }
    EntityState getState()     const { return m_state; }
    Vector2     getVelocity()  const { return m_velocity; }

protected:
    // Protected: subclasses need to read/write these for physics.
    // External code uses the public interface above.
    int         m_maxHealth;
    int         m_health;
    float       m_speed;
    Vector2     m_velocity  = {0.0f, 0.0f};
    EntityState m_state     = EntityState::Idle;

    // Weapon ownership: unique_ptr ensures automatic cleanup (RAII).
    std::unique_ptr<Weapon> m_equippedWeapon;

    // Helper for subclasses to manage attack timing.
    float m_attackTimer   = 0.0f;
    float m_attackCooldown = 0.0f;

    // Invincibility frames: after taking damage, entity is immune briefly.
    // Prevents enemies from dealing 60× damage per second on contact.
    float m_invincibilityTimer    = 0.0f;
    static constexpr float INVINCIBILITY_DURATION = 0.8f;
};

#endif // ENTITY_H
