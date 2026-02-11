#pragma once
#include <map>
#include <vector>
#include <list>
#include <queue>
#include <algorithm>
#include "event.h"
#include "eventhandler.h"

class EventManager {
public:
    void registerEvent(std::list<std::string>, EventHandler*); // Register one or more events to a certain handler
    void deregisterEvent(std::list<std::string>, EventHandler*); // Unregister one or more events from a certain handler
    void processEvents(); // Process the events in the queue
    void raise(Event*); // Queue the event for later to then call the handlers
    std::vector<EventPacket> createEventPackets(); // Turns all events into packets to be serialized

private:
    std::map<std::string, std::list<EventHandler*>> handlers; // A map that maps event names to certain handlers
    std::queue<Event*> eventQueue; // Current queue of events
    std::queue<Event*> networkEventQueue; // Used to send events over the network, needs to be seperate so the same event isn't sent twice
    std::mutex mutex; // Need to be thread safe when accessing events
};