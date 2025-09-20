#include "../include/physics.h"

float Physics::gravity = 9.8f;

void Physics::applyGravity(RectEntity& entity)
{
	if (entity.physicsEnabled) {
		entity.velocity.direction.y += gravity;
		entity.position.y += entity.velocity.direction.y;
	}
}
