#ifndef MOVE_H
#define MOVE_H

#include "Action.h"
#include "Environment.h"
#include <string>

class Move : public Action {
    private:
        std::string direction;
        Environment* nextEnvironment; //ptr to next env
    public:
        Move(Player* p,
            const std:: string& direction,
            Environment* nextEnv); // construct

        void perform() override;
        bool canPerform() const override;

};

#endif