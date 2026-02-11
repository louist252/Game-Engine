#pragma once
#include "structs.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <mutex>
#include <variant>
#include <map>
#include <functional>


// A type alias for a std::variant that can hold different data types for a component.
using Component = std::variant<int64_t, int, float, bool, SDL_Color, std::string, Vector2D, Velocity, SDL_Texture*>;

namespace Shapes {
	inline std::string Rectangle      = "Rectangle"; // Rectangle shape
}

namespace CommonComponents {
    inline std::string Shape            = "Shape"; // Shape component
    inline std::string Position         = "Position"; // Position component
    inline std::string Size             = "Size"; // Size component
    inline std::string Velocity         = "Velocity"; // Velocity component
	inline std::string Destroying       = "Destroying"; // Whether or not the entity is being destroyed
	inline std::string DestroyTimer     = "DestroyTimer"; // How many frames the object will persist before being destroyed
    inline std::string EntityID         = "EntityID"; // ID component
    inline std::string Texture          = "Texture"; // Texture component
	inline std::string TexturePath      = "TexturePath"; // Component that holds the string path to the texture
	inline std::string Color            = "Color"; // Color component
    inline std::string CollisionEnabled = "CollisionEnabled"; // Can the object be moved by collisions
    inline std::string StaticEnabled    = "StaticEnabled"; // Object can't be moved via collisions
    inline std::string TouchEnabled     = "TouchEnabled"; // Object can detect collisions but won't necessarily do anything in response
    inline std::string PhysicsEnabled   = "PhysicsEnabled"; // Physics can enact on the object
    inline std::string ServerOwned      = "ServerOwned"; // ServerOwned component
	inline std::string CurrentFrame	    = "CurrentFrame";
	inline std::string FrameNum		    = "FrameNum";
}

class Entity {
public:
	// The map that stores the object's components.
    std::map<std::string, Component> components;

    /**
     * @brief Sets or updates a component on the GameObject.
     * @param key The name of the component.
     * @param value The value of the component.
     */
	void setComponent(const std::string& key, Component value);


    /**
     * @brief Retrieves a component's value, casting it to the specified type.
     * @tparam T The expected data type of the component.
     * @param key The name of the component to retrieve.
     * @return The value of the component cast to type T.
     */
    template <typename T>
    T getComponent(const std::string& key) {
        // Template implementations must be in the header file.
        return std::get<T>(components.at(key));
    }

    /**
     * @brief Checks if the GameObject has a specific component.
     * @param key The name of the component to check for.
     * @return True if the component exists, false otherwise.
     */
    bool hasComponent(const std::string& key) const;


	SDL_FRect createRect();
protected:
	mutable std::mutex m; // Engine is multithreaded so use mutex to be thread safe
};