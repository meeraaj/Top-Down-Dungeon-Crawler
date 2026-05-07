#ifndef WEAPON_H
#define WEAPON_H

#include <string>
#include "Types.h"

// ============================================================================
// Weapon.h — Header-only weapon class used by Entity via COMPOSITION.
//
// An Entity "has-a" Weapon. This is a deliberate design choice over making
// Weapon a subclass of Entity — weapons are components, not entities.
// ============================================================================

class Weapon {
public:
    Weapon(const std::string& name, int damage, float range, 
           float cooldown, WeaponType type)
        : m_name(name)
        , m_damage(damage)
        , m_range(range)
        , m_cooldown(cooldown)
        , m_type(type)
    {}

    // --- Getters (Encapsulation: no direct field access) ---

    const std::string& getName()     const { return m_name; }
    int                getDamage()   const { return m_damage; }
    float              getRange()    const { return m_range; }
    float              getCooldown() const { return m_cooldown; }
    WeaponType         getType()     const { return m_type; }

private:
    std::string m_name;     ///< Display name (e.g., "Iron Sword")
    int         m_damage;   ///< Base damage per hit
    float       m_range;    ///< Attack reach in pixels
    float       m_cooldown; ///< Seconds between attacks
    WeaponType  m_type;     ///< Archetype category
};

#endif // WEAPON_H
