#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "../include/entity.h"
#include "../include/engine.h"
#include "../include/collision.h"
#include "../include/physics.h"
#include "../include/input.h"
#include "../include/threadpool.h"
#include "../include/eventmanager.h"
#include "../include/inputmanager.h"
#include "../include/memoryallocator.h"
#include "../include/structs.h"

Entity* spawnPoint1;

class OnChangeColor : public EventHandler {
public:
    void onEvent(Event e) override {
        if (e.name != "ChangeColor") return;

        // apply color via your component system
        spawnPoint1->setComponent(CommonComponents::Color, SDL_Color{ 255, 0, 0, 255 });
    }
};

int main(int argc, char* argv[]) {
    Engine engine(1920, 1080, false, false);

    MemoryAllocator ma(sizeof(spawnPoint1), 5);
    void *memory = ma.getPtr(ma.alloc());

    // Treat that slot as "a place to store an Entity*"
    Entity** slot = static_cast<Entity**>(memory);

    // Call CreateEntity and immediately store the pointer in the slot
    *slot = &engine.CreateEntity(810.0f, 472.0f, 500.0f, 200.0f);
    spawnPoint1 = *slot;
    spawnPoint1->setComponent(CommonComponents::PhysicsEnabled, false);
    spawnPoint1->setComponent(CommonComponents::CollisionEnabled, false);
    spawnPoint1->setComponent(CommonComponents::TouchEnabled, false);
    spawnPoint1->setComponent(CommonComponents::StaticEnabled, true);
    Time* timeline = engine.GetTimeline();

    EventManager* eventManager = engine.GetEventManager();

    InputManager* inputManager = engine.GetInputManager();
    inputManager->bindKey(SDL_SCANCODE_SPACE, "ChangeColor", InputManager::InputType::Simple);
    inputManager->bindChord({ SDL_SCANCODE_W, SDL_SCANCODE_E, SDL_SCANCODE_Q }, "ChangeColor");

    OnChangeColor colorHandler;
    eventManager->registerEvent({ "ChangeColor" }, &colorHandler);

    //Event* e = new Event();
    //e->name = "ChangeColor";

    //variant color;
    //color.m_Type = variant::TYPE_SDLCOLOR;
    ///color.data.m_asColor = SDL_Color{ 255, 0, 0, 255 };
    //e->parameters["color"] = color;

    //variant color2;
    //color2.m_Type = variant::TYPE_SDLCOLOR;
    //color2.data.m_asColor = SDL_Color{ 0, 255, 0, 255 };
   // e->parameters["color2"] = color2;

    int64_t lastTime = 0;

    while (engine.isRunning()) {
        int64_t currTime = timeline->GetTime();
        if (currTime != lastTime) {
            //if (Input::isKeyPressed(SDL_SCANCODE_SPACE)) {
            //    eventManager->raise(e);
            //}
            lastTime = currTime;
        }
        engine.Update();
    }
    return 0;
}
