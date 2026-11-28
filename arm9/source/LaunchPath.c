#include "LaunchPath.h"
#include <string.h>
#include <strings.h>

bool neoLaunchPath(const char* input, char* directory, size_t capacity,
                   char* filename, size_t filenameCapacity)
{
    if(!input || !directory || !filename || !capacity || !filenameCapacity)
        return false;
    const char* slash = strrchr(input, '/');
    const char* name = slash ? slash + 1 : input;
    const char* ext = strrchr(name, '.');
    size_t size = strlen(name);
    if(!ext || strcasecmp(ext, ".neo") || size < 5 || size >= filenameCapacity)
        return false;
    // Keep the slash: both "/" and "sd:/" must remain device roots.
    size_t prefix = slash ? (size_t)(slash - input) + 1 : 0;
    if((prefix ? prefix : 1) >= capacity)
        return false;
    if(prefix) memcpy(directory, input, prefix);
    else directory[0] = '.';
    directory[prefix ? prefix : 1] = 0;
    memcpy(filename, name, size + 1);
    return true;
}
