#include "Player.h"
#include "raylib.h"
#include "raymath.h"
#include <cmath>

// ============================================================================
// Player.cpp — Concrete implementation of the Player.
//
// This is where the "override" keyword pays off. The Game class calls:
//     obj->update(dt);   // obj is unique_ptr<GameObject>
// and C++ vtable dispatch ensures THIS function runs for Player objects.
// ============================================================================

Player::Player(Vector2 position)
    : Entity(position, /*health=*/100, /*speed=*/200.0f)
{
    // Start with a basic sword (range 55 = comfortably hits the large boss)
    equipWeapon(std::make_unique<Weapon>(
        "Rusty Sword", /*damage=*/15, /*range=*/55.0f,
        /*cooldown=*/0.4f, WeaponType::Sword
    ));
}

// ---------------------------------------------------------------------------
// handleInput — Read keyboard state and set velocity accordingly.
// Called from update() to keep input handling separate from physics.
// ---------------------------------------------------------------------------
void Player::handleInput() {
    m_velocity = {0.0f, 0.0f};

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    m_velocity.y = -1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))   m_velocity.y =  1.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))   m_velocity.x = -1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))  m_velocity.x =  1.0f;

    // Normalize diagonal movement so it isn't faster
    float length = std::sqrt(m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y);
    if (length > 0.0f) {
        m_velocity.x /= length;
        m_velocity.y /= length;
    }

    // Attack on spacebar
    if (IsKeyPressed(KEY_SPACE)) {
        attack();
    }

    // Only update movement state if NOT currently attacking.
    // Without this guard, the Attacking state was overwritten to
    // Moving/Idle on the very next frame — making attacks last only
    // 1/60th of a second (impossible to land a hit).
    if (m_state != EntityState::Attacking) {
        if (length > 0.0f) {
            m_state = EntityState::Moving;
        } else {
            m_state = EntityState::Idle;
        }
    }
}

// ---------------------------------------------------------------------------
// update — Per-frame logic. This is the function that dynamic dispatch calls.
// ---------------------------------------------------------------------------
void Player::update(float deltaTime) {
    if (!isAlive()) return;

    handleInput();

    // Apply velocity
    m_position.x += m_velocity.x * m_speed * deltaTime;
    m_position.y += m_velocity.y * m_speed * deltaTime;

    // Clamp to screen bounds
    m_position.x = Clamp(m_position.x, 0.0f,
                         static_cast<float>(GetScreenWidth()) - PLAYER_SIZE);
    m_position.y = Clamp(m_position.y, 0.0f,
                         static_cast<float>(GetScreenHeight()) - PLAYER_SIZE);

    // Tick attack cooldown
    if (m_attackTimer > 0.0f) {
        m_attackTimer -= deltaTime;
        if (m_attackTimer <= 0.0f && m_state == EntityState::Attacking) {
            m_state = EntityState::Idle;
        }
    }

    // Tick invincibility timer
    if (m_invincibilityTimer > 0.0f) {
        m_invincibilityTimer -= deltaTime;
    }
}

// ---------------------------------------------------------------------------
// draw — Render the player as a colored rectangle with a health bar.
// ---------------------------------------------------------------------------
void Player::draw() {
    if (!isAlive()) return;

    // Body — flashes white during invincibility frames so you can see the i-frames
    Color bodyColor;
    if (m_invincibilityTimer > 0.0f) {
        // Blink effect: alternate between white and normal color every 0.1s
        bool blink = static_cast<int>(m_invincibilityTimer * 10.0f) % 2 == 0;
        bodyColor = blink ? WHITE : Fade(SKYBLUE, 0.3f);
    } else {
        bodyColor = (m_state == EntityState::Attacking) ? GOLD : SKYBLUE;
    }
    DrawRectangle(
        static_cast<int>(m_position.x),
        static_cast<int>(m_position.y),
        static_cast<int>(PLAYER_SIZE),
        static_cast<int>(PLAYER_SIZE),
        bodyColor
    );

    // Outline
    DrawRectangleLines(
        static_cast<int>(m_position.x),
        static_cast<int>(m_position.y),
        static_cast<int>(PLAYER_SIZE),
        static_cast<int>(PLAYER_SIZE),
        DARKBLUE
    );

    // Health bar (above the player)
    float healthPercent = static_cast<float>(m_health) / static_cast<float>(m_maxHealth);
    int barWidth = static_cast<int>(PLAYER_SIZE);
    int barHeight = 4;
    int barX = static_cast<int>(m_position.x);
    int barY = static_cast<int>(m_position.y) - barHeight - 2;

    DrawRectangle(barX, barY, barWidth, barHeight, DARKGRAY);
    DrawRectangle(barX, barY,
                  static_cast<int>(barWidth * healthPercent), barHeight, GREEN);

    // Weapon swing indicator during attack
    if (m_state == EntityState::Attacking && m_equippedWeapon) {
        DrawCircleLines(
            static_cast<int>(m_position.x + PLAYER_SIZE / 2.0f),
            static_cast<int>(m_position.y + PLAYER_SIZE / 2.0f),
            m_equippedWeapon->getRange(),
            YELLOW
        );
    }
}

// ---------------------------------------------------------------------------
// addItem — Delegates to the Inventory (Composition in action).
// ---------------------------------------------------------------------------
void Player::addItem(const Item& item) {
    m_inventory.addItem(item);
}

// ---------------------------------------------------------------------------
// gainExperience — Simple leveling system.
// ---------------------------------------------------------------------------
void Player::gainExperience(int xp) {
    m_experience += xp;
    while (m_experience >= m_xpToNextLevel) {
        m_experience -= m_xpToNextLevel;
        m_level++;
        m_xpToNextLevel = static_cast<int>(m_xpToNextLevel * 1.5f);
        m_maxHealth += 10;
        m_health = m_maxHealth; // full heal on level up
    }
}
