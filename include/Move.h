#ifndef MOVE_H
#define MOVE_H

#include "Action.h"
#include "Environment.h"
#include <string>

class Move : public Action {
    private:
        Environment* nextEnvironment; //ptr to next env
    public:
        Move(std::string desc,
            Player* p,
            Environment* nextEnv);

        void perform() override;
        bool canPerform() const override;

};

#endif