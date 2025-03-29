#ifndef FIGHT_H
#define FIGHT_H

#include "Action.h"
#include "NPC.h"

class Fight : public Action {
    private:
        NPC* npc; //Ptr to NPC to fight
    
    public:
        Fight(std::string desc, Player* p, NPC* npc); //constructor

        ~Fight();

        void perform() override;

        bool canPerform() const override;
};

#endif