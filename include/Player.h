#ifndef PLAYER_H
#define PLAYER_H

#include "Item.h"
#include "Environment.h"
#include "Inventory.h"

class Player {
private:
    Inventory inventory; //Player's inventory
    int health;
    Environment* environment;

public:
    // Constructors
    Player();
    Player(Environment* environment, int currentHP);
    ~Player();

    Inventory* getInventory(); // non-const version
    const Inventory* getInventory() const; // const version 

    Environment* getEnvironment() const;
    void setEnvironment(Environment* environment);
    
    int getHealth() const;
    void setHealth(int newHP);
    bool isAlive() const;
};

#endif