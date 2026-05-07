#ifndef GAME_H
#define GAME_H

#include <vector>
#include <memory>
#include "GameObject.h"
#include "Player.h"
#include "Enemy.h"
#include "Types.h"

// ============================================================================
// Game.h — The "Engine" controller class.
//
// This class encapsulates the ENTIRE game lifecycle:
//   init() → [processInput() → update() → draw()] → cleanup()
//
// ╔══════════════════════════════════════════════════════════════════════╗
// ║  POLYMORPHISM (OOP Pillar #3) — The Main Event                     ║
// ║                                                                    ║
// ║  The Game owns: std::vector<std::unique_ptr<GameObject>>           ║
// ║                                                                    ║
// ║  This single vector stores Players, Enemies, and any future        ║
// ║  GameObject types (Projectiles, Chests, Traps...) without the      ║
// ║  Game needing to know their concrete types.                        ║
// ║                                                                    ║
// ║  The game loop simply does:                                        ║
// ║      for (auto& obj : m_gameObjects) {                             ║
// ║          obj->update(deltaTime);  // virtual dispatch!             ║
// ║          obj->draw();             // virtual dispatch!             ║
// ║      }                                                             ║
// ║                                                                    ║
// ║  Each object "knows" how to update and draw itself. The Game       ║
// ║  doesn't care whether it's a Player or a Slime.                    ║
// ╚══════════════════════════════════════════════════════════════════════╝
//
// MEMORY MANAGEMENT (RAII):
// unique_ptr means the Game OWNS all objects. When the Game is destroyed
// (or an object is removed), the destructor runs automatically.
// No manual 'delete'. No leaks. No dangling pointers.
// ============================================================================

class Game {
public:
    Game(int screenWidth = 1024, int screenHeight = 768,
         const char* title = "Dungeon Crawler — OOP Demo");
    ~Game();

    // Non-copyable, non-movable (it owns the window).
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    /// Run the game loop until the window is closed.
    void run();

private:
    // --- Lifecycle phases ---
    void init();
    void processInput();
    void update(float deltaTime);
    void draw();
    void cleanup();

    // --- Object management ---
    void spawnEnemy(EnemyType type, Vector2 position);
    void checkCollisions();
    void removeInactiveObjects();

    // --- HUD ---
    void drawHUD();

    // --- State ---
    std::vector<std::unique_ptr<GameObject>> m_gameObjects;
    Player* m_playerRef = nullptr;  // Non-owning observer pointer
    bool    m_running   = false;
    int     m_screenWidth;
    int     m_screenHeight;
    const char* m_title;
};

#endif // GAME_H
