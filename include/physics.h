#pragma once
#include "../include/entity.h"

class Physics {
public:
	static void setGravity(const float newGravity) { gravity = newGravity; };
	static float getGravity() { return gravity; };
	static void applyGravity(Entity& entity);

private:
	static float gravity;
};