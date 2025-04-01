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
    void setMessage(std::string message);
    std::string getMessage() const;
    void setDescription(std::string desc);
    std::string getDescription() const;
    void setFriendly(bool friendly);
    bool getFriendly() const;
    void setStrength(int s);
    int getStrength() const;
};

#endif
