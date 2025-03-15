#include "Player.h"
#include "Item.h"
#include "Environment"

Player::Player() : Character(), health(100) {} //Health adjustable

Player::Player(Environment* environment): Character(), health(100) {
    setEnvironment(environment);

}

Player::Player(Environment* environment, int initalHP): Character(), health(initalHP){
    setEnvironment(environment);
}

Player::Player(Environment* environment, std::vector<Item> inventory, int initialHP)
    :Character(), inventory(inventory), health(initalHP){
        setEnvironment(environment);
    }
    
void Player:: addItem(const Item& item) {
    inventory.push_back(item);
}
//remove item
void Player::removeItem(const Item& item){
    auto i = std::find(inventory.begin(),inventory.end(), item);
    it ( i != inventory.end()){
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

void Player::setHealth(INT newHP){
    health = newHP;
}