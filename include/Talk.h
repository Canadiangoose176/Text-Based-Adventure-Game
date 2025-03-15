#ifndef TALK_H
#define TALK_H

#include "Action.h"
#include "NPC.h"

class Talk : public Action {
    private:
        NPC* npc; //ptr to NPC to talk to
    public:
        Talk(Player* p, NPC* npc);

        ~Talk();

        void perform() override;
        bool canPerform() const override;
};

#endif