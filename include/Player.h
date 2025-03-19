#ifndef PLAYER_H
#define PLAYER_H

#include "Item.h"
#include "Environment.h"

#include <vector>


class Player {
private:
    std::vector<Item> inventory; //inventory of items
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
    
    std::vector<Item> getInventory() const;
    void setInventory(std::vector<Item>);
    
    int getHealth() const; //getter for health
    void setHealth(int newHP); // setter for HP
    
    void setEnvironment(Environment*);
    Environment* getEnvironment() const;
};

#endif