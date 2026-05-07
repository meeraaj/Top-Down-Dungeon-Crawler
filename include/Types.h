#ifndef TYPES_H
#define TYPES_H

// ============================================================================
// Types.h — Strongly-typed enumerations for the Dungeon Crawler
// 
// Using enum class (scoped enums) prevents implicit conversions and
// namespace pollution. Each enum lives in its own scope.
// ============================================================================

/// States an Entity can be in — drives animation and behavior logic.
enum class EntityState {
    Idle,
    Moving,
    Attacking,
    Dead
};

/// Categories of enemies — determines appearance, stats, and AI behavior.
enum class EnemyType {
    Slime,
    Skeleton,
    Boss
};

/// Weapon archetypes — affects damage, range, and attack patterns.
enum class WeaponType {
    Sword,
    Bow,
    Staff
};

/// Item categories — determines how an item can be used.
enum class ItemType {
    HealthPotion,
    Key,
    Treasure
};

#endif // TYPES_H
