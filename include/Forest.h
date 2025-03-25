#ifndef FOREST_H
#define FOREST_H

#include "Environment.h"

#include <string>
#include <vector>

class Forest : public Environment {
    public:
    
    Forest(std::string description,
        std::string exploreDescription,
        std::vector<Action*> actions,
        Item* item,
        NPC* npc);
        
        ~Forest();

        void Enter() const override;
        void Exit() const override;
};

#endif
