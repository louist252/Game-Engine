//#include <zmq.hpp>
#include <thread>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "../include/engine.h"
#include "../include/collision.h"
#include "../include/physics.h"
#include "../include/input.h"
#include <inttypes.h>
#include <chrono>

// For network interaction
static bool gPurple = false;
class OnNetToggle : public EventHandler {
public:
    OnNetToggle(Entity* target) : target(target) {}
    void onEvent(Event e) override {
        if (e.name != "NetToggle" || !target) return;
        gPurple = !gPurple;
        SDL_Color c = gPurple ? SDL_Color{ 128, 0, 128, 255 }  // purple
        : SDL_Color{ 0, 255, 255, 255 };
        target->setComponent(CommonComponents::Color, c);
    }
private:
    Entity* target;
};

int main(int argc, char* argv[]) {
    Engine engine(1920, 1080, true);

    Entity& platform1 = engine.CreateEntity(-50.0f, 900.0f, 850.0f, 150.0f);
    platform1.setComponent(CommonComponents::CollisionEnabled, true);

    Entity& platform2 = engine.CreateEntity(-500.0f, 900.0f, 200.0f, 150.0f);
    platform2.setComponent(CommonComponents::CollisionEnabled, true);
    platform2.setComponent(CommonComponents::Color, SDL_Color{ 0, 255, 0, 255 });

    Entity& platform3 = engine.CreateEntity(-500.0f, 300.0f, 200.0f, 150.0f);
    platform3.setComponent(CommonComponents::CollisionEnabled, true);
    platform3.setComponent(CommonComponents::Color, SDL_Color{ 0, 255, 255, 255 });

    OnNetToggle netToggleHandler(&platform3);
    engine.GetEventManager()->registerEvent({ "NetToggle" }, &netToggleHandler);

    Entity& movingPlatform1 = engine.CreateEntity(1200.0f, 900.0f, 150.0f, 50.0f);
    movingPlatform1.setComponent(CommonComponents::CollisionEnabled, true);

    Entity& movingPlatform2 = engine.CreateEntity(-800.0f, 900.0f, 150.0f, 50.0f);
    movingPlatform2.setComponent(CommonComponents::CollisionEnabled, true);

    bool movingPlatform1Left = false;
    bool movingPlatform2Down = false;

    while (engine.isRunning()) {

        Vector2D movingPlatform1Pos = movingPlatform1.getComponent<Vector2D>(CommonComponents::Position);
        Vector2D movingPlatform2Pos = movingPlatform2.getComponent<Vector2D>(CommonComponents::Position);

        if (!movingPlatform1Left) {
            Vector2D newPosition = { movingPlatform1Pos.x + 0.000145f, movingPlatform1Pos.y };
            movingPlatform1.setComponent(CommonComponents::Position, newPosition);
            if (movingPlatform1Pos.x == 1700.0f) {
                movingPlatform1Left = true;
            }
        }
        else {
            Vector2D newPosition = { movingPlatform1Pos.x - 0.000145f, movingPlatform1Pos.y };
            movingPlatform1.setComponent(CommonComponents::Position, newPosition);
            if (movingPlatform1Pos.x == 900.0f) {
                movingPlatform1Left = false;
            }
        }

        if (!movingPlatform2Down) {
            Vector2D newPosition = { movingPlatform2Pos.x, movingPlatform2Pos.y - 0.000145f };
            movingPlatform2.setComponent(CommonComponents::Position, newPosition);
            if (movingPlatform2Pos.y == 200.0f) {
                movingPlatform2Down = true;
            }
        }
        else {
            Vector2D newPosition = { movingPlatform2Pos.x, movingPlatform2Pos.y + 0.000145f };
            movingPlatform2.setComponent(CommonComponents::Position, newPosition);
            if (movingPlatform2Pos.y == 900.0f) {
                movingPlatform2Down = false;
            }
        }

        engine.Update();

    }
    return 0;
}