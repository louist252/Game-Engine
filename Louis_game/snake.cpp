#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <cmath>
#include <vector>
#include <deque>
#include "../include/engine.h"
#include "../include/memoryallocator.h"

// Consts for board
const int GRID_SIZE = 20;
const int GRID_WIDTH = 40;
const int GRID_HEIGHT = 30;
const int CAPACITY = GRID_WIDTH * GRID_HEIGHT; // Max possible snake length

// Speed constants
const float NORMAL_SPEED = 0.15f; // Normal move speed
const float BOOST_SPEED = 0.05f; // Speed boost (3x faster)

// Direction
enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
};

// Snake body/segment
struct SnakeSegment {
    int gridX;
    int gridY;
    Entity* body;
    int memSlotId; // Track memory pool slot for this entity
};

// Gmae state
std::deque<SnakeSegment> snake;
Entity* food = nullptr;
int foodMemSlotId = -1; // Memory slot for food
int foodGridX = 0;
int foodGridY = 0;
Direction currentDir;
Direction nextDir;
float moveTimer = 0.0f;
float currentMoveDelay = NORMAL_SPEED;
bool isBoosting = false;
bool gameOver = false;
int score = 0;
MemoryAllocator* allocator = nullptr;


// Event names for sake of convenience
const std::string EVENT_MOVE_UP = "move_up";
const std::string EVENT_MOVE_DOWN = "move_down";
const std::string EVENT_MOVE_LEFT = "move_left";
const std::string EVENT_MOVE_RIGHT = "move_right";
const std::string EVENT_BOOST_UP = "boost_up";
const std::string EVENT_BOOST_DOWN = "boost_down";
const std::string EVENT_BOOST_LEFT = "boost_left";
const std::string EVENT_BOOST_RIGHT = "boost_right";
const std::string EVENT_RESTART = "restart";

// Coords to grid on screen
Vector2D gridToScreen(int gridX, int gridY) {
    return Vector2D{ (float)gridX * GRID_SIZE, (float)gridY * GRID_SIZE };
}

// Create entity using memory pool
Entity* createPooledEntity(Engine& engine, float xPos, float yPos, float xSize, float ySize, int& outSlotId) {
    // Use engine's entity creation (this registers it for rendering)
    Entity* entity = &engine.CreateEntity(xPos, yPos, xSize, ySize);

    // Allocate a slot from memory pool to track it
    outSlotId = allocator->alloc();

    if (outSlotId == -1) {
        return nullptr;
    }

    // Disable physics and collision
    entity->setComponent(CommonComponents::PhysicsEnabled, false);
    entity->setComponent(CommonComponents::CollisionEnabled, false);

    return entity;
}

// Destroy pooled entity
void destroyPooledEntity(Engine& engine, Entity* entity, int slotId) {
    if (entity != nullptr && slotId >= 0) {
        engine.DestroyEntity(*entity);
        allocator->freeSlot(slotId);
    }
}

// Helper function to spawn food
void spawnFood(Engine& engine) {
    if (food != nullptr) {
        destroyPooledEntity(engine, food, foodMemSlotId);
        food = nullptr;
        foodMemSlotId = -1;
    }

    int foodX, foodY;
    bool validPos = false;

    while (!validPos) {
        foodX = rand() % GRID_WIDTH;
        foodY = rand() % GRID_HEIGHT;
        validPos = true;

        for (const auto& segment : snake) {
            if (segment.gridX == foodX && segment.gridY == foodY) {
                validPos = false;
                break;
            }
        }
    }

    foodGridX = foodX;
    foodGridY = foodY;

    Vector2D foodPos = gridToScreen(foodX, foodY);
    food = createPooledEntity(engine, foodPos.x, foodPos.y, GRID_SIZE, GRID_SIZE, foodMemSlotId);

    if (food == nullptr) {
        return;
    }

    food->setComponent(CommonComponents::Color, SDL_Color{ 255, 0, 0, 255 });
}

// Initialize the snake
void initSnake(Engine& engine) {
    for (int i = 0; i < 3; i++) {
        int gridX = 10 - i;
        int gridY = 10;
        Vector2D pos = gridToScreen(gridX, gridY);

        int slotId;
        Entity* segment = createPooledEntity(engine, pos.x, pos.y, GRID_SIZE, GRID_SIZE, slotId);

        if (segment == nullptr) {
            continue;
        }

        segment->setComponent(CommonComponents::Color, SDL_Color{ 255, 255, 255, 255 });

        SnakeSegment snakeSegment;
        snakeSegment.gridX = gridX;
        snakeSegment.gridY = gridY;
        snakeSegment.body = segment;
        snakeSegment.memSlotId = slotId;

        snake.push_back(snakeSegment);
    }

    currentDir = RIGHT;
    nextDir = RIGHT;
}

// A bunch of even handlers for diff input events

// Basic movement handlers
class MoveUpHandler : public EventHandler {
public:
    void onEvent(Event e) override {
        if (currentDir != DOWN) {
            nextDir = UP;
        }
        isBoosting = false;
        currentMoveDelay = NORMAL_SPEED;
    }
};

class MoveDownHandler : public EventHandler {
public:
    void onEvent(Event e) override {
        if (currentDir != UP) {
            nextDir = DOWN;
        }
        isBoosting = false;
        currentMoveDelay = NORMAL_SPEED;
    }
};

class MoveLeftHandler : public EventHandler {
public:
    void onEvent(Event e) override {
        if (currentDir != RIGHT) {
            nextDir = LEFT;
        }
        isBoosting = false;
        currentMoveDelay = NORMAL_SPEED;
    }
};

class MoveRightHandler : public EventHandler {
public:
    void onEvent(Event e) override {
        if (currentDir != LEFT) {
            nextDir = RIGHT;
        }
        isBoosting = false;
        currentMoveDelay = NORMAL_SPEED;
    }
};

// Boost handlers for chords
class BoostUpHandler : public EventHandler {
public:
    void onEvent(Event e) override {
        if (currentDir != DOWN) {
            nextDir = UP;
        }
        isBoosting = true;
        currentMoveDelay = BOOST_SPEED;
    }
};

class BoostDownHandler : public EventHandler {
public:
    void onEvent(Event e) override {
        if (currentDir != UP) {
            nextDir = DOWN;
        }
        isBoosting = true;
        currentMoveDelay = BOOST_SPEED;
    }
};

class BoostLeftHandler : public EventHandler {
public:
    void onEvent(Event e) override {
        if (currentDir != RIGHT) {
            nextDir = LEFT;
        }
        isBoosting = true;
        currentMoveDelay = BOOST_SPEED;
    }
};

class BoostRightHandler : public EventHandler {
public:
    void onEvent(Event e) override {
        if (currentDir != LEFT) {
            nextDir = RIGHT;
        }
        isBoosting = true;
        currentMoveDelay = BOOST_SPEED;
    }
};

// Restart handler
class RestartHandler : public EventHandler {
private:
    Engine* enginePtr;
public:
    RestartHandler(Engine* engine) : enginePtr(engine) {}

    void onEvent(Event e) override {
        if (gameOver) {
            for (auto& segment : snake) {
                destroyPooledEntity(*enginePtr, segment.body, segment.memSlotId);
            }
            snake.clear();

            if (food != nullptr) {
                destroyPooledEntity(*enginePtr, food, foodMemSlotId);
                food = nullptr;
                foodMemSlotId = -1;
            }

            initSnake(*enginePtr);
            spawnFood(*enginePtr);
            gameOver = false;
            score = 0;
            moveTimer = 0.0f;
            isBoosting = false;
            currentMoveDelay = NORMAL_SPEED;

        }
    }
};

// Set up all input bidndings/event-raisings
void setupInputBindings(Engine& engine,
    MoveUpHandler* moveUpHandler,
    MoveDownHandler* moveDownHandler,
    MoveLeftHandler* moveLeftHandler,
    MoveRightHandler* moveRightHandler,
    BoostUpHandler* boostUpHandler,
    BoostDownHandler* boostDownHandler,
    BoostLeftHandler* boostLeftHandler,
    BoostRightHandler* boostRightHandler,
    RestartHandler* restartHandler) {
    InputManager* inputManager = engine.GetInputManager();
    EventManager* eventManager = engine.GetEventManager();

    // Bind basic inputs
    inputManager->bindKey(SDL_SCANCODE_W, EVENT_MOVE_UP, InputManager::InputType::SingleComplex);
    inputManager->bindKey(SDL_SCANCODE_S, EVENT_MOVE_DOWN, InputManager::InputType::SingleComplex);
    inputManager->bindKey(SDL_SCANCODE_A, EVENT_MOVE_LEFT, InputManager::InputType::SingleComplex);
    inputManager->bindKey(SDL_SCANCODE_D, EVENT_MOVE_RIGHT, InputManager::InputType::SingleComplex);
    
    // Bind restart key
    inputManager->bindKey(SDL_SCANCODE_R, EVENT_RESTART, InputManager::InputType::Simple);

    // Bind chords for boost (Shift + Direction)
    inputManager->bindChord({ SDL_SCANCODE_LSHIFT, SDL_SCANCODE_W }, EVENT_BOOST_UP);
    inputManager->bindChord({ SDL_SCANCODE_LSHIFT, SDL_SCANCODE_S }, EVENT_BOOST_DOWN);
    inputManager->bindChord({ SDL_SCANCODE_LSHIFT, SDL_SCANCODE_A }, EVENT_BOOST_LEFT);
    inputManager->bindChord({ SDL_SCANCODE_LSHIFT, SDL_SCANCODE_D }, EVENT_BOOST_RIGHT);


    // Register event handlers for all events
    eventManager->registerEvent({ EVENT_MOVE_UP }, moveUpHandler);
    eventManager->registerEvent({ EVENT_MOVE_DOWN }, moveDownHandler);
    eventManager->registerEvent({ EVENT_MOVE_LEFT }, moveLeftHandler);
    eventManager->registerEvent({ EVENT_MOVE_RIGHT }, moveRightHandler);
    eventManager->registerEvent({ EVENT_BOOST_UP }, boostUpHandler);
    eventManager->registerEvent({ EVENT_BOOST_DOWN }, boostDownHandler);
    eventManager->registerEvent({ EVENT_BOOST_LEFT }, boostLeftHandler);
    eventManager->registerEvent({ EVENT_BOOST_RIGHT }, boostRightHandler);
    eventManager->registerEvent({ EVENT_RESTART }, restartHandler);
}


void updateSnake(Engine& engine, float deltaTime) {
    if (gameOver) return;

    moveTimer += deltaTime;

    // Use current move delay (either normal or boosted)
    if (moveTimer >= currentMoveDelay) {
        moveTimer = 0.0f;
        currentDir = nextDir;

        SnakeSegment& head = snake.front();
        int newX = head.gridX;
        int newY = head.gridY;

        switch (currentDir) {
        case UP:
            newY--;
            break;
        case DOWN:
            newY++;
            break;
        case LEFT:
            newX--;
            break;
        case RIGHT:
            newX++;
            break;
        }

        // Check wall collision
        if (newX < 0 || newX >= GRID_WIDTH || newY < 0 || newY >= GRID_HEIGHT) {
            gameOver = true;
            return;
        }

        // Check self collision
        for (const auto& segment : snake) {
            if (segment.gridX == newX && segment.gridY == newY) {
                gameOver = true;
                return;
            }
        }

        // Check food collision
        bool ateFood = false;
        if (food != nullptr) {
            if (newX == foodGridX && newY == foodGridY) {
                ateFood = true;
                score++;
            }
        }

        // Add new head
        Vector2D newPos = gridToScreen(newX, newY);
        int newSlotId;
        Entity* newHead = createPooledEntity(engine, newPos.x, newPos.y, GRID_SIZE, GRID_SIZE, newSlotId);

        if (newHead == nullptr) {
            gameOver = true;
            return;
        }


        SnakeSegment newSegment;
        newSegment.gridX = newX;
        newSegment.gridY = newY;
        newSegment.body = newHead;
        newSegment.memSlotId = newSlotId;

        snake.push_front(newSegment);

        // Remove tail if didn't eat food
        if (!ateFood) {
            SnakeSegment& tail = snake.back();
            destroyPooledEntity(engine, tail.body, tail.memSlotId);
            snake.pop_back();
        }
        else {
            spawnFood(engine);
        }
    }
}


int main(int argc, char* argv[]) {
    srand(time(NULL));

    Engine engine(GRID_WIDTH * GRID_SIZE, GRID_HEIGHT * GRID_SIZE, false, false);

    // Initialize memory allocator for pooled memory management
    allocator = new MemoryAllocator(sizeof(Entity), CAPACITY + 1);

    printf("Controls:\n");
    printf("WASD - Move snake\n");
    printf("SHIFT + WASD - Speed boost! (3x faster)\n");
    printf("R - Restart after game over\n");
    
    MoveUpHandler moveUpHandler;
    MoveDownHandler moveDownHandler;
    MoveLeftHandler moveLeftHandler;
    MoveRightHandler moveRightHandler;
    BoostUpHandler boostUpHandler;
    BoostDownHandler boostDownHandler;
    BoostLeftHandler boostLeftHandler;
    BoostRightHandler boostRightHandler;
    RestartHandler restartHandler(&engine);

    setupInputBindings(engine,
        &moveUpHandler,
        &moveDownHandler,
        &moveLeftHandler,
        &moveRightHandler,
        &boostUpHandler,
        &boostDownHandler,
        &boostLeftHandler,
        &boostRightHandler,
        &restartHandler);

    initSnake(engine);
    spawnFood(engine);


    // Game loop
    while (engine.isRunning()) {
        Time* timeline = engine.GetTimeline();
        float deltaTime = timeline->GetDeltaTime();

        // Update game state
        updateSnake(engine, deltaTime);

        engine.Update();
    }


    return 0;
}