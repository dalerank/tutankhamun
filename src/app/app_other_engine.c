// The other engine, Akhenaten (platform/other_engine.h). On Windows akhenaten.exe beside the program, on Linux
// akhenaten.linux or akhenaten (Flatpak's /app/bin) beside it; on macOS this app is Contents/Helpers/Tutankhamun.app of
// Akhenaten's bundle, started with open -n. It gets the game folder and --window --size WxH or --fullscreen. Android
// (whose app asks for the engine at every start), the iPhone, the iPad and the browser have no switch.

#include "platform/other_engine.h"

#include "app/app_files.h"
#include "platform/log.h"
#include "platform/platform_program.h"

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif
#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif
#include <stdio.h>
#include <string.h>

#if defined(__ANDROID__) || defined(__EMSCRIPTEN__) || (defined(__APPLE__) && TARGET_OS_IPHONE)

other_engine_state other_engine_find(void)
{
    return OTHER_ENGINE_UNSUPPORTED;
}

bool other_engine_start(bool fullscreen, int32_t width, int32_t height)
{
    return false;
}

#else

enum other_engine_limits {
    OTHER_ENGINE_SIZE_TEXT = 32,
    OTHER_ENGINE_ARGUMENTS = 10,
};

#if defined(__APPLE__)

static const char program_folder_tail[] = "/Contents/MacOS";
static const char helper_bundle_tail[] = "/Contents/Helpers/Tutankhamun.app";
static const char open_program[] = "/usr/bin/open";

static bool strip_tail(char *path, const char *tail)
{
    size_t length = strlen(path);
    size_t tail_length = strlen(tail);
    if (length <= tail_length || strcmp(path + length - tail_length, tail) != 0) {
        return false;
    }
    path[length - tail_length] = 0;
    return true;
}

static bool other_engine_location(char *path, size_t size)
{
    char *slash = app_program_path(path, size) ? strrchr(path, '/') : 0;
    if (!slash) {
        return false;
    }
    *slash = 0;
    return strip_tail(path, program_folder_tail) && strip_tail(path, helper_bundle_tail) && access(path, F_OK) == 0;
}

#else

#if defined(_WIN32)
static const char *const other_engine_programs[] = { "akhenaten.exe", 0 };
static const char path_separator[] = "\\";
#else
static const char *const other_engine_programs[] = { "akhenaten.linux", "akhenaten", 0 };
static const char path_separator[] = "/";
#endif

static bool program_present(const char *path)
{
#if defined(_WIN32)
    DWORD attributes = GetFileAttributesA(path);
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
#else
    struct stat status;
    return stat(path, &status) == 0 && S_ISREG(status.st_mode) && access(path, X_OK) == 0;
#endif
}

static bool other_engine_location(char *path, size_t size)
{
    char dir[PLATFORM_PROGRAM_PATH_SIZE];
    if (!app_program_dir(dir, sizeof(dir))) {
        return false;
    }
    for (int32_t i = 0; other_engine_programs[i]; i++) {
        snprintf(path, size, "%s%s%s", dir, path_separator, other_engine_programs[i]);
        if (program_present(path)) {
            return true;
        }
    }
    return false;
}

#endif

static bool game_folder(char *dir, size_t size)
{
#if defined(_WIN32)
    DWORD length = GetCurrentDirectoryA((DWORD) size, dir);
    return length > 0 && length < size;
#else
    return getcwd(dir, size) != 0;
#endif
}

other_engine_state other_engine_find(void)
{
    char location[PLATFORM_PROGRAM_PATH_SIZE];
    return other_engine_location(location, sizeof(location)) ? OTHER_ENGINE_PRESENT : OTHER_ENGINE_MISSING;
}

bool other_engine_start(bool fullscreen, int32_t width, int32_t height)
{
    char location[PLATFORM_PROGRAM_PATH_SIZE];
    char folder[PLATFORM_PROGRAM_PATH_SIZE];
    if (!other_engine_location(location, sizeof(location)) || !game_folder(folder, sizeof(folder))) {
        platform_log("engine switch: no Akhenaten or no game folder");
        return false;
    }
    char size_text[OTHER_ENGINE_SIZE_TEXT];
    snprintf(size_text, sizeof(size_text), "%dx%d", (int) width, (int) height);
    const char *arguments[OTHER_ENGINE_ARGUMENTS];
    int32_t count = 0;
#if defined(__APPLE__)
    const char *program = open_program;
    arguments[count++] = "-n";
    arguments[count++] = location;
    arguments[count++] = "--args";
#else
    const char *program = location;
#endif
    arguments[count++] = folder;
    if (fullscreen) {
        arguments[count++] = "--fullscreen";
    } else {
        arguments[count++] = "--window";
        arguments[count++] = "--size";
        arguments[count++] = size_text;
    }
    arguments[count] = 0;
    bool started = platform_start_program(program, arguments);
    platform_log("engine switch: %s with the game folder %s %s", location, folder, started ? "started" : "did not start");
    return started;
}

#endif
