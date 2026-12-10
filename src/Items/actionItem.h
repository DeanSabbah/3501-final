#pragma once

#include <string>
#include <functional>

class ActionItem {
    public:
        inline const ActionItem* getAction() const { return this; }

        std::function<void()> action;
        inline std::string getActionString() const { return actionString; }

        void operator()() const { if(action) action(); }
    protected:
        std::string actionString;
};