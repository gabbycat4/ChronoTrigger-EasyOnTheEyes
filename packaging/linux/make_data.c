/* make_data.c: game.dat from the player's own cartridge, for the AppImage's first start (AppRun).
 *
 *   ct-data --check ROM          says nothing and ends with 0 if it is the right one; else says why not, and ends with 1
 *   ct-data ROM GAME.DAT         writes the game's data; how much is done, 0 to 100, goes to the standard output
 *
 * The converter is the Builder's (builder/src/convert). Of the ROM nothing is kept. */
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "convert.h"
#include "rb.h"

enum { COPIER_HEADER = 512 };

static const struct { const char *md5, *is; } known[] = {
    { "a2bc447961e52fd2227baed164f729dc", NULL },
    { "9d56fb54af198d43dcd62550767999df", "This is the Japanese version. The American one, Chrono Trigger (USA), is needed." },
};

static uint8_t *read_rom(const char *path, const char **why)
{
    static uint8_t block[CONVERT_ROM_BYTES + COPIER_HEADER + 1];
    FILE *f = fopen(path, "rb");
    size_t n = f != NULL ? fread(block, 1, sizeof block, f) : 0;
    uint8_t *rom = block, sum[16];
    char hex[33];
    rb_md5 md5;

    if (f == NULL) {
        *why = "The file cannot be opened.";
        return NULL;
    }
    fclose(f);
    if (n >= 4 && (memcmp(block, "PK\3\4", 4) == 0 || memcmp(block, "7z\xBC\xAF", 4) == 0)) {
        *why = "This is a compressed archive. Unpack it first, and choose the .sfc or .smc file in it.";
        return NULL;
    }
    if (n == CONVERT_ROM_BYTES + COPIER_HEADER) {
        rom = block + COPIER_HEADER;
    } else if (n != CONVERT_ROM_BYTES) {
        *why = "This is not a Chrono Trigger ROM: that one has 4 MB (4,194,304 bytes).";
        return NULL;
    }
    rb_md5_init(&md5);
    rb_md5_update(&md5, rom, CONVERT_ROM_BYTES);
    rb_md5_final(&md5, sum);
    rb_md5_hex(sum, hex);
    for (size_t i = 0; i < sizeof known / sizeof known[0]; i++) {
        if (strcmp(hex, known[i].md5) == 0) {
            *why = known[i].is;
            return known[i].is == NULL ? rom : NULL;
        }
    }
    *why = "This is not an unchanged Chrono Trigger (USA) ROM. Patched and translated ones, and bad copies, do not work.";
    return NULL;
}

typedef struct Work { const uint8_t *rom; uint8_t *data; size_t bytes; char why[256]; } Work;

static int tell(void *ctx, double fraction)
{
    (void)ctx;
    printf("%d\n", (int)(fraction * 100));
    return fflush(stdout) == 0;             /* whoever shows it has gone: the player has cancelled */
}

static void *work(void *p)
{
    Work *w = p;

    w->data = convert_cartridge(w->rom, &w->bytes, tell, NULL, w->why, sizeof w->why);
    return NULL;
}

/* Beside its place first and then moved there, so that half a file is never found. */
static bool write_whole(const char *path, const uint8_t *data, size_t bytes)
{
    char beside[4096];
    FILE *f;
    bool good;

    snprintf(beside, sizeof beside, "%s.new", path);
    f = fopen(beside, "wb");
    if (f == NULL) {
        return false;
    }
    good = fwrite(data, 1, bytes, f) == bytes;
    good = fclose(f) == 0 && good && rename(beside, path) == 0;
    if (!good) {
        unlink(beside);
    }
    return good;
}

int main(int argc, char **argv)
{
    bool only_check = argc == 3 && strcmp(argv[1], "--check") == 0;
    const char *why = NULL;
    Work w = { 0 };
    pthread_attr_t room;
    pthread_t thread;

    if (argc != 3) {
        fprintf(stderr, "usage: ct-data --check ROM, or ct-data ROM GAME.DAT\n");
        return 2;
    }
    w.rom = read_rom(argv[only_check ? 2 : 1], &why);
    if (w.rom == NULL) {
        fprintf(stderr, "%s\n", why);
        return 1;
    }
    if (only_check) {
        return 0;
    }
    pthread_attr_init(&room);
    pthread_attr_setstacksize(&room, 64u << 20);        /* the converter needs that much */
    if (pthread_create(&thread, &room, work, &w) != 0) {
        fprintf(stderr, "The system started no thread for the converter.\n");
        return 1;
    }
    pthread_join(thread, NULL);
    if (w.data == NULL) {
        fprintf(stderr, "The game's data could not be made: %s\n", w.why);
        return 1;
    }
    if (!write_whole(argv[2], w.data, w.bytes)) {
        fprintf(stderr, "The game's data could not be written to %s\n", argv[2]);
        return 1;
    }
    puts("100");
    return 0;
}
