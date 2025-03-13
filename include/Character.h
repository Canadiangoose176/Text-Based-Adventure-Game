#ifndef CHARACTER_H
#define CHARACTER_H

#include "Environment.h"

class Character {
private:
    // Private attributes
    Environment* environment;
public:
    // Constructor
    Character(Environment* environment);
    // Member functions
    Environment* getEnvironment();
};

#endif