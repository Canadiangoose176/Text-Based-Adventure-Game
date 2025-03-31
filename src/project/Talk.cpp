#include "Talk.h"
#include "NPC.h"
#include "Player.h"
#include <iostream>
#include <string>

// Constructor
Talk::Talk(Player* p, NPC* npc)
 : Action("Talk to " + npc->getDescription(), p), npc(npc) {}

Talk::~Talk() {}

void Talk::perform() {
    if (canPerform()) {
        std::cout << "You talk to " << npc->getDescription() << std::endl;
        std::cout << "NPC says: " << npc->getMessage() << std::endl;
    } else {
        std::cout << "You cannot talk to " << npc->getDescription() << std::endl;
    }
}

bool Talk::canPerform() const {
    return npc != nullptr;
}
