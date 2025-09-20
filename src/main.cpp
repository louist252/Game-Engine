#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "../include/engine.h"
#include "../include/collision.h"
#include "../include/physics.h"
#include "../include/input.h"

const int WINDOW_WIDTH = 1920;  /*  Width of the game window to be created*/
const int WINDOW_HEIGHT = 1080; /*  Height of the game window to be created*/

int main(int argc, char *argv[])
{
    Engine engine(WINDOW_WIDTH, WINDOW_HEIGHT);
    
    // The main game loop
    while (engine.isRunning()) {
        engine.Update();
    }

    return 0;
}
