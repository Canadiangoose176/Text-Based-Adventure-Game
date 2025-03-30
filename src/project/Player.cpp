#include "Player.h"
#include "Item.h"
#include "Environment.h"


Player::Player() : inventory({}), environment(nullptr), health(100) {} // default constructor. Default hp: 100

Player::Player(Environment* environment, int initialHP):
    inventory({}),
    environment(environment),
    health(initialHP) {}

    
Player::~Player() {}


const Inventory* Player::getInventory() const { // access inventory (const version)
    return &inventory;
}

Inventory* Player::getInventory() {
    return &inventory;
}

Environment* Player::getEnvironment() const{
    return environment;
}

void Player::setEnvironment(Environment* e) {
    environment = e;
}

int Player::getHealth() const {
    return health;
}

void Player::setHealth(int newHP){
    health = newHP;
}

bool Player::isAlive() const {
    return health > 0;
}
