#include "Inventory.h"
#include <algorithm> 

void Inventory::addItem(Item* item) { //add item
    items.push_back(item);
}

void Inventory::removeItem(Item* item) {
    auto it = std::find(items.begin(), items.end(), item);
    if (it != items.end()) {
        delete *it;
        items.erase(it);
    }
}

bool Inventory::hasItem(Item* item) const {
    return std::find(items.begin(), items.end(), item) != items.end(); //return true/false
}

const std::vector<Item*>& Inventory::getItems() const { // get list of items (const ref)
    return items;
}

size_t Inventory::size() const { //get no. of items inventory
    return items.size();
}