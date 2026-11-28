/* Launcher argument handling, independent of the emulator and SDK. */
#ifndef LAUNCH_PATH_H
#define LAUNCH_PATH_H
#include <stddef.h>
#include <stdbool.h>
bool neoLaunchPath(const char* input, char* directory, size_t capacity,
                   char* filename, size_t filenameCapacity);
#endif
