#ifndef NPC_H
#define NPC_H

#include "Item.h"
#include "Environment.h"

#include <vector>


class NPC {
private:
    // Private attributes
    std::string message;
    std::string description;
    bool friendly;
public:
    // Constructors
    NPC();
    NPC(std::string message,
           std::string description,
           bool friendly);
    // Member functions
    void setMessage(std::string message);
    std::string getMessage() const;
    void setDescription(std::string desc);
    std::string getDescription() const;
    void setFriendly(bool friendly);
    bool getFriendly() const;

};

#endif