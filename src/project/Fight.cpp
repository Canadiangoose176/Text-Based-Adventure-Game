#include "Fight.h"
#include "Player.h"
#include "Weapon.h"
#include <vector>
#include <iostream>
#include <algorithm>

Fight::Fight(std::string desc, Player* p, NPC* npc) :
            Action(desc, p), npc(npc) {}

bool Fight::canPerform() const{
    return (npc != nullptr && npc->getFriendly() == false);
}

Fight::~Fight(){}

void Fight::perform() {
    // find player's power level
    const std::vector<Item*>& inv = player->getInventory()->getItems();
    int power = 0;
    for (Item* item : inv) {
        Weapon* weapon = dynamic_cast<Weapon*>(item);
        if(weapon) {
            power = std::max(power, weapon->getPower());
        }
    }
    // player loses fight
    if(power < npc->getStrength()){
        std::cout << "Too Weak! You died to: " << description << std::endl;
        player->setHealth(0);
    }
    // if player wins fight
    if(power >= npc->getStrength()){
        std::cout << "You defeated: " << description << std::endl;
        std::cout << npc->getMessage() << std::endl;
        player->getEnvironment()->setCanMoveForward(true);
        player->setHealth(player->getHealth() - npc->getStrength());
        player->getEnvironment()->setContainedNPC(nullptr);
        player->getEnvironment()->removeAction(description);
    }
}
