#ifndef ACTION_H
#define ACTION_H

#include "Player.h"
#include <string> 

class Action {
protected:
    std::string description;
    Player* player;

public:
    // constructor not needed -- abstract class
    //Action(const std:: string& desc, Player* p);

    virtual ~Action();// virtual destructor
    std::string getDescription() const; //getter for description
    virtual void perform() = 0;
    virtual bool canPerform() const = 0;
};

#endif