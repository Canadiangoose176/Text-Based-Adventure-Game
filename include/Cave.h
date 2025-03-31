#ifndef CAVE_H
#define CAVE_H

#include "Environment.h"
#include "Player.h"

#include <string>
#include <vector>

class Cave : public Environment {
    private:
    Player* player;

    public:
    // Constructors
        Cave(std::string description,
            std::string exploreDescription,
            Player* player);

        ~Cave();
    // Member functions
        void Enter() override;
        void Exit() override;
    // Unique member functions
    void s1Method() override;
    void s2Method() override;
};

#endif
