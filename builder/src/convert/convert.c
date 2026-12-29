/* convert.c: game.dat made of its parts (convert.py), and the file's form (pack.py: write). */
#include <stdio.h>
#include <stdlib.h>

#include "base.h"
#include "convert.h"
#include "convert_int.h"

enum { FORMAT = 3, ALIGNMENT = 16, HEADER_BYTES = 24, ENTRY_BYTES = NAME_BYTES + 16 };

typedef struct Part { const char *name; void (*build)(const Rom *rom, Pack *pack); } Part;
#define PART(name) { #name, build_##name },
#define SOUND_PART(name) PART(name)
static const Part parts[] = {
#include "data/parts.h"
};
#undef PART
#undef SOUND_PART

/* The data is of the American cartridge alone (Easy on the Eyes, step 7), so there is nothing to share between two. The parts
 * still say what they would. */
void share(const char *name) { (void)name; }
void share_japanese(const char *name) { (void)name; }

/* ---- how far it is ---- */
static convert_progress told;
static void *told_ctx;
static double done;

void breathe(void)
{
    if (told != NULL && !told(told_ctx, done)) {
        fail("the build was cancelled");
    }
}

/* ---- the file ---- */
static void put_section(Bytes *table, Bytes *body, size_t first, const Section *s)
{
    char name[NAME_BYTES] = "";

    memcpy(name, s->name, strlen(s->name));
    put_bytes(table, name, sizeof name);
    put_u32(table, s->element);
    put_u32(table, s->count);
    put_u32(table, (s64)(first + body->n));
    put_u32(table, (s64)s->bytes);
    put_bytes(body, s->data, s->bytes);
    put_zeros(body, (ALIGNMENT - body->n % ALIGNMENT) % ALIGNMENT);
}

static uint8_t *written(const Pack *pack, size_t *bytes)
{
    Bytes table = { 0 }, body = { 0 }, head = { 0 };
    size_t first = (HEADER_BYTES + (size_t)pack->n * ENTRY_BYTES + ALIGNMENT - 1) / ALIGNMENT * ALIGNMENT;
    uint8_t *file;
    int i;

    for (i = 0; i < pack->n; i++) {
        put_section(&table, &body, first, &pack->at[i]);
    }
    put_bytes(&head, "CTDATA\0", 8);
    put_u32(&head, FORMAT);
    put_u32(&head, 0);
    put_u32(&head, pack->n);
    put_u32(&head, (s64)(first + body.n));
    put_bytes(&head, table.p, table.n);
    put_zeros(&head, first - head.n);
    *bytes = first + body.n;
    file = malloc(*bytes);
    if (file == NULL) {
        fail("there is not enough memory");
    }
    memcpy(file, head.p, first);
    memcpy(file + first, body.p, body.n);
    return file;
}

/* ---- */
static Pack pack;

uint8_t *convert_cartridge(const uint8_t *american, size_t *bytes, convert_progress progress, void *ctx, char *why,
                           size_t why_bytes)
{
    const Rom rom = { american, false };
    uint8_t *volatile file = NULL;
    volatile int i;

    told = progress;
    told_ctx = ctx;
    done = 0;
    if (setjmp(convert_failed) == 0) {
        for (i = 0; i < COUNT(parts); i++) {
            breathe();
            parts[i].build(&rom, &pack);
            release(0);
            done = (i + 1) / (COUNT(parts) + 8.0);      /* (the last, the scenery beside the places, is the long one) */
        }
        breathe();
        file = written(&pack, bytes);
    } else {
        snprintf(why, why_bytes, "%s", convert_why);
    }
    pack_free(&pack);
    convert_free_memory();
    return file;
}
