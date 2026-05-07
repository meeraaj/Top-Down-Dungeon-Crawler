#ifndef ENEMY_H
#define ENEMY_H

#include "Entity.h"
#include "Types.h"

// ============================================================================
// Enemy.h — Concrete enemy class with simple AI.
//
// POLYMORPHISM: Enemy provides its own update() and draw() overrides.
// When stored in a vector<unique_ptr<GameObject>>, the correct Enemy
// versions are called at runtime through the vtable — not sliced copies.
//
// INHERITANCE: Reuses all of Entity's health, damage, weapon systems.
// Enemy only needs to add AI-specific behavior (detection, chasing).
// ============================================================================

class Enemy : public Entity {
public:
    Enemy(Vector2 position, EnemyType type);
    ~Enemy() override = default;

    // --- Polymorphic overrides ---
    void update(float deltaTime) override;
    void draw() override;

    // --- Enemy-specific AI ---
    void chaseTarget(Vector2 targetPosition, float deltaTime);
    void setTargetPosition(Vector2 target) { m_targetPosition = target; }

    EnemyType getEnemyType() const { return m_type; }

private:
    EnemyType m_type;
    float     m_detectionRadius;  ///< How far the enemy can "see"
    float     m_attackRange;      ///< Distance at which enemy attacks
    Vector2   m_targetPosition = {0.0f, 0.0f};

    /// Returns the stats (health, speed, detection, etc.) for a given type.
    void applyTypeStats();

    static constexpr float ENEMY_SIZE = 20.0f;
};

#endif // ENEMY_H
