#include "NPC.h"
#include "Item.h"
#include "Action.h"
#include "Environment.h"
#include <iostream>
#include <algorithm>

Environment::Environment()
    : description(""),
      exploreDescription(""),
      containedItem(nullptr),
      containedNPC(nullptr) {}

Environment::Environment(std::string description,
                         std::string exploreDescription,
                         Item* item,
                         NPC* npc)
    : description(description),
      exploreDescription(exploreDescription),
      containedItem(item),
      containedNPC(npc),
      availableActions({}) {}

Environment::~Environment() {
    clearActions();
    delete containedItem;
    delete containedNPC;
}

std::string Environment::getDescription() const {
    return description;
}

const std::vector<Action*>& Environment::getActions() const {
    return availableActions;
}

void Environment::addAction(Action* action) {
    if (action) {
        availableActions.push_back(action);
    }
}

void Environment::removeAction(const std::string& actionName) { 
    availableActions.erase(
        std::remove_if(availableActions.begin(), availableActions.end(),
            [&actionName](Action* a) {
                return a && a-> getDescription() == actionName;
            }),
        availableActions.end());
}

void Environment::describe() const{
    std::cout << description << std:: endl;
    if (!exploreDescription.empty()) {
        std::cout << exploreDescription << "\n";
    }
}

void Environment::displayAvailableActions() const {
    std::cout << "\n Available actions :\n";
    int count = 0;
    for (const auto& action : availableActions) {
        //if (action && action->canPerform()) {
            std::cout << count << ": " << action->getDescription() << std::endl;
        //}
        count++;
    }
}

void Environment::clearActions() {
    for (Action* action : availableActions) {
        delete action;
    }
    availableActions.clear();
}  
