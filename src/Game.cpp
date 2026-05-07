#include "Game.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>

// ============================================================================
// Game.cpp — The engine implementation.
//
// This is the heart of the application. Study the update() and draw()
// methods to see polymorphism in action: a single loop iterates over
// all GameObjects, and each one does its own thing via virtual dispatch.
// ============================================================================

Game::Game(int screenWidth, int screenHeight, const char* title)
    : m_screenWidth(screenWidth)
    , m_screenHeight(screenHeight)
    , m_title(title)
{}

Game::~Game() {
    cleanup();
}

// ---------------------------------------------------------------------------
// init — Create the window, spawn the player and initial enemies.
// ---------------------------------------------------------------------------
void Game::init() {
    InitWindow(m_screenWidth, m_screenHeight, m_title);
    SetTargetFPS(60);

    // ---------------------------------------------------------------
    // Create the Player using std::make_unique (RAII — no raw new).
    // We keep a non-owning raw pointer (m_playerRef) for convenience,
    // but the unique_ptr in the vector is the TRUE owner.
    // ---------------------------------------------------------------
    auto player = std::make_unique<Player>(
        Vector2{
            static_cast<float>(m_screenWidth) / 2.0f,
            static_cast<float>(m_screenHeight) / 2.0f
        }
    );
    m_playerRef = player.get();  // save observer pointer BEFORE moving
    m_gameObjects.push_back(std::move(player)); // transfer ownership

    // Spawn some enemies at various positions
    spawnEnemy(EnemyType::Slime,    {150.0f, 150.0f});
    spawnEnemy(EnemyType::Slime,    {700.0f, 200.0f});
    spawnEnemy(EnemyType::Skeleton, {300.0f, 500.0f});
    spawnEnemy(EnemyType::Skeleton, {800.0f, 400.0f});
    spawnEnemy(EnemyType::Boss,     {500.0f, 100.0f});

    m_running = true;
}

// ---------------------------------------------------------------------------
// run — The classic game loop: Input → Update → Draw, every frame.
// ---------------------------------------------------------------------------
void Game::run() {
    init();

    while (m_running && !WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        processInput();
        update(deltaTime);
        draw();
    }

    cleanup();
}

// ---------------------------------------------------------------------------
// processInput — Global input (quit, debug toggles, etc.).
// Per-object input (e.g., player WASD) is handled inside each object.
// ---------------------------------------------------------------------------
void Game::processInput() {
    if (IsKeyPressed(KEY_ESCAPE)) {
        m_running = false;
    }

    // Spawn a random enemy on 'E' key (for testing)
    if (IsKeyPressed(KEY_E)) {
        float rx = static_cast<float>(GetRandomValue(50, m_screenWidth - 50));
        float ry = static_cast<float>(GetRandomValue(50, m_screenHeight - 50));
        int typeRoll = GetRandomValue(0, 2);
        spawnEnemy(static_cast<EnemyType>(typeRoll), {rx, ry});
    }
}

// ---------------------------------------------------------------------------
// update — THE POLYMORPHIC LOOP.
//
// Every object in m_gameObjects is a unique_ptr<GameObject>.
// obj->update(dt) calls the ACTUAL type's override:
//   - If it's a Player, Player::update runs.
//   - If it's an Enemy,  Enemy::update  runs.
//
// This is dynamic dispatch / runtime polymorphism. The Game class
// does NOT need to know the concrete type. It just calls the interface.
// ---------------------------------------------------------------------------
void Game::update(float deltaTime) {
    // Update player target position for all enemies
    // (enemies need to know where the player is to chase them)
    if (m_playerRef && m_playerRef->isAlive()) {
        Vector2 playerPos = m_playerRef->getPosition();
        for (auto& obj : m_gameObjects) {
            // We use dynamic_cast here only for enemy AI targeting.
            // The update/draw calls below do NOT need casts — that's polymorphism.
            Enemy* enemy = dynamic_cast<Enemy*>(obj.get());
            if (enemy) {
                enemy->setTargetPosition(playerPos);
            }
        }
    }

    // --- THE POLYMORPHIC CALL ---
    for (auto& obj : m_gameObjects) {
        obj->update(deltaTime);  // ← Dynamic dispatch happens HERE
    }

    checkCollisions();
    removeInactiveObjects();
}

// ---------------------------------------------------------------------------
// draw — Clear, draw all objects polymorphically, then overlay HUD.
// ---------------------------------------------------------------------------
void Game::draw() {
    BeginDrawing();
    ClearBackground({30, 30, 46, 255}); // Dark dungeon background

    // Draw a subtle grid to suggest dungeon tiles
    for (int x = 0; x < m_screenWidth; x += 32) {
        DrawLine(x, 0, x, m_screenHeight, Fade(DARKGRAY, 0.2f));
    }
    for (int y = 0; y < m_screenHeight; y += 32) {
        DrawLine(0, y, m_screenWidth, y, Fade(DARKGRAY, 0.2f));
    }

    // --- THE POLYMORPHIC CALL ---
    for (auto& obj : m_gameObjects) {
        obj->draw();  // ← Dynamic dispatch happens HERE
    }

    drawHUD();
    EndDrawing();
}

// ---------------------------------------------------------------------------
// checkCollisions — Simple AABB collision between player and enemies.
// ---------------------------------------------------------------------------
void Game::checkCollisions() {
    if (!m_playerRef || !m_playerRef->isAlive()) return;

    Vector2 playerPos = m_playerRef->getPosition();
    float playerSize = 24.0f;
    float playerCenterX = playerPos.x + playerSize / 2.0f;
    float playerCenterY = playerPos.y + playerSize / 2.0f;

    for (auto& obj : m_gameObjects) {
        Enemy* enemy = dynamic_cast<Enemy*>(obj.get());
        if (!enemy || !enemy->isAlive()) continue;

        Vector2 enemyPos = enemy->getPosition();
        float enemySize = (enemy->getEnemyType() == EnemyType::Boss) ? 40.0f : 20.0f;
        float enemyCenterX = enemyPos.x + enemySize / 2.0f;
        float enemyCenterY = enemyPos.y + enemySize / 2.0f;

        // Distance between centers (used for range-based attack detection)
        float dx = playerCenterX - enemyCenterX;
        float dy = playerCenterY - enemyCenterY;
        float distSq = dx * dx + dy * dy;

        // AABB overlap check (used for enemy contact damage)
        bool collisionX = (playerPos.x + playerSize > enemyPos.x) &&
                          (enemyPos.x + enemySize > playerPos.x);
        bool collisionY = (playerPos.y + playerSize > enemyPos.y) &&
                          (enemyPos.y + enemySize > playerPos.y);

        // --- Enemy damages player on physical contact ---
        if (collisionX && collisionY) {
            if (enemy->getState() == EntityState::Attacking ||
                enemy->getState() == EntityState::Moving) {
                const Weapon* enemyWeapon = enemy->getEquippedWeapon();
                int damage = enemyWeapon ? enemyWeapon->getDamage() : 1;
                m_playerRef->takeDamage(damage);
            }
        }

        // --- Player damages enemy within weapon RANGE ---
        // This matches the yellow circle visual shown during attacks.
        // You don't need to stand on top of the enemy — just be close enough.
        if (m_playerRef->getState() == EntityState::Attacking) {
            const Weapon* playerWeapon = m_playerRef->getEquippedWeapon();
            float attackRange = playerWeapon ? playerWeapon->getRange() : 30.0f;
            float rangeSq = attackRange * attackRange;

            if (distSq <= rangeSq) {
                int damage = playerWeapon ? playerWeapon->getDamage() : 1;
                enemy->takeDamage(damage);

                if (!enemy->isAlive()) {
                    m_playerRef->gainExperience(25);
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// removeInactiveObjects — Erase-remove idiom for dead objects.
// unique_ptr handles destruction automatically (RAII).
// ---------------------------------------------------------------------------
void Game::removeInactiveObjects() {
    m_gameObjects.erase(
        std::remove_if(m_gameObjects.begin(), m_gameObjects.end(),
            [](const std::unique_ptr<GameObject>& obj) {
                return !obj->isActive();
            }),
        m_gameObjects.end()
    );
}

// ---------------------------------------------------------------------------
// spawnEnemy — Factory-style method. Creates an enemy, adds to the vector.
// ---------------------------------------------------------------------------
void Game::spawnEnemy(EnemyType type, Vector2 position) {
    m_gameObjects.push_back(std::make_unique<Enemy>(position, type));
}

// ---------------------------------------------------------------------------
// drawHUD — Overlay player stats and controls help.
// ---------------------------------------------------------------------------
void Game::drawHUD() {
    // Semi-transparent panel
    DrawRectangle(10, 10, 260, 130, Fade(BLACK, 0.7f));
    DrawRectangleLines(10, 10, 260, 130, Fade(WHITE, 0.3f));

    if (m_playerRef && m_playerRef->isAlive()) {
        DrawText(TextFormat("HP: %d / %d",
                 m_playerRef->getHealth(), m_playerRef->getMaxHealth()),
                 20, 20, 18, GREEN);
        DrawText(TextFormat("Level: %d", m_playerRef->getLevel()),
                 20, 44, 18, GOLD);
        DrawText(TextFormat("XP: %d", m_playerRef->getExperience()),
                 20, 68, 18, SKYBLUE);

        const Weapon* w = m_playerRef->getEquippedWeapon();
        if (w) {
            DrawText(TextFormat("Weapon: %s (DMG: %d)",
                     w->getName().c_str(), w->getDamage()),
                     20, 92, 14, LIGHTGRAY);
        }

        DrawText(TextFormat("Items: %d / %d",
                 m_playerRef->getInventory().getSize(),
                 m_playerRef->getInventory().getCapacity()),
                 20, 112, 14, LIGHTGRAY);
    } else {
        DrawText("YOU DIED", m_screenWidth / 2 - 80,
                 m_screenHeight / 2, 40, RED);
        DrawText("Press ESC to exit", m_screenWidth / 2 - 90,
                 m_screenHeight / 2 + 50, 20, LIGHTGRAY);
    }

    // Controls help (bottom-right)
    DrawRectangle(m_screenWidth - 250, m_screenHeight - 90, 240, 80,
                  Fade(BLACK, 0.7f));
    DrawText("WASD / Arrows: Move",   m_screenWidth - 240, m_screenHeight - 82, 14, LIGHTGRAY);
    DrawText("SPACE: Attack",          m_screenWidth - 240, m_screenHeight - 64, 14, LIGHTGRAY);
    DrawText("E: Spawn Enemy",         m_screenWidth - 240, m_screenHeight - 46, 14, LIGHTGRAY);
    DrawText("ESC: Quit",              m_screenWidth - 240, m_screenHeight - 28, 14, LIGHTGRAY);

    // Object count
    DrawText(TextFormat("Objects: %d", static_cast<int>(m_gameObjects.size())),
             m_screenWidth - 140, 20, 14, LIGHTGRAY);
    DrawFPS(m_screenWidth - 90, 40);
}

// ---------------------------------------------------------------------------
// cleanup — Close the Raylib window.
// unique_ptr vector is cleaned up automatically by the destructor.
// ---------------------------------------------------------------------------
void Game::cleanup() {
    if (IsWindowReady()) {
        CloseWindow();
    }
}
