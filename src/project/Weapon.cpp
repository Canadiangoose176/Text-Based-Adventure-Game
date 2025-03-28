#include "Weapon.h"
#include "Player.h"
#include <iostream>

Weapon::Weapon(const std::string& description, int powerlvl)
             : Item(description), power(powerlvl) {}

Weapon::~Weapon() {}

int Weapon::getPower() const {
    return power;
}

void Weapon::use(Player* player) {
    player->setHealth(player->getHealth()-5);
    std::cout << "\n Be careful, the blade looks sharp! " << std::endl;
}