/*
* This program will handle entity creation, deletion, and their properties.
* @author Jacob King (jdking7)
*/
#include <SDL3_image/SDL_image.h>
#include "rectentity.h"
#include "collision.h"
#include <vector>
#include <memory>

class EntityManager {
public:
	/* Create the entity with initial x and y position and */
	RectEntity& createEntity(float xPos, float yPos, float xSize, float ySize);

	void destroyEntity(RectEntity& entity);

	void clearEntities();

	/* Set the texture of the entity */
	void setTexture(RectEntity entity, SDL_Renderer* renderer, const char* file);

	/* Set the velocity of the entity (for moveable objects) */
	void updateVelocity(RectEntity entity, float xVel, float yVel);

	/* Return the list of entity */
	std::vector<std::unique_ptr<RectEntity>>& getEntityList();

	/* Resolve collisions */
	void resolveCollisions();

	/* Render all entities*/
	void renderAll(SDL_Renderer *renderer);

private:
	std::vector<std::unique_ptr<RectEntity>> entityList;
};