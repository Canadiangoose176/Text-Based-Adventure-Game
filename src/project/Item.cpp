#include "Item.h"

Item::Item() : description("") {}

Item::Item(const std::string& description) : description(description) {}

std::string Item::getDescription() const {
    return description;
}

Item::~Item() {}