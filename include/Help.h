#ifndef HELP_H
#define HELP_H

#include "Action.h"
#include <string>

class Help : public Action {
    private:
        std::string helpMessage; // msg to display when help is requested

    public:
        Help(Player* p, const std::string& message); // construc

        void perform() override;

        bool canPerform() const override;

};

#endif