#pragma once
#include <SDL3/SDL.h>
#include "rectentity.h"

class Collision {
public:
	static bool isColliding(RectEntity& rect1, RectEntity& rect2); // Returns whether or not the rectangles or intersecting or not

	static bool rectifyCollision(RectEntity& rect1, RectEntity& rect2); // Fixes objects so they don't clip through each other
};
