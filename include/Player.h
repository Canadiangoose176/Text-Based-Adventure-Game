#ifndef PLAYER_H
#define PLAYER_H

#include "Item.h"
#include "Character.h"

#include <vector>

class Player : public Character {
    private:
        std::vector<Item> inventory; //inventory of items
        int health;

    public:
        Player(Environment* environment, int initialHP);
        
        ~Player();

        void addItem(const Item& item);
        void removeItem(const Item& item);
        int getHealth() const; //getter for health
        void setHealth(int newHP); // setter for HP
};

#endif