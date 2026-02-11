#pragma once
#include <SDL3/SDL.h>
#include <mutex>
#include <atomic>
#include <zmq.hpp>
#include <thread>

#define MAX_EVENTNAME_LENGTH 128

// Needed so variant struct won't complain
class Entity;

//General purpose struct for ordered pairs for readability and simplicity
struct Vector2D {
    float x;
    float y;
};

//Struct for simplicity
struct Velocity {
    Vector2D direction;
    float magnitude;
};

struct SharedData {
	std::atomic<int> nextPort;
};

// The first packet to be sent, that says how many entities and events there are
struct StartPacket {
	int entityNum;
	int eventNum;
};

// Packet that holds information about an entity
struct EntityPacket {
	int64_t entityID; // ID of the entity
	Vector2D position; // Position of the entity on the screen
	Velocity velocity; // Velocity of the entity
	Vector2D size; // Size of the entity
	SDL_Color color; // Color of the entity
	bool physicsEnabled; // Effected by physics properties (ie. gravity)
	bool collisionEnabled; // Collision is detected and then rectified (ie. like a player, it can't clip)
	bool touchEnabled; // Can the entity detect collision but not fix it (ie. like a coin that can be collected)
	bool staticEnabled; // Is the entity static on the screen.
	bool destroying; // Is the entity being destroyed
};

struct variant {
	enum Type {
		TYPE_INT,
		TYPE_FLOAT,
		TYPE_ENTITYID,
		TYPE_SDLCOLOR,
		TYPE_BOOL
	};
	Type m_Type;
	union {
		int m_asInt;
		float m_asFloat;
		Vector2D m_asVector;
		Velocity m_asVelocity;
		SDL_Color m_asColor;
		bool m_asBool;
		int64_t m_asEntityID;
	} data;
};

struct EventParamPacket {
	char eventParamName[MAX_EVENTNAME_LENGTH];
	struct variant value;
};
struct EventHeaderPacket {
	char eventName[MAX_EVENTNAME_LENGTH]; // Name of the event
	int paramCount;
	int priority;
};

// Packet that holds information about an event
struct EventPacket {
	EventHeaderPacket header;
	std::vector<EventParamPacket> params;
};
