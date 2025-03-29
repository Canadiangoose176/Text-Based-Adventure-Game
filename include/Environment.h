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
    std::vector<Action*> availableActions;
    
    Item* containedItem;
    NPC* containedNPC; 

public:
    Environment();
    Environment(std::string description,
                std::string exploreDescription,
                Item* item,
                NPC* npc);
                
    virtual ~Environment();
    
    virtual void Enter() const = 0;
    virtual void Exit() const = 0;

    //Getters
    std::string getDescription() const;
    const std::vector<Action*>& getActions() const;
    Item* getContainedItem() const { return containedItem; }
    NPC* getContainedNPC() const { return containedNPC; }
    
    //Setters
    void setContainedItem(Item* item) { containedItem = item; }
    void setContainedNPC(NPC* npc) { containedNPC = npc;}

    // Action Management
    void addAction(Action* a);
    void removeAction(const std::string& actionName);
    void clearActions();
    
    // UI
    void describe() const;
    void displayAvailableActions() const;

    
};

#endif
