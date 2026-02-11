#include <thread>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "../include/engine.h"
#include "../include/collision.h"
#include "../include/physics.h"
#include "../include/input.h"
#include "../include/eventmanager.h"

Entity* staticPlatform1;
bool yes = true;

class OnChangeColor : public EventHandler {
public:
    void onEvent(Event e) override {
        if (e.name != "ChangeColor") return;
        printf("Yesssss");

        SDL_Color color{};
        auto cit = e.parameters.find("color");
        if (cit == e.parameters.end() || cit->second.m_Type != variant::TYPE_SDLCOLOR) return;
        color = cit->second.data.m_asColor;

        SDL_Color color2{};
        auto cit2 = e.parameters.find("color2");
        if (cit2 == e.parameters.end() || cit2->second.m_Type != variant::TYPE_SDLCOLOR) return;
        color2 = cit2->second.data.m_asColor;

        // apply color via your component system
        if (yes) {
            staticPlatform1->setComponent(CommonComponents::Color, color);
            yes = false;
        }
        else {
            staticPlatform1->setComponent(CommonComponents::Color, color2);
            yes = true;
        }
    }
};

int main(int argc, char* argv[]) {
    Engine engine(1920, 1080, true, true);

    staticPlatform1 = &engine.CreateEntity(0.0f, 900.0f, 3840.0f, 180.0f);
    staticPlatform1->setComponent(CommonComponents::Color, SDL_Color{ 0, 255, 0, 255 });

    EventManager* eventManager = engine.GetEventManager();

    OnChangeColor colorHandler;
    eventManager->registerEvent({ "ChangeColor" }, &colorHandler);

    while (engine.isRunning()) {
        engine.Update();
    }
    return 0;
}