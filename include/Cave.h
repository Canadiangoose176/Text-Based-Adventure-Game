#ifndef CAVE_H
#define CAVE_H

#include "Environment.h"
#include "Player.h"

#include <string>
#include <vector>

class Cave : public Environment {
    private:
    Player* player;

    public:
    // Constructors
        Cave(std::string description,
            std::string exploreDescription,
            Item* item,
            NPC* npc,
            Player* player);

        ~Cave();
    // Member functions
        void Enter() const override;
        void Exit() const override;
    // Unique member functions
        void caveIn();
        void totalCollapse();
};

#endif
