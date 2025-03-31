#ifndef CLUE_H
#define CLUE_H

#include "Item.h"
#include <string>

class Clue : public Item {
    private:
        std::string hint; //hint when clue is used

    public:

        Clue(const std::string& cluename, const std::string& hint);
        ~Clue() override;

        void use(Player* player) override;

        std::string getHint()const; //getter for hint
};

#endif
