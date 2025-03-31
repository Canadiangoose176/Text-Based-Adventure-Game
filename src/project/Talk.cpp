#include "Talk.h"
#include "NPC.h"
#include "Player.h"
#include <iostream>
#include <string>

Talk::Talk(Player* p, NPC* npc) 
 : Action((npc != nullptr) ? "Talk to " + npc->getDescription() : "Talk to [invalid]", p), 
   npc(npc) {}

Talk::~Talk() {}

void Talk::perform() {
    if (canPerform()) {
        std::cout << "You talk to " << npc->getDescription() << std::endl;
        std::cout << "NPC says: " << npc->getMessage() << std::endl;
    } else {
        std::cout << "You cannot talk to " << 
            ((npc != nullptr) ? npc->getDescription() : "[invalid]") << std::endl;
    }
}

bool Talk::canPerform() const {
    return npc != nullptr;
}
