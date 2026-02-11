#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <cmath>
#include "../include/entity.h"
#include "../include/engine.h"
#include "../include/collision.h"
#include "../include/physics.h"
#include "../include/input.h"
#include "../include/threadpool.h"
#include "../include/eventmanager.h"

Entity* player;

class OnCollision : public EventHandler {
public:
    void onEvent(Event e) override {
        if (e.name != "Collide") return;

        SDL_Color color{};
        auto it = e.parameters.find("color");
        if (it == e.parameters.end() || it->second.m_Type != variant::TYPE_SDLCOLOR) return;
        color = it->second.data.m_asColor;

        player->setComponent(CommonComponents::Color, color);
    }
};

class OnSpawn : public EventHandler {
public:
    void onEvent(Event e) override {
        if (e.name != "Spawn" || !player) return;

        
        player->setComponent(CommonComponents::Color, SDL_Color{ 128, 0, 128, 255 });
    }
};

class OnDeath : public EventHandler {
public:
    OnDeath(const std::vector<Entity*>& respawnsRef, EventManager* em)
        : respawns(respawnsRef), eventManager(em) {
    }

    void onEvent(Event e) override {
        if (e.name != "Death" || !player) return;

        // Find nearest respawn to the player
        Vector2D pPos = player->getComponent<Vector2D>(CommonComponents::Position);
        Vector2D spawn = nearestRespawnPos(pPos);
        player->setComponent(CommonComponents::Position, spawn);
        

        // Raise Spawn
        Event* spawnEvent = new Event();
        spawnEvent->name = "Spawn";
        eventManager->raise(spawnEvent);
    }

private:
    const std::vector<Entity*>& respawns;
    EventManager* eventManager;

    Vector2D nearestRespawnPos(const Vector2D& from) const {
        float best = std::numeric_limits<float>::infinity();
        Vector2D bestPos = from;
        for (Entity* e : respawns) {
            Vector2D rp = e->getComponent<Vector2D>(CommonComponents::Position);
            float dx = rp.x - from.x;
            float dy = rp.y - from.y;
            float d2 = dx * dx + dy * dy;
            if (d2 < best) { best = d2; bestPos = rp; }
        }
        return bestPos;
    }
};


class OnInput : public EventHandler {
public:
    void onEvent(Event e) override {
        if (e.name != "Input") return;

        int scancode;
        auto it = e.parameters.find("scancode");
        if (it == e.parameters.end() || it->second.m_Type != variant::TYPE_INT) return;
        scancode = it->second.data.m_asInt;

        Vector2D playerPos = player->getComponent<Vector2D>(CommonComponents::Position);

        if (scancode == SDL_SCANCODE_A) {
            Vector2D newPosition = { playerPos.x - 0.0075f, playerPos.y };
            player->setComponent(CommonComponents::Position, newPosition);
        } else if (scancode == SDL_SCANCODE_D) {
            Vector2D newPosition = { playerPos.x + 0.0075f, playerPos.y };
            player->setComponent(CommonComponents::Position, newPosition);
        }
    }
};



int main(int argc, char* argv[])
{
    Engine engine(1920, 1080, false);

    player = &engine.CreateEntity(650.0f, 500.0f, 110.0f, 110.0f);
    player->setComponent(CommonComponents::PhysicsEnabled, true);
    player->setComponent(CommonComponents::StaticEnabled, false);
    player->setComponent(CommonComponents::CollisionEnabled, true);
    player->setComponent(CommonComponents::Color, SDL_Color{ 255, 0, 0, 255 });

    // Killzone below the map
    Entity& killzone = engine.CreateEntity(-1000.0f, 1300.0f, 12000.0f, 50.0f);
    killzone.setComponent(CommonComponents::CollisionEnabled, true);

    // Respawn points
    Entity& respawnPoint1 = engine.CreateEntity(460.0f, 750.0f, 0.0f, 0.0f);
    respawnPoint1.setComponent(CommonComponents::StaticEnabled, false);
    Vector2D respawnPoint1Pos = respawnPoint1.getComponent<Vector2D>(CommonComponents::Position);
    Entity& respawnPoint2 = engine.CreateEntity(-500.0f, 750.0f, 0.0f, 0.0f);
    respawnPoint2.setComponent(CommonComponents::StaticEnabled, false);
    Vector2D respawnPoint2Pos = respawnPoint2.getComponent<Vector2D>(CommonComponents::Position);
    std::vector<Entity*> respawns = { &respawnPoint1, &respawnPoint2 };

    // Camera points
    Entity& leftSwitch = engine.CreateEntity(100.f, 900.f, 0.0f, 0.0f);
    leftSwitch.setComponent(CommonComponents::StaticEnabled, false);
    Entity& rightSwitch = engine.CreateEntity(460.f, 900.f, 0.0f, 0.0f);
    rightSwitch.setComponent(CommonComponents::StaticEnabled, false);
    // Tigger flags for the scene/camera to pan/move
    bool leftTrigger = true;
    bool rightTrigger = false;


    Physics::setGravity(0.055f);

    Camera* engineCamera = engine.GetCamera();



    bool playerDestroyed = false;
    bool canJump = false;

    bool camAnimating = false;
    float camTargetX = 0.0f;
    const float camSpeed = 2.0f; // pixels per tick

    // Remember the original camera X so we can return to it later
    const float camHomeX = engineCamera->GetCameraPosition().x;



    // Lamda function for camera and player
    // The function see if the trigger point for the scene switch
    // lies inside the player rect
    auto pointInRect = [](float px, float py, const Vector2D& rpos, const Vector2D& rsize) {
        return (px >= rpos.x && px <= rpos.x + rsize.x &&
            py >= rpos.y && py <= rpos.y + rsize.y);
        };



    // Event stuff
    EventManager* eventManager = engine.GetEventManager();


    // Handling colliding event 
    OnCollision collideHandler;
    eventManager->registerEvent({ "Collide" }, &collideHandler);
    Event* collideEvent = new Event();
    collideEvent->name = "Collide";
    variant color;
    color.m_Type = variant::TYPE_SDLCOLOR;
    color.data.m_asColor = SDL_Color{ 255, 128, 128, 255 };
    collideEvent->parameters["color"] = color;

    // Handling input event
    OnInput inputHandler;
    eventManager->registerEvent({ "Input" }, &inputHandler);

    Event* inputEventLeft = new Event();
    inputEventLeft->name = "Input";
    variant keyLeft;
    keyLeft.m_Type = variant::TYPE_INT;
    keyLeft.data.m_asInt = SDL_SCANCODE_A;
    inputEventLeft->parameters["scancode"] = keyLeft;

    Event* inputEventRight = new Event();
    inputEventRight->name = "Input";
    variant keyRight;
    keyRight.m_Type = variant::TYPE_INT;
    keyRight.data.m_asInt = SDL_SCANCODE_D;
    inputEventRight->parameters["scancode"] = keyRight;
    
    // Handling spawn event
    OnSpawn spawnHandler;
    eventManager->registerEvent({ "Spawn" }, &spawnHandler);

    // Handling death event
    OnDeath deathHandler(respawns, eventManager);
    eventManager->registerEvent({ "Death" }, &deathHandler);
    Event* deathEvent = new Event();
    deathEvent->name = "Death";

    while (engine.isRunning()) {
        if (engine.isColliding(*player)) {
            eventManager->raise(collideEvent);
        }
        else {
            player->setComponent(CommonComponents::Color, SDL_Color{ 255, 0, 0, 255 });
        }

        Vector2D playerPos = player->getComponent<Vector2D>(CommonComponents::Position);
        Vector2D cameraPos = engineCamera->GetCameraPosition();
        Vector2D playerSize = player->getComponent<Vector2D>(CommonComponents::Size);
        Vector2D lpos = leftSwitch.getComponent<Vector2D>(CommonComponents::Position);
        Vector2D rpos = rightSwitch.getComponent<Vector2D>(CommonComponents::Position);

        if (engine.isColliding(*player)) {
            canJump = true;
        }

        if (Input::isKeyPressed(SDL_SCANCODE_SPACE)) {
            if (canJump) {
                Velocity eVelocity = player->getComponent<Velocity>(CommonComponents::Velocity);
                Velocity newVelocity{ eVelocity.direction.x, eVelocity.direction.y - 0.0045f };
                player->setComponent(CommonComponents::Velocity, newVelocity);
                canJump = false;
            }
        }

        if (Input::isKeyPressed(SDL_SCANCODE_A)) {
            eventManager->raise(inputEventLeft);

        }
        else if (Input::isKeyPressed(SDL_SCANCODE_D)) {            
            eventManager->raise(inputEventRight);

        }

        // A networked interaction that relies on your event system.
        if (Input::isKeyPressed(SDL_SCANCODE_T)) {
            Event* ev = new Event();
            ev->name = "NetToggle";
            eventManager->raise(ev);
        }

        // Respawn
        if (engine.isColliding(killzone)) {
            eventManager->raise(deathEvent);

        }


        // Fire one trigger only when we're not already animating
        // (or else nothing will happen)
        if (!camAnimating) {
            // Left trigger  pan left
            if (leftTrigger && pointInRect(lpos.x, lpos.y, playerPos, playerSize)) {
                camTargetX = cameraPos.x - 1000.0f;
                camAnimating = true;
                leftTrigger = false;
                rightTrigger = true;
            }
            // Right trigger, return to home view
            else if (rightTrigger && pointInRect(rpos.x, rpos.y, playerPos, playerSize)) {
                camTargetX = camHomeX;
                camAnimating = true;
                rightTrigger = false;
                leftTrigger = true;
            }
        }

        // Stop when close enough
        if (camAnimating) {
            float dx = camTargetX - cameraPos.x;
            float step = (dx > 0 ? camSpeed : -camSpeed);

            if (std::fabs(dx) <= std::fabs(step)) {
                engineCamera->SetCameraPosition({ camTargetX, cameraPos.y });
                camAnimating = false;
            }
            else {
                engineCamera->SetCameraPosition({ cameraPos.x + step, cameraPos.y });
            }
        }



        engine.Update();
    }
    return 0;
}
