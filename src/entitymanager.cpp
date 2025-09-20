#include "../include/entitymanager.h"
/*
* This program will handle entity creation, deletion, and their properties.
* @author Jacob King (jdking7)
*/

enum class EntityType {Rect};


RectEntity& EntityManager::createEntity(float xPos, float yPos, float xSize, float ySize)
{
	// Add a new entity to the back of the list
	entityList.push_back(std::make_unique<RectEntity>());
    RectEntity& entity = *entityList.back(); 

	// Set the position and size of the new entity
	entity.position.x = xPos;
	entity.position.y = yPos;
	entity.xSize = xSize;
	entity.ySize = ySize;
	return entity;
}

void EntityManager::destroyEntity(RectEntity& destroyingEntity)
{
	for (int i = 0; i < entityList.size(); i++) { // Loop through every entity to find the one we want to destroy
		if (entityList[i].get() == &destroyingEntity) { // If we found it
			if (destroyingEntity.texture) { // Destroy it's texture first
				SDL_DestroyTexture(destroyingEntity.texture);
			}
			entityList.erase(entityList.begin() + i); // Then remove it from the entity list
		}
	}
}

void EntityManager::clearEntities() {
	entityList.clear();
}



void EntityManager::renderAll(SDL_Renderer *renderer) 
{
	// Call each entities render function
	for (auto& entity : entityList) {
		entity->Render(renderer);
	}
}

void EntityManager::resolveCollisions() 
{
	// Call each pair of entities and check if they are colliding or not
	for (int i = 0; i + 1 < entityList.size(); ++i) {
        for (int j = i + 1; j < entityList.size(); ++j) {
            RectEntity& a = *entityList[i];
            RectEntity& b = *entityList[j];

			if (a.collisionEnabled && b.collisionEnabled) {
				Collision::rectifyCollision(a, b);
			}
		}
	}
}

std::vector<std::unique_ptr<RectEntity>>& EntityManager::getEntityList()
{
	return entityList;
}