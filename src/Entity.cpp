#include "Entity.h"
#include <algorithm> // std::clamp

// ============================================================================
// Entity.cpp — Implementation of shared entity behavior.
//
// Note: update() and draw() are NOT implemented here. Entity is still
// abstract — only Player and Enemy provide concrete implementations.
// ============================================================================

Entity::Entity(Vector2 position, int health, float speed)
    : m_maxHealth(health)
    , m_health(health)
    , m_speed(speed)
{
    m_position = position; // inherited from GameObject
}

// ---------------------------------------------------------------------------
// takeDamage — Reduce health by amount, clamping to zero.
//
// WHY A METHOD INSTEAD OF DIRECT ACCESS?
// If health were public, any code could write: entity.health = -999;
// By funneling mutations through this method, we guarantee:
//   1. Health never goes below 0
//   2. State transitions (Idle → Dead) happen atomically
//   3. We have a single place to add effects (screen shake, sound, etc.)
// ---------------------------------------------------------------------------
void Entity::takeDamage(int amount) {
    if (m_state == EntityState::Dead) return;  // can't damage a corpse
    if (m_invincibilityTimer > 0.0f) return;   // invincibility frames active

    m_health = std::max(0, m_health - amount);
    m_invincibilityTimer = INVINCIBILITY_DURATION; // grant i-frames after hit

    if (m_health <= 0) {
        m_state = EntityState::Dead;
        m_active = false; // marks for removal by the Game loop
    }
}

// ---------------------------------------------------------------------------
// heal — Restore health, clamping to maxHealth.
// ---------------------------------------------------------------------------
void Entity::heal(int amount) {
    if (m_state == EntityState::Dead) return;

    m_health = std::min(m_maxHealth, m_health + amount);
}

// ---------------------------------------------------------------------------
// attack — Trigger an attack if the cooldown has elapsed.
// ---------------------------------------------------------------------------
void Entity::attack() {
    if (!m_equippedWeapon) return;
    if (m_attackTimer > 0.0f) return; // still on cooldown

    m_state = EntityState::Attacking;
    m_attackTimer = m_equippedWeapon->getCooldown();
}

// ---------------------------------------------------------------------------
// equipWeapon — Transfer ownership of a weapon to this entity (RAII).
// The old weapon (if any) is automatically destroyed by unique_ptr.
// ---------------------------------------------------------------------------
void Entity::equipWeapon(std::unique_ptr<Weapon> weapon) {
    m_equippedWeapon = std::move(weapon);
    if (m_equippedWeapon) {
        m_attackCooldown = m_equippedWeapon->getCooldown();
    }
}

const Weapon* Entity::getEquippedWeapon() const {
    return m_equippedWeapon.get();
}
