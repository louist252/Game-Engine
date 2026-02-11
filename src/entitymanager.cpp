#include "../include/entitymanager.h"
#include <chrono>
/*
* This program will handle entity creation, deletion, and their properties.
* @author Jacob King (jdking7)
*/

Entity& EntityManager::createEntity(float xPos, float yPos, float xSize, float ySize, bool serverOwned)
{
	std::lock_guard<std::mutex> lock(m);
	auto entity = std::make_unique<Entity>();

	// Set the position of the entity
	Vector2D newPos{ xPos, yPos };
	entity->setComponent(CommonComponents::EntityID, static_cast<int64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));// Create a unique id via the high_resolution_clock, not a great idea but it works for now
	entity->setComponent(CommonComponents::Position, newPos);

	Velocity velocity{ 0.0f, 0.0f, 0.0f };
	entity->setComponent(CommonComponents::Velocity, velocity);

	// Set the size of the entity
	Vector2D newSize{ xSize, ySize };
	entity->setComponent(CommonComponents::Size, newSize);

	// Default shape is rectangle
	entity->setComponent(CommonComponents::Shape, std::string(Shapes::Rectangle));

	// Default color is white
	entity->setComponent(CommonComponents::Color, SDL_Color{ 255, 255, 255, 255 });

	// Set whether or not the entity is owned by the server
	entity->setComponent(CommonComponents::ServerOwned, serverOwned);

	// Set base collision fields
	entity->setComponent(CommonComponents::PhysicsEnabled, false);
	entity->setComponent(CommonComponents::CollisionEnabled, true);
	entity->setComponent(CommonComponents::TouchEnabled, true);
	entity->setComponent(CommonComponents::StaticEnabled, true);

	// Entity is not being destroyed
	entity->setComponent(CommonComponents::Destroying, false);
	entity->setComponent(CommonComponents::DestroyTimer, 0);

	// Add entity to a list of entities
	entityList.push_back(std::move(entity));

	// Return the created entity
	return *entityList.back();
}

void EntityManager::destroyEntities(bool isServer) {
	std::lock_guard<std::mutex> lock(m);
	for (auto& entityPtr : entityList) {
		Entity& entity = *entityPtr;
		if (entity.getComponent<bool>(CommonComponents::ServerOwned) == isServer) {
			entity.setComponent(CommonComponents::Destroying, true);
		}
	}
}

void EntityManager::destroyEntity(Entity& destroyingEntity, bool isServer)
{
	std::lock_guard<std::mutex> lock(m);
	if (!destroyingEntity.hasComponent(CommonComponents::ServerOwned)) return;

	const bool serverOwned = destroyingEntity.getComponent<bool>(CommonComponents::ServerOwned);
	if (serverOwned == isServer) {
		destroyingEntity.setComponent(CommonComponents::Destroying, true);
	}
}

void EntityManager::freeEntity(Entity& freeingEntity) {
	std::lock_guard<std::mutex> lock(m);
	for (int i = 0; i < entityList.size(); i++) { // Loop through every entity to find the one we want to destroy
		if (entityList[i].get() == &freeingEntity) { // If we found it
			if (freeingEntity.hasComponent(CommonComponents::Texture)) {
				SDL_DestroyTexture(freeingEntity.getComponent<SDL_Texture*>(CommonComponents::Texture));
			}
			entityList.erase(entityList.begin() + i); // Then remove it from the entity list
			return;
		}
	}
}

void EntityManager::freeEntities() {
	// Can't just loop through and delete so using an iterator
	std::lock_guard<std::mutex> lock(m);
	for (auto it = entityList.begin(); it != entityList.end(); ) {
		Entity& entity = *(*it);

		if (entity.hasComponent(CommonComponents::Destroying) && entity.getComponent<bool>(CommonComponents::Destroying)) {
			// If the entity is on a timer to be destroyed
			if (entity.hasComponent(CommonComponents::DestroyTimer)) {
				int timer = entity.getComponent<int>(CommonComponents::DestroyTimer);
				if (timer > 0) {
					entity.setComponent(CommonComponents::DestroyTimer, timer - 1);
					++it;
					continue;
				}
			}

			// Otherwise, just free the entity
			if (entity.hasComponent(CommonComponents::Texture)) {
				if (auto tex = entity.getComponent<SDL_Texture*>(CommonComponents::Texture)) {
					SDL_DestroyTexture(tex);
				}
			}
			it = entityList.erase(it);
		}
		else {
			++it;
		}
	}
}

int EntityManager::getEntityIndexFromID(int64_t id) 
{
	for (int i = 0; i < entityList.size(); i++) { // Loop through every entity to find the entity with this ID
		Entity& entity = *entityList[i];
		if (entity.getComponent<int64_t>(CommonComponents::EntityID) == id) { // If we found it
			return i; // Return the place it's at in the list
		}
	}
	return -1; // If it wasn't found, return a -1
}

std::vector<EntityPacket> EntityManager::createEntityPackets(std::optional<bool> ownerFilter)
{
	std::vector<EntityPacket> packetList;
	packetList.reserve(entityList.size());
	for (int i = 0; i < entityList.size(); i++) { // Loop through every entity to find the entity with this ID
		Entity& entity = *entityList[i];
		// We want clients to send their objects back, but not the objects that the server owns, but the server should send back everything it recieves
		if (ownerFilter.has_value() && entity.getComponent<bool>(CommonComponents::ServerOwned) != *ownerFilter) continue;
		EntityPacket newPacket{
			entity.getComponent<int64_t>(CommonComponents::EntityID), // ID
			entity.getComponent<Vector2D>(CommonComponents::Position), // Pos
			entity.getComponent<Velocity>(CommonComponents::Velocity), // Velocity
			entity.getComponent<Vector2D>(CommonComponents::Size), // Size
			entity.getComponent<SDL_Color>(CommonComponents::Color), // Color of the entity
			entity.getComponent<bool>(CommonComponents::PhysicsEnabled), // Physics enabled
			entity.getComponent<bool>(CommonComponents::CollisionEnabled), // Collision enabled
			entity.getComponent<bool>(CommonComponents::TouchEnabled), // Touched
			entity.getComponent<bool>(CommonComponents::StaticEnabled), // Static enabled
			entity.getComponent<bool>(CommonComponents::Destroying) // Is the entity being destroyed
		};

		packetList.emplace_back(newPacket);
	}
	return packetList;
}

void EntityManager::applyPackets(std::vector<EntityPacket> packets, bool isServer)
{
	for (auto packet : packets) {
		int64_t id = packet.entityID;
		int entityIndex = EntityManager::getEntityIndexFromID(id);

		if (entityIndex != -1) { // if the entity was found locally
			Entity& entity = *entityList[entityIndex];

			if (packet.destroying) {
				entity.setComponent(CommonComponents::Destroying, true);
				if (isServer) {
					entity.setComponent(CommonComponents::DestroyTimer, 2);
				}
				else {
					freeEntity(entity);
				}
			}
			else {
				entity.setComponent(CommonComponents::Position, packet.position); // Pos
				entity.setComponent(CommonComponents::Size, packet.size); // Size
				entity.setComponent(CommonComponents::Velocity, packet.velocity); // Velocity
				entity.setComponent(CommonComponents::Color, packet.color); // Color of the entity
				entity.setComponent(CommonComponents::TouchEnabled, packet.touchEnabled); // Touch 
				entity.setComponent(CommonComponents::CollisionEnabled, packet.collisionEnabled); // Collision
				entity.setComponent(CommonComponents::PhysicsEnabled, packet.physicsEnabled); // Physics
				entity.setComponent(CommonComponents::StaticEnabled, packet.staticEnabled); // Static
			}
		}
		else { // If the entity needs to be created
			if (packet.destroying) {
				continue;
			}
			Entity& entity = EntityManager::createEntity(0.0f, 0.0f, 0.0f, 0.0f, !isServer);
			entity.setComponent(CommonComponents::EntityID, packet.entityID);
			entity.setComponent(CommonComponents::Position, packet.position); // Pos
			entity.setComponent(CommonComponents::Size, packet.size); // Size
			entity.setComponent(CommonComponents::Color, packet.color), // Color of the entity
			entity.setComponent(CommonComponents::Velocity, packet.velocity); // Velocity
			entity.setComponent(CommonComponents::TouchEnabled, packet.touchEnabled); // Touch 
			entity.setComponent(CommonComponents::CollisionEnabled, packet.collisionEnabled); // Collision
			entity.setComponent(CommonComponents::PhysicsEnabled, packet.physicsEnabled); // Physics
			entity.setComponent(CommonComponents::StaticEnabled, packet.staticEnabled); // Static
		}
	}
}

void EntityManager::clearEntities() {
	std::lock_guard<std::mutex> lock(m);
	entityList.clear();
}

void EntityManager::renderAll(SDL_Renderer *renderer, Camera *camera) 
{
	std::lock_guard<std::mutex> lock(m);
	// Check which shape the entity is and then render it based on the shape
	for (auto& entity : entityList) {
		if (entity->hasComponent(CommonComponents::Shape)) {
			auto shape = entity->getComponent<std::string>(CommonComponents::Shape);
			if (shape == Shapes::Rectangle) {
				Vector2D position = entity->getComponent<Vector2D>(CommonComponents::Position);
				Vector2D size = entity->getComponent<Vector2D>(CommonComponents::Size);

				Vector2D adjustedPos = Vector2D{ position.x - camera->GetCameraPosition().x, position.y - camera->GetCameraPosition().y };
				// Create the rectangle that will be rendered on the screen
				SDL_FRect rect = {adjustedPos.x, adjustedPos.y, size.x, size.y};

				// Check if the entity has a texture to apply
				bool hasTexture = entity->hasComponent(CommonComponents::Texture);
				bool hasTexturePath = entity->hasComponent(CommonComponents::TexturePath);

				// If the entity has a texture path, but doesn't have a texture, load it
				if (!hasTexture && hasTexturePath) {
					auto texturePath = entity->getComponent<std::string>(CommonComponents::TexturePath);
					entity->setComponent(CommonComponents::Texture, IMG_LoadTexture(renderer, texturePath.c_str())); 
				}
				else if (!hasTexture) { // If no texture was found, just display it's color
					SDL_Color color = entity->getComponent<SDL_Color>(CommonComponents::Color);
					SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
					SDL_RenderFillRect(renderer, &rect);
				} else { // If a texture was found, get the texture size and render the texture on the rectangle
					auto texture = entity->getComponent<SDL_Texture*>(CommonComponents::Texture);
					float texW = 0.0f;
					float texH = 0.0f;
					SDL_GetTextureSize(texture, &texW, &texH);
					
					float frameWidth = texW / entity->getComponent<int>(CommonComponents::FrameNum);
					SDL_FRect sourceRectangle = { // Rectangle that captures a part of the image.
						frameWidth * entity->getComponent<int>(CommonComponents::CurrentFrame),
						0,
						frameWidth,
						texH
					};
					SDL_RenderTexture(renderer, texture, &sourceRectangle, &rect);
				}
			}
		}
	}
}

bool EntityManager::isColliding(Entity& entity)
{
	std::lock_guard<std::mutex> lock(m);

	// Loop through the entities
	for (auto& entityPtr : entityList) {
		Entity& otherEntity = *entityPtr;

		// Skip self
		if (&otherEntity == &entity) {
			continue;
		}

		// Only check if both entities have touch enabled enabled
		if (entity.hasComponent(CommonComponents::TouchEnabled) &&
			otherEntity.hasComponent(CommonComponents::TouchEnabled) &&
			entity.getComponent<bool>(CommonComponents::TouchEnabled) &&
			otherEntity.getComponent<bool>(CommonComponents::TouchEnabled)) {

			// if a collision was found
			if (Collision::isColliding(entity, otherEntity)) {
				return true;
			}
		}
	}

	return false;
}

void EntityManager::resolveCollisions() 
{
	std::lock_guard<std::mutex> lock(m);
	// Call each pair of entities and check if they are colliding or not
	for (int i = 0; i + 1 < entityList.size(); ++i) {
        for (int j = i + 1; j < entityList.size(); ++j) {
            Entity& a = *entityList[i];
			Entity& b = *entityList[j];

			if (a.getComponent<bool>(CommonComponents::CollisionEnabled) && 
				b.getComponent<bool>(CommonComponents::CollisionEnabled)) {
				Collision::rectifyCollision(a, b);
			}
		}
	}
}

std::vector<std::unique_ptr<Entity>>& EntityManager::getEntityList()
{
	std::lock_guard<std::mutex> lock(m);
	return entityList;
}