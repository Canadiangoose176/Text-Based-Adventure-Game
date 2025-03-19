#include "Player.h"
#include "Item.h"
#include "Environment.h"


Player::Player() : health(10), environment(nullptr) {} // default constructor. Default hp: 10

Player::Player(Environment* environment): // single argument constructor
    health(10), 
    environment(environment) {}

Player::Player(Environment* environment, int initalHP) : // initialize a Player w specific Environment and health
    health(initalHP), 
    environment(environment); {}

    
Inventory& Player:: getInventory() { //access the inventory (non-const version)
    return inventory;
}

const Inventory& Player::getInventory() const { // access inventory (const version)
    return inventory;
}

int Player::getHealth() const {
    return health;
}

void Player::setHealth(int newHP){
    health = newHP;
}

void Player::setEnvironment(Environment* environment) { // envronment setter
    this->environment = environment;
}

Environment* Player::getEnvironment() const { //environment getter
    return environment;
}
