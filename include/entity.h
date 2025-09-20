#pragma once
#include "structs.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

class Entity {
public:
	Vector2D position; // Position of the entity on the screen
	Velocity velocity; // Velocity of the entity
	float rot = 0.0f; // Rotation of the entity
	bool physicsEnabled = false; // Effected by physics properties (ie. gravity)
	bool collisionEnabled = false; // Collision is detected and then rectified (ie. like a player, it can't clip)
	bool touchEnabled = true; // Can the entity detect collision but not fix it (ie. like a coin that can be collected)
	bool staticEnabled = true; // Is the entity static on the screen.

	virtual void Render(SDL_Renderer* renderer) = 0;
};