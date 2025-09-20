#include "../include/collision.h"

bool Collision::isColliding(RectEntity& rect1, RectEntity& rect2)
{
	if (rect1.touchEnabled && rect2.touchEnabled) {
		SDL_FRect r1 = rect1.createRect();
    	SDL_FRect r2 = rect2.createRect();
    	return SDL_HasRectIntersectionFloat(&r1, &r2);
	}
	return false;
}

bool Collision::rectifyCollision(RectEntity& rect1, RectEntity& rect2) {
	SDL_FRect r1 = rect1.createRect();
    SDL_FRect r2 = rect2.createRect();
	SDL_FRect newRect;
	bool result = SDL_GetRectIntersectionFloat(&r1, &r2, &newRect);

	if (rect1.staticEnabled && rect2.staticEnabled) {
        return true;
    }

	RectEntity* nonStaticRect = nullptr;

	bool dynamicCollision = !rect1.staticEnabled && !rect2.staticEnabled;
	if (!dynamicCollision) {
		if (rect1.staticEnabled) {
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
				rect1.position.x += posDiff * -0.5f;
				rect2.position.x -= posDiff * 0.5f;
				rect1.velocity.direction.x = 0.0f;
            	rect2.velocity.direction.x = 0.0f;
			} else {
				nonStaticRect->position.x += posDiff;
				nonStaticRect->velocity.direction.x = 0.0f;
			}
		} else { // If the intersection rectangle seems to be colliding on the top or bottom.
			if (staticCenterY < nonStaticCenterY) {
				posDiff = newRect.h;
			}
			else {
				posDiff = -newRect.h;
			}
			if (dynamicCollision) {
				rect1.position.y += posDiff * -0.5f;
				rect2.position.y -= posDiff * 0.5f;
				rect1.velocity.direction.y = 0.0f;
            	rect2.velocity.direction.y = 0.0f;
			} else {
				nonStaticRect->position.y += posDiff;
				nonStaticRect->velocity.direction.y = 0.0f;
			}
		}
	}
	return result;
}
