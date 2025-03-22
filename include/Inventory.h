#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <vector>

class Inventory {

    private:
        std::vector<Item*> items;

    public:
        void addItem(Item* item); //add an item to inventory

        void removeItem(Item* item);

        bool hasItem(Item* item) const; // checks if item exists in inventory

        const std::vector<Item*>& getItems() const; //get the list of items in inventory (const reference)

        size_t size() const; // get the no. of items in inventory
};

#endif
