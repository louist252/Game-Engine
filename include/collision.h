#pragma once
#include <SDL3/SDL.h>
#include "../include/entity.h"

class Collision {
public:
	static bool isColliding(Entity& rect1, Entity& rect2); // Returns whether or not the rectangles or intersecting or not

	static bool rectifyCollision(Entity& rect1, Entity& rect2); // Fixes objects so they don't clip through each other
};
