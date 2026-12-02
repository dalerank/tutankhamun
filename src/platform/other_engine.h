// The other engine of the front menu's switch button, Akhenaten (app_other_engine.c): whether this system can have it
// and whether it is there, and starting it with the game folder and the window's mode.

#ifndef PLATFORM_OTHER_ENGINE_H
#define PLATFORM_OTHER_ENGINE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum other_engine_state {
    OTHER_ENGINE_UNSUPPORTED = 0,
    OTHER_ENGINE_MISSING = 1,
    OTHER_ENGINE_PRESENT = 2,
} other_engine_state;

other_engine_state other_engine_find(void);
bool other_engine_start(bool fullscreen, int32_t width, int32_t height);

#endif
