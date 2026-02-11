#include "../include/physics.h"

float Physics::gravity = 9.8f;

void Physics::applyGravity(Entity& entity)
{
	// TODO Add timeline here (probably 60Hz) so the movement is based on time
	// Since we'll likely have a system timeline, it'll anchor to that so physics can be paused
	if (entity.getComponent<bool>(CommonComponents::PhysicsEnabled)) {
		Velocity eVelocity = entity.getComponent<Velocity>(CommonComponents::Velocity);
		Velocity newVelocity{ eVelocity.direction.x, eVelocity.direction.y + gravity };
		entity.setComponent(CommonComponents::Velocity, newVelocity);

		Vector2D ePosition = entity.getComponent<Vector2D>(CommonComponents::Position);
		Vector2D newPosition{ ePosition.x, ePosition.y + newVelocity.direction.y };
		entity.setComponent(CommonComponents::Position, newPosition);
	}
}
