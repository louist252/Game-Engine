/*
* Engine.h declares the class of the game engine.
* @author Jacob King (jdking7)
*/

#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "../include/camera.h"
#include "../include/entitymanager.h"
#include "../include/physics.h"
#include "../include/collision.h"
#include "../include/time.h"
#include "../include/threadpool.h"
#include "../include/eventmanager.h"
#include "../include/inputmanager.h"
#include <zmq.hpp>
#include <iostream>
#include <vector>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <type_traits>

class Engine {
public:
	Engine(int windowWidth, int windowHeight, bool isServer, bool networkingEnabled); // Constructor
	SDL_Renderer *GetRenderer(); // Returns the renderer of the engine
	~Engine(); // Destructor
	bool isRunning(); // Returns whether or not the engine is currently running or not.
	Entity& CreateEntity(float xPos, float yPos, float xSize, float ySize); // Creates an entity using the entity manager
	void DestroyEntity(Entity& destroyingEntity); // Destroys an entity using the entity manager
	void applyPhysics(std::vector<std::unique_ptr<Entity>>& entities); // Applies physics to entities that have physics enabled
	Time* GetTimeline();
	Threadpool* GetThreadPool();
	InputManager* GetInputManager();
	Camera* GetCamera();
	EventManager* GetEventManager();
	void ClientInitialize(); // Initialize client by getting the port number they need to use to request with
	void ServerInitialize(); // Intialize server by putting threads on ports
	void HandleClient(); // Send request as the client to give server the data it needs 
	void HandleIncomingClients(); // Reply to client and publish changes
	bool IsServer();
	bool isColliding(Entity& entity); // Whether or not an entity is colliding with another entity in general
	void HandleRequest(int port); // Get request from client, change game state, then reply saying you got the message
	void Update(); // Updates the state of the engine
	void Clear(); // Clears the screen

private:
	Camera camera; // Instance of the camera that offsets entities
	Time timeline;
	Threadpool threadPool;
	EventManager eventManager;
	InputManager inputManager;
	int64_t lastTime = -1;
	std::unique_ptr<zmq::context_t> context; // Keep one instance of context
	std::mutex networkMutex; // Mutex for the network for thread safety
	std::thread initialPortThread; // Thread for the initial port on the server
	std::vector<std::thread> networkWorkers; // array of threads, each are bound to a client.
	std::unique_ptr<zmq::socket_t> requestSocket;
	SDL_Window *window = nullptr;
	SDL_Renderer *renderer = nullptr;
	EntityManager eManager;
	std::atomic<bool> running = true;
	SDL_Event event; // SDL_Event to capture event of window being closed
	bool isServer = false;
	bool networkingEnabled = true;
	const int PUBSUB_PORT = 5054; // Port that is used to publish changes from the server and for clients to subscribe to
	const int INITIAL_PORT = 5553; // Port used to give the client the port they should connect to for recieve and reply
	const int CLIENT_START_PORT = 5555; // Client ports start here, so the first client will have port 5555, second client will have port 5556, etc
	int clientPort; // Client will save their port here
	SharedData sharedData{CLIENT_START_PORT}; // Shared data between the threads
};