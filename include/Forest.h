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

        void Enter() const override;
        void Exit() const override;
        //unique member functions 
        void healingRain();
        
};

#endif
