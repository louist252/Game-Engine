#pragma once
#include "../include/rectentity.h"

class Physics {
public:
	static void setGravity(const float newGravity) { gravity = newGravity; };
	static float getGravity() { return gravity; };
	static void applyGravity(RectEntity& entity);

private:
	static float gravity;
};