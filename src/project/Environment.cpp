#include "Character.h"

Environment::~Environment() {//destructo
    for (auto action : actions) {
        delete action;
    }
}

void Character:: setEnvironment(Environment* env){
    environment = env;
}

Environment* Character::getEnvironment() const{ //get the current environment
    return environment;
}