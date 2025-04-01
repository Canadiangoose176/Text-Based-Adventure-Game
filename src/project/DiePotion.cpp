#include "DiePotion.h"
#include "Player.h"
#include <string>
#include <iostream>

DiePotion::DiePotion( const std::string& description)
        : Item(description) {

}

DiePotion::~DiePotion() {

}

void DiePotion::use(Player* player) {
    player->setHealth(0);
    std::cout << "\n You drank the poisonous potion, you DIED. " << std::endl;
}
