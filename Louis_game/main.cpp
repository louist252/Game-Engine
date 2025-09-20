#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "../include/engine.h"
#include "../include/collision.h"
#include "../include/physics.h"
#include "../include/input.h"

const int WINDOW_WIDTH = 1920;  /*  Width of the game window to be created*/
const int WINDOW_HEIGHT = 1080; /*  Height of the game window to be created*/


int main(int argc, char* argv[])
{
    Engine engine(WINDOW_WIDTH, WINDOW_HEIGHT);

    // Background
    RectEntity& background = engine.CreateEntity(0.0f, 0.0f, 1920.0f, 1080.0f);
    background.color = { 0, 0, 0, 255 };
    background.physicsEnabled = false;
    background.collisionEnabled = false;
    background.touchEnabled = false;
    background.staticEnabled = true;

    // Cloud
    RectEntity& cloud = engine.CreateEntity(1600.0f, 200.0f, 256.0f, 128.0f);
    cloud.color = { 0, 0, 0, 255 };
    cloud.physicsEnabled = false;
    cloud.collisionEnabled = false;
    cloud.touchEnabled = false;
    cloud.staticEnabled = true;
    cloud.frameNum = 2;
    cloud.setTexture(engine.GetRenderer(), "../media/darkworld_background_cloud_idle.png");

    // Player
    RectEntity& player = engine.CreateEntity(400.0f, 600.0f, 120.0f, 120.0f);
    player.color = { 0, 255, 0, 255 };
    player.physicsEnabled = true;
    player.collisionEnabled = true;
    player.touchEnabled = true;
    player.staticEnabled = false;

    //Platform
    RectEntity& platform = engine.CreateEntity(0.0f, 900.0f, 600.f, 150.0f); // Spawn the ground
    platform.color = { 255, 0, 0, 0 }; // Change the platform color to red
    platform.staticEnabled = true;
    platform.collisionEnabled = true;
    platform.physicsEnabled = false;
    platform.setTexture(engine.GetRenderer(), "../media/darkworld_platform_brick_idle.png");

    //Right wall
    RectEntity& rightWall = engine.CreateEntity(1800.0f, 0.0f, 120.0f, 1080.0f); // Spawn a wall on the right
    rightWall.color = { 255, 255, 255, 255 };
    rightWall.staticEnabled = true;
    rightWall.collisionEnabled = true;
    rightWall.physicsEnabled = false;

    //Left wall
    RectEntity& leftWall = engine.CreateEntity(0.0f, 0.0f, 60.0f, 1080.0f); // Spawn a wall on the left
    leftWall.color = { 255, 255, 255, 255 };
    leftWall.staticEnabled = true;
    leftWall.collisionEnabled = true;
    leftWall.physicsEnabled = false;

    // Moving platform
    RectEntity& movingPlatform = engine.CreateEntity(1200.0f, 900.0f, 150.0f, 50.0f); // Moving platform
    movingPlatform.color = { 255, 255, 255, 255 }; // Change the platform color to red
    movingPlatform.staticEnabled = false;
    movingPlatform.collisionEnabled = true;
    movingPlatform.physicsEnabled = false;
    movingPlatform.setTexture(engine.GetRenderer(), "../media/darkworld_platform_brick_idle.png");



    Physics::setGravity(0.15f);

    bool moveLeft = false; // For moving platform

    // The main game loop
    while (engine.isRunning()) {

        // Reset position if player falls off the platforms
        if (player.position.y > 1200) {
            player.position.x = 400.0f;
            player.position.y = 800.0f;
        }

        // Load in the idling animation for player
        player.frameNum = 1;
        player.setTexture(engine.GetRenderer(), "../media/darkworld_character_cainhurst_idle.png");

        // Predefined path for the moving platform
        // (back and forth between static platform and the right wall)
        if (!moveLeft) {
            movingPlatform.position.x += 4.0f;
            if (Collision::isColliding(movingPlatform, rightWall)) {
                moveLeft = true;
            }
        }
        else {
            movingPlatform.position.x -= 4.0f;
            if (Collision::isColliding(movingPlatform, platform)) {
                moveLeft = false;
            }
        }

        // Player collidiing with moving platform (stays on top of it)
        if (Collision::isColliding(movingPlatform, player)) {
            movingPlatform.position.y = 900.0f;
            if (moveLeft) {
                player.position.x -= 4.0f;
            }
            else {
                player.position.x += 4.0f;
            }
        }

        // Jumping
        if ((Collision::isColliding(movingPlatform, player) ||
            Collision::isColliding(platform, player)) &&
            Input::isKeyPressed(SDL_SCANCODE_SPACE)) {
            SDL_Log("Jumping");
            player.velocity.direction.y -= 5.0f;
        }


        // Move left
        if (Input::isKeyPressed(SDL_SCANCODE_A)) {
            player.frameNum = 4;
            player.setTexture(engine.GetRenderer(), "../media/darkworld_character_cainhurst_left.png");
            player.currentFrame += 1;
            if (player.currentFrame == player.frameNum) {
                player.currentFrame = 0;
            }
            player.position.x -= 5.0f;
        }
        // Move right
        else if (Input::isKeyPressed(SDL_SCANCODE_D)) {
            player.frameNum = 4;
            player.setTexture(engine.GetRenderer(), "../media/darkworld_character_cainhurst_right.png");
            player.currentFrame += 1;
            if (player.currentFrame == player.frameNum) {
                player.currentFrame = 0;
            }
            player.position.x += 5.0f;
        }
        // Reset for idle
        else {
            player.currentFrame = 0;
        }


        SDL_Delay(10);

        engine.Update();
    }

    return 0;
}
