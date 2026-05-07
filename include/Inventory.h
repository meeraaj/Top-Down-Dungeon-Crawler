#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include <stdexcept>
#include "Item.h"

// ============================================================================
// Inventory.h — Header-only container class. The Player "has-a" Inventory.
//
// COMPOSITION: This is the textbook example. Rather than inheriting from
// some "Container" base class, the Player simply owns an Inventory object
// as a private member. This keeps responsibilities separate:
//   - Player handles movement, combat, input
//   - Inventory handles item storage and capacity
// ============================================================================

class Inventory {
public:
    /// Creates an inventory with a fixed maximum capacity.
    explicit Inventory(int capacity = 20)
        : m_capacity(capacity)
    {
        m_items.reserve(static_cast<size_t>(capacity));
    }

    /// Attempts to add an item. Returns false if inventory is full.
    bool addItem(const Item& item) {
        if (isFull()) {
            return false;
        }
        m_items.push_back(item);
        return true;
    }

    /// Removes the item at the given index. Throws if index is invalid.
    void removeItem(int index) {
        if (index < 0 || index >= static_cast<int>(m_items.size())) {
            throw std::out_of_range("Inventory::removeItem — index out of range");
        }
        m_items.erase(m_items.begin() + index);
    }

    /// Access an item by index (const). Throws if index is invalid.
    const Item& getItem(int index) const {
        if (index < 0 || index >= static_cast<int>(m_items.size())) {
            throw std::out_of_range("Inventory::getItem — index out of range");
        }
        return m_items[static_cast<size_t>(index)];
    }

    // --- Capacity queries ---

    bool isFull()        const { return static_cast<int>(m_items.size()) >= m_capacity; }
    int  getSize()       const { return static_cast<int>(m_items.size()); }
    int  getCapacity()   const { return m_capacity; }

private:
    std::vector<Item> m_items;  ///< Stored items
    int               m_capacity; ///< Maximum number of items
};

#endif // INVENTORY_H
