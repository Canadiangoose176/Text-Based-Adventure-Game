#ifndef CAVE_H
#define CAVE_H

#include "Action.h"
#include "Item.h"
#include "NPC.h"

#include <string>
#include <vector>

class Cave : public Environment {
private:
    //
public:
    // Constructors
    Cave();
    Cave(std::string description);
    Cave(std::string description, Item item);
    Cave(std::string description, Item item, NPC* npc);
    Cave(std::string description, NPC* npc);
    // Destructor
    ~Cave();
    // Member functions
    void Enter() const override;
    void Exit() const override;
};

#endif

