#include "UseItem.h"
#include "Player.h"

#include <iostream>

//constuctor
UseItem::UseItem(Player* p, Item* item) // "Use item" can be adjusted
        : Action("Use item", p), item(item) {}

//perform the action
void UseItem::perform(){
    std::cout << "Using: " << item->getDescription() << std::endl;
    item->use(player); //call the use() methd of the item
}

//check if action is performable 
bool UseItem::canPerform() const{

    return player->getInventory()->hasItem(item); 
}