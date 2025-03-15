#ifndef CHARACTER_H
#define CHARACTER_H

#include "Environment.h"

class Character {
protected:
    // protected attributes
    Environment* environment;
public:
    // Abstract Class -- No Constructor
    // Member functions
    void setEnvironment(Environment*);
    Environment* getEnvironment() const;
};

#endif