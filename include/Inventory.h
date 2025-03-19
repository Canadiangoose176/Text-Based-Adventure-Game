#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <vector>

class Inventory {

    private:
        std::vector<Item> items;

    public:
        void addItem( const Item& item); //add an item to inventory

        void removeItem( const Item& item);

        bool hasItem( const Item& item) const; // checks if item exists in inventory

        const std::vector<ITem>& getItems() const; //get the list of items in inventory (const reference)

        size_t size() const; // get the no. of items in inventory
};

#endif
