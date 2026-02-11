# Group 16 Game Engine Design Document

## Collision (collision.cpp and collision.h)
- **Overview**
  - Collision.cpp and Collision.h provides static methods to detect collision.
- **Functions**
  - bool Collision::isColliding(RectEntity& rect1, RectEntity& rect2) | detects whether or not 2 rectangles are intersecting or not
  - bool Collision::rectifyCollision(RectEntity& rect1, RectEntity& rect2) | detects collision and then "fixes" the collision by moving the entity back to where it wasn't colliding.

## Engine (engine.cpp and engine.h)
- **Overview**
  - This class provides the base functionality of the engine. It provides ways of renderering and manipulating game objects. It also provides networking and threading capability to the game.
- **Functions**
  - void Engine::Update() | clears and renders the screen and objects, it also applies physics and collision through entitymanager.
  - Engine::Engine() | creates the window and renderer and stores them in private fields
  - Engine::~Engine() | destroys the renderer and window and calls entity manager to destroy all entities
  - void Engine::isRunning() | returns the running variable
  - SDL_Renderer *void Engine::GetRenderer() | returns the renderer of the engine
  - RectEntity& Engine::CreateEntity(float xPos, float yPos, float xSize, float ySize) | creates a new entity using entity manager
  - void Engine::DestroyEntity() | destroys an entity using entity manager
  - void Engine::Clear() | sets the background color and clears the screen of all objects
  - void Engine::ClientInitialize() | Initialize client by getting the port number they need to use to request with
  - void Engine::ServerInitialize() | Intialize server by putting threads on ports
  - void Engine::HandleRequest(int port) | Get request from client, change game state, then reply saying you got the message
  - void Engine::HandleClient() | Send request as the client to give server the data it needs 
  - bool Engine::IsServer() | Returns whether or not this engine is a server or not
  - void Engine::HandleIncomingClients() | Reply to client and publish changes

## Physics (physics.cpp and physics.h)
- **Overview**
  - Physics.cpp and Physics.h hold definitions for static functions that allow the game to change, get, and apply gravity.
- **Functions**
  - Physics::setGravity | sets the gravity field.
  - Physics::getGravity | gets the gravity field.
  - Physics::applyGravity | goes through every object that has physics and applies the gravity to the velocity of the entity.

## Input (input.cpp and input.h)
- **Overview**
  - Input is provided through input.cpp and input.h. They provide a static function that detects when a key is pressed.
- **Functions**
  - Input::isKeyPressed | returns true or false depending on whether or not a certain key was pressed, uses SDL_GetKeyboardState to implement it.

## Structs (structs.h)
- **Overview**
  - Provides 4 stucts, The first twoVector2D and Velocity are used by entities to set their positions and velocities. SharedData is used to share information amongst threads. EntityPacket is the structure passed between server and client to send game object information.

## ThreadPool (threadpool.cpp and threadpool.h)
- **Overview**
  - Provides methods to add "jobs" or functions to a queue, where threads can handle them, enabling multithreading and improving performance.
- **Functions**
  - Threadpool::Threadpool(size_t numThreads) | Constructor that creates a pool of threads, given the amount wanted
  - Threadpool::~Threadpool() | Destructor that joins the threads before the program ends
  - void Threadpool::QueueJob(std::function<void()> job) | Gives a job to the thread pool to execute
  - void Threadpool::Wait() | Wait until all active jobs are done before continuing
  - void Threadpool::WorkerLoop() | Allocates a thread to a job when available

## Entity (entity.h, rectentity.h, and rectentity.cpp)
- **Overview**
  - Game objects in our engine, are defined by the class above. Entity serves as the abstract class with getters and setters and virtual functions to implement. Rectentity has more specific properties such as having a SDL_Rect and texture.
- **Functions**
  - Getters and Setters for each property
  - voidRectEntity::SetTexture | Gives the rectangle a texture based on the renderer and file given.
  - SDL_Rect RectEntity::createRect() | Creates a rectangle object based on the entity position and size fields
  - void RectEntity::Render(SDL_Renderer* renderer) | Gives instructions on how SDL will render this object.

## EntityManager (entitymanager.cpp, entitymanager.h)
- **Overview**
  - Entitymanager.cpp is a singleton class that the engine holds that is in charge of creating, destroying, rendering, and detecting collisions between entities(using collision.cpp). Basically the engine delegates to the entitymanager class to manage entities.
- **Functions**
  - void EntityManager::renderAll(SDL_Renderer *renderer) | Calls the render function of each entity.
  - RectEntity& EntityManager::createEntity(float xPos, float yPos, float xSize, float ySize, bool serverOwned) | Creates an entity and adds it to a list of entities
  - void EntityManager::destroyEntity(RectEntity& entity) | Destroys a given entity and removes it from the list of entities
  - void EntityManager::resolveCollision() | Checks collisions between entities and resolves them using collision function rectifyCollision
  - std::vector<std::unique_ptr<RectEntity>>& EntityManager::getEntityList() | Returns the list of all entities
  - int EntityManager::getEntityIndexFromID(int64_t id) | Gives the index of the entity in the list of objects via an entity's ID
  - std::vector<EntityPacket> EntityManager::createEntityPackets(std::optional<bool> ownerFilter) | Creates packets for either the client or the server to send to the other
  - void EntityManager::applyPackets(std::vector<EntityPacket> packets, bool isServer) | Applies packet(s) that is recieved to the game state
  - void EntityManager::clearEntities() | Destroys all entities, used before engine is destroyed

## Time (time.cpp and time.h)
- **Overview**
  - Provides timelines that can used to represent time anyway needed, ie. game time, real time, etc. Timelines can also anchor to each other and can be paused and unpaused. 
- **Functions**
  - Time(Time* anchor, double tic) | Constructor that anchors to a timeline(if given) and increments at a given tic
  - int64_t GetTime() | Get amount of ticks that passed since start of this timeline
  - double GetDeltaTime() | Get the delta time of the timeline(difference in time between GetTime calls
  - int64_t GetCurrentTime() | Get the current time in nanoseconds since the beginning
  - int64_t GetTicNS() | Get the tic in nanoseconds of the timeline
  - double GetTic() | Get the tic of the timeline
  - void ChangeScale(double scale) | Changes the scale of the timeline
  - void Pause(); | Pauses the timeline
  - bool isPaused(); | Returns whether or not this timeline is paused
  - void Continue(); | Unpauses the timeline
