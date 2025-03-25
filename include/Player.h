#ifndef PLAYER_H
#define PLAYER_H

#include "Item.h"
#include "Environment.h"
#include "Inventory.h"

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

    Inventory& getInventory(); // non-const version
    const Inventory& getInventory() const; // const version 
    
    int getHealth() const; //getter for health
    void setHealth(int newHP); // setter for HP
    
    void setEnvironment(Environment* environment); 
    Environment* getEnvironment() const;
};

#endif