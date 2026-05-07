#include "Enemy.h"
#include "raylib.h"
#include "raymath.h"
#include <cmath>

// ============================================================================
// Enemy.cpp — AI behavior and rendering for enemies.
//
// Each EnemyType gets different stats and colors, but they all share
// the same AI logic (detect → chase → attack). This is inheritance
// working FOR us: all the health/damage plumbing is in Entity.
// ============================================================================

Enemy::Enemy(Vector2 position, EnemyType type)
    : Entity(position, /*health=*/30, /*speed=*/80.0f)
    , m_type(type)
    , m_detectionRadius(150.0f)
    , m_attackRange(30.0f)
{
    applyTypeStats();
}

// ---------------------------------------------------------------------------
// applyTypeStats — Configure stats based on enemy archetype.
// ---------------------------------------------------------------------------
void Enemy::applyTypeStats() {
    switch (m_type) {
        case EnemyType::Slime:
            m_maxHealth = 30;
            m_health    = 30;
            m_speed     = 60.0f;
            m_detectionRadius = 120.0f;
            m_attackRange     = 25.0f;
            equipWeapon(std::make_unique<Weapon>(
                "Slime Touch", 5, 25.0f, 1.0f, WeaponType::Sword));
            break;

        case EnemyType::Skeleton:
            m_maxHealth = 50;
            m_health    = 50;
            m_speed     = 90.0f;
            m_detectionRadius = 180.0f;
            m_attackRange     = 35.0f;
            equipWeapon(std::make_unique<Weapon>(
                "Bone Club", 12, 35.0f, 0.8f, WeaponType::Sword));
            break;

        case EnemyType::Boss:
            m_maxHealth = 120;
            m_health    = 120;
            m_speed     = 40.0f;
            m_detectionRadius = 200.0f;
            m_attackRange     = 45.0f;
            equipWeapon(std::make_unique<Weapon>(
                "Dark Cleave", 8, 45.0f, 2.0f, WeaponType::Sword));
            break;
    }
}

// ---------------------------------------------------------------------------
// chaseTarget — Move toward a world-space position.
// ---------------------------------------------------------------------------
void Enemy::chaseTarget(Vector2 targetPosition, float deltaTime) {
    float dx = targetPosition.x - m_position.x;
    float dy = targetPosition.y - m_position.y;
    float distance = std::sqrt(dx * dx + dy * dy);

    if (distance > 1.0f) { // avoid division by near-zero
        m_velocity.x = (dx / distance);
        m_velocity.y = (dy / distance);
        m_position.x += m_velocity.x * m_speed * deltaTime;
        m_position.y += m_velocity.y * m_speed * deltaTime;
        m_state = EntityState::Moving;
    }
}

// ---------------------------------------------------------------------------
// update — Simple state machine: Idle → detect? → chase → in range? → attack
// ---------------------------------------------------------------------------
void Enemy::update(float deltaTime) {
    if (!isAlive()) return;

    // Tick attack cooldown
    if (m_attackTimer > 0.0f) {
        m_attackTimer -= deltaTime;
    }

    // Tick invincibility timer
    if (m_invincibilityTimer > 0.0f) {
        m_invincibilityTimer -= deltaTime;
    }

    // Calculate distance to remembered target
    float dx = m_targetPosition.x - m_position.x;
    float dy = m_targetPosition.y - m_position.y;
    float distToTarget = std::sqrt(dx * dx + dy * dy);

    if (distToTarget <= m_detectionRadius) {
        if (distToTarget <= m_attackRange) {
            // In attack range — stop and swing
            m_velocity = {0.0f, 0.0f};
            attack();
        } else {
            // Detected but not in range — chase
            chaseTarget(m_targetPosition, deltaTime);
        }
    } else {
        // Target out of range — idle
        m_velocity = {0.0f, 0.0f};
        m_state = EntityState::Idle;
    }

    // Clamp to screen bounds
    m_position.x = Clamp(m_position.x, 0.0f,
                         static_cast<float>(GetScreenWidth()) - ENEMY_SIZE);
    m_position.y = Clamp(m_position.y, 0.0f,
                         static_cast<float>(GetScreenHeight()) - ENEMY_SIZE);
}

// ---------------------------------------------------------------------------
// draw — Color varies by EnemyType. Boss gets a larger size.
// ---------------------------------------------------------------------------
void Enemy::draw() {
    if (!isAlive()) return;

    Color bodyColor;
    float size = ENEMY_SIZE;

    switch (m_type) {
        case EnemyType::Slime:
            bodyColor = LIME;
            break;
        case EnemyType::Skeleton:
            bodyColor = LIGHTGRAY;
            break;
        case EnemyType::Boss:
            bodyColor = MAROON;
            size = ENEMY_SIZE * 2.0f; // Boss is larger
            break;
    }

    // Flash red when attacking
    if (m_state == EntityState::Attacking && m_attackTimer > 0.0f) {
        bodyColor = RED;
    }

    // Body
    DrawRectangle(
        static_cast<int>(m_position.x),
        static_cast<int>(m_position.y),
        static_cast<int>(size),
        static_cast<int>(size),
        bodyColor
    );

    // Outline
    DrawRectangleLines(
        static_cast<int>(m_position.x),
        static_cast<int>(m_position.y),
        static_cast<int>(size),
        static_cast<int>(size),
        BLACK
    );

    // Health bar
    float healthPercent = static_cast<float>(m_health) / static_cast<float>(m_maxHealth);
    int barWidth = static_cast<int>(size);
    int barHeight = 3;
    int barX = static_cast<int>(m_position.x);
    int barY = static_cast<int>(m_position.y) - barHeight - 2;

    DrawRectangle(barX, barY, barWidth, barHeight, DARKGRAY);
    DrawRectangle(barX, barY,
                  static_cast<int>(barWidth * healthPercent), barHeight, RED);

    // Detection radius (faint circle)
    DrawCircleLines(
        static_cast<int>(m_position.x + size / 2.0f),
        static_cast<int>(m_position.y + size / 2.0f),
        m_detectionRadius,
        Fade(YELLOW, 0.15f)
    );
}
