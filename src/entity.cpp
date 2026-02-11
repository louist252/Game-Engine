#include "../include/entity.h"

void Entity::setComponent(const std::string& key, Component value)
{
	components[key] = value;
}

bool Entity::hasComponent(const std::string& key) const
{
	return components.find(key) != components.end();
}

SDL_FRect Entity::createRect()
{	
	Vector2D position = this->getComponent<Vector2D>(CommonComponents::Position);
	Vector2D size = this->getComponent<Vector2D>(CommonComponents::Size);
	return SDL_FRect{ position.x, position.y, size.x, size.y };
}