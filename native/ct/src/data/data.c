/* data.c: game.dat read and its sections handed out (data.h). The file's form is written by tools/convert/pack.py. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data/data.h"
#include "data/touch_texts.h"
#include "nshvc/nshvc.h"
#include "system/print.h"

enum { NAME_BYTES = 40, FORMAT = 3 };

/* The sections begin at multiples of 16 bytes, and so does malloc's memory on every 64-bit system. */
_Static_assert(sizeof(void *) == 8, "a 64-bit system");

typedef struct FileHeader { char magic[8]; u32 format, none, sections, bytes; } FileHeader;
typedef struct SectionHeader { char name[NAME_BYTES]; u32 element, count, at, bytes; } SectionHeader;

static u8 *file;
static u32 file_bytes;
static const FileHeader *header;
static const SectionHeader *sections;
static u32 looked_at;                  /* the section found last: the next one that is asked for is mostly the next */

static _Noreturn void give_up(const char *what, const char *name)
{
    fprintf(stderr, "game.dat: %s%s%s\nMake it from your own cartridge with tools/convert.py.\n", what,
            name[0] ? ": " : "", name);
    exit(1);
}

static void read_file(void)
{
    static const char magic[8] = "CTDATA";
    nshvc_asset asset = nshvc_asset_open("game.dat");
    FileHeader first;

    if (nshvc_asset_read(asset, &first, sizeof first) != sizeof first || memcmp(first.magic, magic, sizeof magic) != 0) {
        give_up("missing, or not this game's", "");
    }
    if (first.format != FORMAT) {
        give_up("made for another version of the game", "");
    }
    file = malloc(first.bytes);
    if (file == NULL) {
        give_up("no memory", "");
    }
    file_bytes = first.bytes;
    memcpy(file, &first, sizeof first);
    if (nshvc_asset_read(asset, file + sizeof first, file_bytes - (u32)sizeof first) != file_bytes - sizeof first) {
        give_up("cut short", "");
    }
    nshvc_asset_close(asset);
    header = (const FileHeader *)file;
    sections = (const SectionHeader *)(file + sizeof *header);
}

static const SectionHeader *find(const char *name)
{
    for (u32 i = 0; i < header->sections; i++) {
        u32 n = (looked_at + i) % header->sections;

        if (strncmp(sections[n].name, name, NAME_BYTES) == 0) {
            looked_at = n;
            return &sections[n];
        }
    }
    give_up("a section is missing", name);
}

const void *data_section(const char *name, size_t size, u32 count, u32 *found)
{
    const SectionHeader *section = find(name);

    if (section->element != size || (count != 0 && section->count != count)
        || (uint64_t)section->element * section->count != section->bytes) {
        give_up("a section is not of the form the game expects", name);
    }
    if (found != NULL) {
        *found = section->count;
    }
    return file + section->at;
}

BlockSet data_blocks(const char *name, u32 count)
{
    char starts_name[NAME_BYTES + 8];
    BlockSet set;
    u32 starts;

    snprintf(starts_name, sizeof starts_name, "%s.starts", name);
    set.starts = data_section(starts_name, sizeof(u32), count == 0 ? 0 : count + 1, &starts);
    set.bytes = data_section(name, 1, 0, NULL);
    set.count = starts - 1;
    return set;
}

/* The sound's tables among them, before the audio thread reads any. */
void data_load(void)
{
    read_file();
#define PART(name) data_bind_##name();
#define SOUND_PART(name) data_bind_##name();
#include "data/parts.h"
#undef PART
#undef SOUND_PART
    touch_texts_make();
}

u32 data_size(void)
{
    return file_bytes;
}

const u8 *data_at(u32 place)
{
    return file + place;
}

bool data_holds(const u8 *at, u32 *place)
{
    uintptr_t from_start = (uintptr_t)at - (uintptr_t)file;

    *place = (u32)from_start;
    return from_start <= file_bytes;
}

u32 data_print(void)
{
    return print_of(file, file_bytes);
}
