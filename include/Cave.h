#ifndef CAVE_H
#define CAVE_H

#include "Environment.h"

#include <string>
#include <vector>

class Cave : public Environment {

    public:
    // Constructors
        Cave(std::string description,
            std::string exploreDescription,
            std::vector<Action*> actions,
            Item* item,
            NPC* npc);
    /*
    I think we dont need these and can just use the constructor above
    with empty values for things we dont need - Jachin
    Cave(std::string description, std::string exploreDescription);
    Cave(std::string description, std::string exploreDescription, Item item);
    Cave(std::string description, std::string exploreDescription, Item item, NPC* npc);
    Cave(std::string description, std::string exploreDescription, NPC* npc);
    */
    // Destructor
        ~Cave();
    // Member functions
        void Enter() const override;
        void Exit() const override;
};

#endif
