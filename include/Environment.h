#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "Action.h"
#include "Item.h"
#include "NPC.h"

#include <string>
#include <vector>


class Environment {
private:
    std::string description;
    std::string exploreDescription;
    Item* containedItem;
    NPC* containedNPC;
    std::vector<Action*> availableActions;
    bool canMoveForward = true; // default true

public:
    Environment();
    Environment(std::string description,
                std::string exploreDescription,
                Item* item,
                NPC* npc);
                
    virtual ~Environment();
    
    virtual void Enter() = 0;
    virtual void Exit() = 0;

    //Getters
    bool getCanMoveForward() const { return canMoveForward; }
    std::string getDescription() const;
    std::string getExploreDescription() const { return exploreDescription; }
    const std::vector<Action*>& getActions() const;
    Item* getContainedItem() const { return containedItem; }
    NPC* getContainedNPC() const { return containedNPC; }
    
    //Setters
    void setCanMoveForward(bool canMove) { canMoveForward = canMove; }
    void setContainedItem(Item* item) { containedItem = item; }
    void setContainedNPC(NPC* npc) { containedNPC = npc;}

    // Action Management
    void addAction(Action* a);
    void removeAction(const std::string& actionName);
    void clearActions();
    
    // UI
    void describe() const;
    void displayAvailableActions() const;

    //unique concrete methods
    virtual void s1Method() = 0;
    virtual void s2Method() = 0;
};

#endif
