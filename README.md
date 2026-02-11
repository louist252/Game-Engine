# Group 16 Game Engine Design Document
## Task 1: Core Graphics Setup
- **Overview**
  - The core setup of our graphic system is in engine.cpp. The constructor of the engine object instantiates the window and renderer. These bits of code were carried from Dr.Card's demo exercise. In engine.cpp, an update function clears the screen and renders all entities.
- **Functions**
  - Engine::Update() | clears and renders the screen and objects, it also applies physics and collision through entitymanager.
  - Engine::Engine | creates the window and renderer and stores them in private fields
  - Engine::~Engine | destroys the renderer and window and calls entity manager to destroy all entities
  - Engine::isRunning | returns the running variable
  - Engine::GetRenderer | returns the renderer of the engine
  - Engine::CreateEntity | creates a new entity using entity manager
  - Engine::DestroyEntity | destroys an entity using entity manager
  - Engine::Clear | sets the background color and clears the screen of all objects
## Task 2: Entity System
- **Overview**
  - There are 3 parts to this system: entity, rectentity, and entitymanager. Entity.h serves as the abstract class holding the position and size and how it interacts with other entities and systems(collision and physics). Rectentity.h, and rectentity.cpp are is a child class to entity that provides a function on how to render it and additional data like textures. Properties like position, size, etc can be changed through the fields in the RectEntity object as well. Entitymanager.cpp is a singleton class that the engine holds that is in charge of creating, destroying, rendering, and detecting collisions between entities(using collision.cpp). Basically the engine delegates to the entitymanager class to manage entities.
- **Functions**
  -  EntityManager::renderAll | calls the render function of each entity.
  -  EntityManager::createEntity | creates an entity and adds it to a list of entities
  -  EntityManager::destroyEntity | destroys a given entity and removes it from the list of entities
  -  EntityManager::resolveCollision | checks collisions between entities and resolves them using collision function rectifyCollision
  -  EntityManager::getEntityList | returns the list of all entities
  -  RectEntity::SetTexture | gives the rectangle a texture based on the renderer and file given.
  -  RectEntity::createRect | creates a rectangle object based on the entity position and size fields
## Task 3: Physics System
- **Overview**
  - Physics.cpp and Physics.h hold definitions for static functions that allow the game to change, get, and apply gravity.
- **Functions**
  - Physics::setGravity | sets the gravity field.
  - Physics::getGravity | gets the gravity field.
  - Physics::applyGravity | goes through every object that has physics and applies the gravity to the velocity of the entity.
## Task 4: Input Handling System
- **Overview**
  - Input is provided through input.cpp and input.h. They provide a static function that detects when a key is pressed.
- **Functions**
  - Input::isKeyPressed | returns true or false depending on whether or not a certain key was pressed, uses SDL_GetKeyboardState to implement it.
## Task 5: Collision Detection System
- **Overview**
  - Collision.cpp and Collision.h provides static methods to detect collision.
- **Functions**
  - Collision::isColliding | detects whether or not 2 rectangles are intersecting or not
  - Collision::rectifyCollision | detects collision and then "fixes" the collision by moving the entity back to where it wasn't colliding.

## Misc
**Structs.h**
- **Overview**
  - Provides 2 stucts, Vector2D and Velocity, which is used by entities to set their positions and velocities.
