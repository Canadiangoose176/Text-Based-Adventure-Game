#include "Player.h"
#include "Item.h"
#include "Environment.h"

#include <algorithm>

Player::Player() : health(10) {} //Health adjustable

Player::Player(Environment* environment): health(100) {
    setEnvironment(environment);

}

Player::Player(Environment* environment, int initalHP): health(initalHP){
    setEnvironment(environment);
}

Player::Player(Environment* environment, std::vector<Item> inventory, int initialHP)
    : inventory(inventory), health(initialHP){
        setEnvironment(environment);
    }
    
void Player:: addItem(const Item& item) {
    inventory.push_back(item);
}
//remove item
void Player::removeItem(const Item& item){
    auto i = std::find(inventory.begin(),inventory.end(), item);
    if( i != inventory.end()){
        inventory.erase(i);
    }
}

std::vector<Item> Player::getInventory() const{ //get inventory
    //cout to displayinventory
}

void Player::setInventory(std::vector<Item> newInventory){ //set inventoryu
    //inventory = newInventory;
}

int Player::getHealth() const {
    return health;
}

void Player::setHealth(int newHP){
    health = newHP;
}