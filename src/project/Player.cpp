#include "Player.h"
#include "Item.h"
#include "Environment.h"


/*Player::Player() : environment(nullptr), health(10)  {} // default constructor. Default hp: 10

Player::Player(Environment* environment):
    environment(environment),
    health(10) {}

Player::Player(Environment* environment, int initialHP):
    environment(environment),
    health(initialHP) {}
*/
    
Player::Player() : health(10) {} //default
Player::Player(int currentHP) : health(currentHP) {}
Player::~Player() {}


const Inventory* Player::getInventory() const { // access inventory (const version)
    return &inventory;
}

Inventory* Player::getInventory() {
    return &inventory;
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
