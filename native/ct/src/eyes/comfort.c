/* comfort.c: the choices of Easy on the Eyes, and their file (comfort.h). */
#include <string.h>

#include "eyes/comfort.h"
#include "nshvc/nshvc.h"

/* A new row goes to the end, and FILE_VERSION stays: a file from before has 0 there, which is what is usual. It goes up when
   something else becomes usual. */
enum { FILE_VERSION = 2, ROWS_MOST = 32 };
typedef struct SavedComfort {
    u32 version;
    u8 rows[ROWS_MOST];
} SavedComfort;
_Static_assert((int)COMFORTS <= (int)ROWS_MOST, "each has its byte");

static const char comfort_file[] = "eyes.sav";
static const u8 choices[COMFORTS] = {
    [COMFORT_FLASHES] = 2, [COMFORT_CAMERA] = 3, [COMFORT_SLANTS] = 2, [COMFORT_SOFTENING] = 4,
    [COMFORT_PICTURES] = 2
};
static SavedComfort chosen = { .version = FILE_VERSION };

void comfort_start(void)
{
    SavedComfort file;

    memset(&file, 0, sizeof file);
    if (nshvc_save_read(comfort_file, &file, sizeof file) <= (int)sizeof file.version || file.version != FILE_VERSION) {
        return;
    }
    chosen = file;
    for (unsigned row = 0; row < COMFORTS; row++) {
        if (chosen.rows[row] >= choices[row]) {
            chosen.rows[row] = 0;
        }
    }
}

unsigned comfort_of(Comfort row) { return chosen.rows[row]; }

unsigned comfort_choices(Comfort row) { return choices[row]; }

void comfort_choose(Comfort row, unsigned choice)
{
    chosen.rows[row] = (u8)(choice % choices[row]);
    nshvc_save_write(comfort_file, &chosen, sizeof chosen);
}
