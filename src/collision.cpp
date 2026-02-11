#include "../include/collision.h"

bool Collision::isColliding(Entity& rect1, Entity& rect2)
{
	bool rect1TouchEnabled = rect1.getComponent<bool>(CommonComponents::TouchEnabled);
	bool rect2TouchEnabled = rect2.getComponent<bool>(CommonComponents::TouchEnabled);
	if (rect1TouchEnabled && rect2TouchEnabled) {
		SDL_FRect r1 = rect1.createRect();
    	SDL_FRect r2 = rect2.createRect();
    	return SDL_HasRectIntersectionFloat(&r1, &r2);
	}
	return false;
}

bool Collision::rectifyCollision(Entity& rect1, Entity& rect2) {
	/*Vector2D rect1Pos = rect1.getComponent<Vector2D>(CommonComponents::Position);
	Vector2D rect2Pos = rect2.getComponent<Vector2D>(CommonComponents::Position);
	Vector2D rect1Pos = rect1.getComponent<Vector2D>(CommonComponents::Position);
	Vector2D rect2Pos = rect2.getComponent<Vector2D>(CommonComponents::Position);*/

	SDL_FRect r1 = rect1.createRect();
    SDL_FRect r2 = rect2.createRect();
	SDL_FRect newRect;
	bool result = SDL_GetRectIntersectionFloat(&r1, &r2, &newRect);

	bool rect1StaticEnabled = rect1.getComponent<bool>(CommonComponents::StaticEnabled);
	bool rect2StaticEnabled = rect2.getComponent<bool>(CommonComponents::StaticEnabled);

	if (rect1StaticEnabled && rect2StaticEnabled) {
        return true;
    }

	Entity* nonStaticRect = nullptr;

	bool dynamicCollision = !rect1StaticEnabled && !rect2StaticEnabled;
	if (!dynamicCollision) {
		if (rect1StaticEnabled) {
			nonStaticRect = &rect2;
		} else {
			nonStaticRect = &rect1;
		}
	}

	if (result) {
		float r1CenterX = r1.x + r1.w * 0.5f;
		float r1CenterY = r1.y + r1.h * 0.5f;
		float r2CenterX = r2.x + r2.w * 0.5f;
		float r2CenterY = r2.y + r2.h * 0.5f;
		
		float posDiff;
		float nonStaticCenterX;
		float nonStaticCenterY;
		float staticCenterX;
		float staticCenterY;

		// Math is based on which rectangle is static and which one is not
		if (nonStaticRect == &rect1) {
			nonStaticCenterX = r1CenterX;
			nonStaticCenterY = r1CenterY;
			staticCenterX = r2CenterX;
			staticCenterY = r2CenterY;
		} else {
			nonStaticCenterX = r2CenterX;
			nonStaticCenterY = r2CenterY;
			staticCenterX = r1CenterX;
			staticCenterY = r1CenterY;
		}

		// If the intersection rectangle seems to be colliding on the left or right
		if (newRect.w < newRect.h) {
			if (staticCenterX < nonStaticCenterX) {
				posDiff = newRect.w;
			}
			else {
				posDiff = -newRect.w;
			}
			if (dynamicCollision) {
				Vector2D rect1Pos = rect1.getComponent<Vector2D>(CommonComponents::Position);
				Vector2D rect1NewPos { rect1Pos.x + (posDiff * -0.5f), rect1Pos.y };
				rect1.setComponent(CommonComponents::Position, rect1NewPos);

				Vector2D rect2Pos = rect2.getComponent<Vector2D>(CommonComponents::Position);
				Vector2D rect2NewPos { rect2Pos.x - (posDiff * 0.5f), rect2Pos.y };
				rect2.setComponent(CommonComponents::Position, rect2NewPos);

				Velocity rect1Velocity = rect1.getComponent<Velocity>(CommonComponents::Velocity);
				Velocity newRect1Velocity { 0.0f, rect1Velocity.direction.y, 0.0f };
				rect1.setComponent(CommonComponents::Velocity, newRect1Velocity);

				Velocity rect2Velocity = rect2.getComponent<Velocity>(CommonComponents::Velocity);
				Velocity newRect2Velocity { 0.0f, rect2Velocity.direction.y, 0.0f };
				rect2.setComponent(CommonComponents::Velocity, newRect2Velocity);

			} else {
				Vector2D nonStaticRectPos = nonStaticRect->getComponent<Vector2D>(CommonComponents::Position);
				Vector2D nonStaticRectNewPos {nonStaticRectPos.x + posDiff, nonStaticRectPos.y};
				nonStaticRect->setComponent(CommonComponents::Position, nonStaticRectNewPos);

				Velocity nonStaticRectVelocity = nonStaticRect->getComponent<Velocity>(CommonComponents::Velocity);
				Velocity newNonStaticRectVelocity{ 0.0f, nonStaticRectVelocity.direction.y, 0.0f };
				nonStaticRect->setComponent(CommonComponents::Velocity, newNonStaticRectVelocity);
			}
		} else { // If the intersection rectangle seems to be colliding on the top or bottom.
			if (staticCenterY < nonStaticCenterY) {
				posDiff = newRect.h;
			}
			else {
				posDiff = -newRect.h;
			}
			if (dynamicCollision) {
				Vector2D rect1Pos = rect1.getComponent<Vector2D>(CommonComponents::Position);
				Vector2D rect1NewPos{ rect1Pos.x, rect1Pos.y + (posDiff * -0.5f) };
				rect1.setComponent(CommonComponents::Position, rect1NewPos);

				Vector2D rect2Pos = rect2.getComponent<Vector2D>(CommonComponents::Position);
				Vector2D rect2NewPos{ rect2Pos.x, rect2Pos.y - (posDiff * 0.5f) };
				rect2.setComponent(CommonComponents::Position, rect2NewPos);

				Velocity rect1Velocity = rect1.getComponent<Velocity>(CommonComponents::Velocity);
				Velocity newRect1Velocity{ rect1Velocity.direction.y, 0.0f, 0.0f };
				rect1.setComponent(CommonComponents::Velocity, newRect1Velocity);

				Velocity rect2Velocity = rect2.getComponent<Velocity>(CommonComponents::Velocity);
				Velocity newRect2Velocity{ rect2Velocity.direction.y, 0.0f, 0.0f };
				rect2.setComponent(CommonComponents::Velocity, newRect2Velocity);

			} else {
				Vector2D nonStaticRectPos = nonStaticRect->getComponent<Vector2D>(CommonComponents::Position);
				Vector2D nonStaticRectNewPos{ nonStaticRectPos.x, nonStaticRectPos.y + posDiff };
				nonStaticRect->setComponent(CommonComponents::Position, nonStaticRectNewPos);

				Velocity nonStaticRectVelocity = nonStaticRect->getComponent<Velocity>(CommonComponents::Velocity);
				Velocity newNonStaticRectVelocity{ nonStaticRectVelocity.direction.x, 0.0f, 0.0f };
				nonStaticRect->setComponent(CommonComponents::Velocity, newNonStaticRectVelocity);
			}
		}
	}
	return result;
}
