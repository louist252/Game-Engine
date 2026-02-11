#pragma once
#include "structs.h"
#include <map>

class Event {
public:
    std::string name;
    std::map<std::string, struct variant> parameters;
    int priority = 0;
};