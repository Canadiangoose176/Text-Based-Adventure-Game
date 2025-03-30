#include "HealthPotion.h"
#include "Player.h"
#include <string>
#include <iostream>

HealthPotion::HealthPotion( const std::string& description, int healAmount)
        : Item(description), healAmount(healAmount) {}

HealthPotion::~HealthPotion() {}

void HealthPotion::use(Player* player) {
    player->setHealth(player->getHealth() + healAmount);
    std::cout << "\n You drank the health potion, you gained 20 HP. " << std::endl;
    player->getInventory()->removeItem(this);
}