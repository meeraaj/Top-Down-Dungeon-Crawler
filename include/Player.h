#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include "Inventory.h"

// ============================================================================
// Player.h — Concrete class at the bottom of the hierarchy.
//
// Hierarchy: GameObject → Entity → Player
//
// COMPOSITION: Player "has-a" Inventory (private member, not inherited).
// The Inventory manages item storage; the Player manages movement & combat.
// Each class has a single responsibility.
//
// POLYMORPHISM: Player provides its own update() and draw() overrides.
// When the Game loop calls obj->update(dt) on a unique_ptr<GameObject>,
// and the actual object is a Player, THIS update() runs — not Entity's,
// not GameObject's. That's dynamic dispatch in action.
// ============================================================================

class Player : public Entity {
public:
    Player(Vector2 position);
    ~Player() override = default;

    // --- Overridden virtual functions (Polymorphism) ---
    // The 'override' keyword is a SAFETY NET: if the base class signature
    // changes, the compiler will flag these as errors instead of silently
    // creating new, unrelated functions.

    void update(float deltaTime) override;
    void draw() override;

    // --- Player-specific interface ---

    void handleInput();
    void addItem(const Item& item);
    const Inventory& getInventory() const { return m_inventory; }

    void gainExperience(int xp);
    int  getLevel()      const { return m_level; }
    int  getExperience() const { return m_experience; }

private:
    Inventory m_inventory;    ///< COMPOSITION: Player owns an inventory
    int       m_level      = 1;
    int       m_experience = 0;
    int       m_xpToNextLevel = 100;

    static constexpr float PLAYER_SIZE = 24.0f;
};

#endif // PLAYER_H
