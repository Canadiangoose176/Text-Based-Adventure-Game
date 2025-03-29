#ifndef ACTION_H
#define ACTION_H

class Player; // forward declaration
#include <string>

class Action {
    protected:
    
    std::string description;
    Player* player;

    public:
    
    Action();
    Action(const std::string& desc, Player* p);
    Action(Player* p); // for move.cpp implementation

    virtual ~Action();// virtual destructor
    virtual std::string getDescription() const; //getter for description
    virtual void perform() = 0;
    virtual bool canPerform() const = 0;
};

#endif
