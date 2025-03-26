#include "GrabItem.h"
#include "Player.h"

GrabItem::GrabItem(Player* p, Item* item)
 : Action("Grab an item", p), item(item) {}

GrabItem::~GrabItem() {
    delete item;
}

void GrabItem::perform() {
    if (canPerform()) {
        player->getInventory()->addItem(item);
    }
    player->getEnvironment()->setContainedItem(nullptr);
}

bool GrabItem::canPerform() const {
    return player->getEnvironment()->getContainedItem() != nullptr;
}