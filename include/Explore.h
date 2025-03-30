#ifndef EXPLORE_H
#define EXPLORE_H

#include "Action.h"
#include <string>

class Explore : public Action {
    private:
        std::string exploreDescription;

    public:
        Explore(Player* p, const std::string& exploreDescription);

        void perform() override;
        bool canPerform() const override;

};

#endif