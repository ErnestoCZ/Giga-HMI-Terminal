#pragma once
// PC-Ersatz: nur das, was die UI wirklich aus Arduino.h braucht.
#include <SDL2/SDL.h>
#include <stdint.h>
inline uint32_t millis() { return SDL_GetTicks(); }
