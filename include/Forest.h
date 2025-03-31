#ifndef FOREST_H
#define FOREST_H

#include "Environment.h"
#include "Player.h"

#include <string>
#include <vector>

class Forest : public Environment {
    private:
    Player* player;
    public:
    
    Forest(std::string description,
        std::string exploreDescription,
        Item* item,
        NPC* npc,
        Player* player);
        
        ~Forest();

        void Enter() override;
        void Exit() override;
        //unique member functions 
        void s1Method() override;
        void s2Method() override;
        
};

#endif
