#include "Action.h"
#include <string>


Action::Action() : description(""), player(nullptr) {}

Action::Action(const std::string& desc, Player* p)
 : description(desc), player(p) {}

Action::Action(Player* p) : player(p) {}

Action::~Action() {}

std::string Action::getDescription() const {
    return description;
}
