#pragma once
#include "event.h"

class EventHandler {
public:
    virtual void onEvent(Event e) = 0;
};