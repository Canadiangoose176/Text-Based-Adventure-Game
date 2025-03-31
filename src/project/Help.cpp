#include "Help.h"
#include <iostream>

//constructor
Help::Help(Player* p, const std::string& message)
: Action("Get help", p), helpMessage(message){}

void Help::perform(){
    std::cout << "Help message..." <<helpMessage <<std::endl;
}

bool Help::canPerform() const{
    //the player can always request help
    return true;
}
