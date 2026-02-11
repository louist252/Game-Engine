#include "../include/eventmanager.h"

// We can't pass std::strings over so convert it to a c string
inline void convertToCstr(char* dst, size_t cap, const std::string& src) {
	std::strncpy(dst, src.c_str(), cap - 1);
	dst[cap - 1] = '\0';
}

std::vector<EventPacket> EventManager::createEventPackets() {
	// Prepare a vector to put event packets into
	std::vector<EventPacket> out;

	// Create an empty queue to be swapped with the network queue
	std::queue<Event*> toSend;
	{
		std::lock_guard<std::mutex> lock(mutex);

		// Swap it because we want the network queue to be empty 
		// after this so no duplicate events are passed along the network.
		std::swap(toSend, networkEventQueue);
	}

	while (!toSend.empty()) {
		// Get an event from the queue
		Event* event = toSend.front();
		toSend.pop();

		// Get an event packet ready to have data put into it
		EventPacket eventPacket{};

		// Convert the event std::string to a c string inside of the packet
		convertToCstr(eventPacket.header.eventName, MAX_EVENTNAME_LENGTH, event->name);

		// Put the priority of the event in the header
		eventPacket.header.priority = event->priority;

		// Now for the parameters of the event
		eventPacket.params.reserve(event->parameters.size());
		for (auto& parameter : event->parameters) {
			// Name of the parameter
			const std::string& paramName = parameter.first;

			// Actual data of the parameter
			variant& variantStruct = parameter.second;

			// Get a parameter packet ready to have data put into it
			EventParamPacket eventParamPacket{};

			// Convert the parameter std::string to a c string inside of the packet
			convertToCstr(eventParamPacket.eventParamName, MAX_EVENTNAME_LENGTH, paramName);

			// Now put the parameter data into the packet
			eventParamPacket.value.m_Type = variantStruct.m_Type;
			eventParamPacket.value.data = variantStruct.data;

			// Now put the the parameter packet into the event packet
			eventPacket.params.push_back(eventParamPacket);
		}

		// Now the header knows how many parameters it has
		eventPacket.header.paramCount = static_cast<int>(eventPacket.params.size());

		// Event packet is fully created, now add it to the vector of event packets
		out.push_back(std::move(eventPacket));
	}

	// All events have been turned into event packets now
	return out;
}

void EventManager::registerEvent(std::list<std::string> l, EventHandler *h) {
	for (auto& eventName : l) {
		handlers[eventName].push_back(h);
	}
}

void EventManager::deregisterEvent(std::list<std::string> l, EventHandler *h) {
	for (auto& eventName : l) {
		auto it = handlers.find(eventName);
		if (it != handlers.end()) {
			auto& handlerList = it->second;

			// Remove the handler from the list
			handlerList.remove(h);

			// We should probably remove the event name if there are no more handlers for that event
			if (handlerList.empty()) {
				handlers.erase(it);
			}
		}
	}
}

void EventManager::processEvents() {
	std::vector<Event*> eventQueueCopy;

	// Move all of the events from the queue to a list so it can be sorted
	{
		std::lock_guard<std::mutex> lock(mutex);
		while (!eventQueue.empty()) {
			eventQueueCopy.push_back(eventQueue.front());
			eventQueue.pop();
		}
	}

	// Sort the priorities, highest should go first
	std::sort(eventQueueCopy.begin(), eventQueueCopy.end(),
		[](const Event* e1, const Event* e2) {
			return e1->priority > e2->priority;
		});
		
	// Now that the events are sorted, call the handlers of the events in order
	for (Event* event : eventQueueCopy) {
		auto it = handlers.find(event->name);
		if (it != handlers.end()) {
			for (EventHandler* handler : it->second) {
				if (handler) {
					handler->onEvent(*event);
				}
			}
		}
	}
}

void EventManager::raise(Event* e) {
	std::lock_guard<std::mutex> lock(mutex);
	eventQueue.push(e); // Push the event onto the 
	networkEventQueue.push(e);
}