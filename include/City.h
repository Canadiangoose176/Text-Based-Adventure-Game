#ifndef CITY_H
#define CITY_H

#include "Environment.h"

#include <string>
#include <vector>

class City : public Environment {
    public:
    
    City(std::string description,
        std::string exploreDescription,
        Item* item,
        NPC* npc,
        Player* player);

        ~City();
        //member functions
        void Enter() const override;
        void Exit() const override;
        //Unique member functions
        void citySmog();
        void factoryRain();
};

#endif
