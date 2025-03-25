#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
    protected:
        std::string description;

    public:
        Item();
        Item(const std:: string& description); //constructor

        std::string getDescription() const; //getter for description
        virtual ~Item();
        virtual void use() = 0;
};

#endif