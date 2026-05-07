#ifndef ITEM_H
#define ITEM_H

#include <string>
#include "Types.h"

// ============================================================================
// Item.h — Header-only value class representing a collectible item.
//
// ENCAPSULATION: All data members are private. The only way to read them
// is through const getters. Once constructed, an Item is effectively
// immutable — a clean, safe value type.
// ============================================================================

class Item {
public:
    /// Constructs an Item with a name, description, and category type.
    Item(const std::string& name, const std::string& description, ItemType type)
        : m_name(name)
        , m_description(description)
        , m_type(type)
    {}

    // --- Getters (Encapsulation: controlled read-only access) ---

    const std::string& getName()        const { return m_name; }
    const std::string& getDescription() const { return m_description; }
    ItemType           getType()        const { return m_type; }

private:
    std::string m_name;        ///< Display name of the item
    std::string m_description; ///< Flavor text / tooltip description
    ItemType    m_type;        ///< Determines usage behavior
};

#endif // ITEM_H
