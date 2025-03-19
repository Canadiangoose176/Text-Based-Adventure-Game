#ifndef PLAYER_H
#define PLAYER_H

#include "Item.h"
#include "Environment.h"

#include <vector>


class Player {
private:
    Inventory inventory; //Player's inventory
    Environment* environment;
    int health;
public:
    // Constructors
    Player();
    Player(Environment* environment);
    Player(Environment* environment, int initalHP);
    Player(Environment* environment, std::vector<Item> inventory, int initalHP);
    
    // Member functions
    void addItem(const Item& item);
    void removeItem(const Item& item);
    
    Inventory& getInventory(); // return a reference to the inventory
    const Inventory& getInventory() const: // const version 
    
    int getHealth() const; //getter for health
    void setHealth(int newHP); // setter for HP
    
    void setEnvironment(Environment*);
    Environment* getEnvironment() const;
};

#endif