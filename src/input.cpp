#include "../include/input.h"

bool Input::isKeyPressed(int keyCode) {
    int arrayLength;

    const bool *keyArray = SDL_GetKeyboardState(&arrayLength);
    if (keyCode < arrayLength) {
        return keyArray[keyCode];
    }
    return false;
}