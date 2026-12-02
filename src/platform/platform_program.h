// Starting another program with its arguments (a list ending with a null, the program's name not in it), in its own
// folder and on its own (platform_win32.c, platform_posix.c): false when it did not start. Android, the iPhone, the
// iPad and the browser start no other program.

#ifndef PLATFORM_PROGRAM_H
#define PLATFORM_PROGRAM_H

#include <stdbool.h>

enum platform_program_limits {
    PLATFORM_PROGRAM_MAX_ARGUMENTS = 16,
    PLATFORM_PROGRAM_PATH_SIZE = 1024,
};

bool platform_start_program(const char *path, const char *const *arguments);

#endif
