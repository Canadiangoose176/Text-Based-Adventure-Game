#ifndef NPC_H
#define NPC_H

#include <string>
#include <vector>

class NPC {
 private:
    // Private attributes
    std::string description;
    std::string message;
    bool friendly;
    int strength;
 public:
    // Constructors
    NPC();
    NPC(std::string description,
           std::string message,
           bool friendly,
           int strength);
    // Member functions
    std::string getMessage() const;
    std::string getDescription() const;
    bool getFriendly() const;
    int getStrength() const;
};

#endif
