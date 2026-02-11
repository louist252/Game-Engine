/*
* This program will handle entity creation, deletion, and their properties.
* @author Jacob King (jdking7)
*/
#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "camera.h"
#include "entity.h"
#include "collision.h"
#include <vector>
#include <memory>

class EntityManager {
public:
	/* Create the entity with initial x and y position and */
	Entity& createEntity(float xPos, float yPos, float xSize, float ySize, bool serverOwned);

	void destroyEntity(Entity& entity, bool isServer); // Setup an entity to be eventually destroyed, just so the server can be notified to destroy the entity

	void destroyEntities(bool isServer); // Destroy all entities

	void freeEntity(Entity& entity); // Actually remove entity from memory if they should be destroyed

	void freeEntities();

	int getEntityIndexFromID(int64_t id); // Get an entity index from it's ID

	std::vector<EntityPacket> createEntityPackets(std::optional<bool> ownerFilter = std::nullopt); // Create packets to send over the network representing game objects

	void applyPackets(std::vector<EntityPacket> packets, bool serverOwned); // Apply the packets retrieved to change the game state

	void clearEntities(); // Free all entities from memory

	/* Return the list of entity */
	std::vector<std::unique_ptr<Entity>>& getEntityList();

	bool isColliding(Entity& entity);

	/* Resolve collisions */
	void resolveCollisions();

	/* Render all entities*/
	void renderAll(SDL_Renderer *renderer, Camera *camera);

private:
	std::vector<std::unique_ptr<Entity>> entityList;

	std::mutex m;
};