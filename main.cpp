// ============================================================================
// main.cpp — Entry point for the 2D Dungeon Crawler.
//
// This file is deliberately minimal. ALL game logic lives inside the
// Game class, not scattered across main(). This is the "Engine Pattern":
//
//   1. Create the Game object (stack-allocated, RAII).
//   2. Call game.run() — it handles init, loop, and cleanup internally.
//   3. When run() returns, the Game destructor cleans up everything.
//
// Inside game.run(), the polymorphic loop iterates over:
//   std::vector<std::unique_ptr<GameObject>> m_gameObjects;
//
// Each call to obj->update(dt) and obj->draw() uses DYNAMIC DISPATCH
// to call the correct override (Player::update, Enemy::update, etc.)
// without the Game ever needing to know the concrete type.
//
// ╔════════════════════════════════════════════════════════════════════╗
// ║  KEY C++ CONCEPTS DEMONSTRATED IN THIS PROJECT:                   ║
// ║                                                                   ║
// ║  • virtual / override  — see GameObject.h, Player.h, Enemy.h     ║
// ║  • Pure virtual (= 0)  — see GameObject.h                        ║
// ║  • unique_ptr / RAII   — see Game.h (m_gameObjects vector)       ║
// ║  • enum class          — see Types.h                             ║
// ║  • std::move            — see Game.cpp (spawnEnemy)              ║
// ║  • dynamic_cast         — see Game.cpp (collision detection)     ║
// ║  • Erase-remove idiom  — see Game.cpp (removeInactiveObjects)   ║
// ╚════════════════════════════════════════════════════════════════════╝
// ============================================================================

#include "Game.h"

int main() {
    // The Game object manages its own window, resources, and game loop.
    // When it goes out of scope, RAII ensures everything is cleaned up.
    Game game(1024, 768, "Dungeon Crawler — C++ OOP Demo");
    game.run();

    return 0;
}
