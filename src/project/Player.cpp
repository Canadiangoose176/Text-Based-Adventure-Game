#include "Player.h"
#include "Item.h"
#include "Environment.h"


Player::Player() : environment(nullptr), health(10)  {} // default constructor. Default hp: 10

Player::Player(Environment* environment):
    environment(environment),
    health(10) {}

Player::Player(Environment* environment, int initialHP):
    environment(environment),
    health(initialHP) {}

    
Inventory* Player:: getInventory() { //access the inventory (non-const version)
    return &inventory;
}

const Inventory* Player::getInventory() const { // access inventory (const version)
    return &inventory;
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
