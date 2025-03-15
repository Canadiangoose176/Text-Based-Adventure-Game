#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "Action.h"
#include "Item.h"
#include "NPC.h"

#include <string>
#include <vector>


class Environment {
protected:
    // protected attributes
    std::string description;
    std::string exploreDescription;
    std::vector<Action*> actions;

public:
    // Destructor
    virtual ~Environment();
    
    // Member functions
    // Pure virtual
    virtual void Enter() const = 0;
    virtual void Exit() const = 0;
    // Non-virtual
    std::string getDescription() const;
    std::vector<Action*> getActions() const;
    void addAction(Action* a);
    void removeAction(Action* a);
    void describe() const;
    void writeActions() const;
    
    // Public attributes
    Item containedItem;
    NPC* containedNPC;
};

#endif
