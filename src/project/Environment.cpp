#include "NPC.h"
#include "Item.h"
#include "Action.h"
#include "Environment.h"
#include <iostream>
#include <algorithm>

Environment::Environment() : description("") {} //default constructor

Environment::Environment(std::string description,
                         std::string exploreDescription,
                         std::vector<Action*> actions,
                         Item* item,
                         NPC* npc)
    : description(description),
      exploreDescription(exploreDescription),
      actions(actions),
      containedItem(item),
      containedNPC(npc) {}

Environment::~Environment() {//destructor
    for (auto action : actions) {
        delete action;
    }
}

std::string Environment::getDescription() const {
    return description;
}

std::vector<Action*> Environment::getActions() const {
    return actions;
}

void Environment::addAction(Action* a) {
    actions.push_back(a);
}

void Environment::removeAction(Action* a) { 
    auto i = std::find(actions.begin(), actions.end(), a); //using find()
    if (i != actions.end()){
        actions.erase(i);
    }
}
void Environment::describe() const{
    std::cout << description << std:: endl;
}

void Environment::writeActions() const {
    for (const auto& action : actions) {
        if (action != nullptr) {
            std::cout << action->getDescription() << std::endl;
        }
    }
}
