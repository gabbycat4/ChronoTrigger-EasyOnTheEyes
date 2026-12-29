/* comfort.c: the choices of Easy on the Eyes, and their file (comfort.h). */
#include <string.h>

#include "eyes/comfort.h"
#include "nshvc/nshvc.h"

/* A new choice goes to the end, and FILE_VERSION stays: a file from before is shorter, and that choice is as usual. */
enum { FILE_VERSION = 1 };
typedef struct SavedComfort {
    u32 version;
    u8 full_flashes;                    /* 0 is what is usual, here and in what comes after */
} SavedComfort;

static const char comfort_file[] = "eyes.sav";
static SavedComfort chosen = { .version = FILE_VERSION };

void comfort_start(void)
{
    SavedComfort file;

    memset(&file, 0, sizeof file);
    if (nshvc_save_read(comfort_file, &file, sizeof file) > (int)sizeof file.version && file.version == FILE_VERSION) {
        chosen = file;
    }
}

bool comfort_calm_flashes(void)
{
    return chosen.full_flashes == 0;
}

void comfort_switch_flashes(void)
{
    chosen.full_flashes = chosen.full_flashes == 0;
    nshvc_save_write(comfort_file, &chosen, sizeof chosen);
}
