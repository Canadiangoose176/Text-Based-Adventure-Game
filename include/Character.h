#ifndef CHARACTER_H
#define CHARACTER_H

#include "Environment.h"

class Character {
private:
    // Private attributes
    Environment* environment;
public:
    // Abstract Class -- No Constructor
    // Member functions
    void setEnvironment(Environment*);
    Environment* getEnvironment() const;
};

#endif