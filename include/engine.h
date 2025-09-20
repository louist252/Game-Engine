/*
* Engine.h declares the class of the game engine.
* @author Jacob King (jdking7)
*/

#pragma once
//#include <SDL3/SDL_timer.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "../include/entitymanager.h"
#include "../include/physics.h"
#include "../include/collision.h"
#include "../include/time.h"

class Engine {
public:
	Engine(int windowWidth, int windowHeight); // Constructor
	SDL_Renderer *GetRenderer(); // Returns the renderer of the engine
	~Engine(); // Destructor
	bool isRunning(); // Returns whether or not the engine is currently running or not.
	RectEntity& CreateEntity(float xPos, float yPos, float xSize, float ySize); // Creates an entity using the entity manager
	void DestroyEntity(RectEntity& destroyingEntity); // Destroys an entity using the entity manager
	void applyPhysics(std::vector<std::unique_ptr<RectEntity>>& entities); // Applies physics to entities that have physics enabled
	void Update(); // Updates the state of the engine
	void Clear(); // Clears the screen

private:
	Time timeManager;
	SDL_Window *window = nullptr;
	SDL_Renderer *renderer = nullptr;
	EntityManager eManager;
	bool running = true;
	SDL_Event event; // SDL_Event to capture event of window being closed
};