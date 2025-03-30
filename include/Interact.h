#ifndef INTERACT_H
#define INTERACT_H

#include "Action.h"
#include <string>

class Interact : public Action {
    private:
        std::string solution;
    public:
        Interact(std::string desc, Player* player, std::string solution);

        void perform() override;
        bool canPerform() const override;
};

#endif