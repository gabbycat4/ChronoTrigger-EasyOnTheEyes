/* data.c: the game's data made of the player's files: game.dat by the converter (convert/convert.c) from the two
 * cartridges, and the movies as they lie on the disc (convert/movies.c). */
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "rb_int.h"
#include "convert.h"
#include "data.h"
#include "movies.h"

enum { PART = 512 };                                    /* sectors read at once */
#define GAME_DAT_SIZE (28u << 20)                       /* no less than it is */
#define MOVIES_SIZE (290u << 20)

uint64_t data_size(int with_movies) { return GAME_DAT_SIZE + (with_movies ? MOVIES_SIZE : 0); }

static void say(DataJob *job, double f, const char *what)
{
    if (job->progress)
        job->progress(job->ctx, f, what);
}

uint8_t *data_read_rom(const char *path, int *header)
{
    uint64_t size = rb_file_size(path);
    uint8_t *p;
    size_t n = 0;

    *header = size == DATA_ROM_BYTES + DATA_ROM_HEADER;
    if ((size != DATA_ROM_BYTES && !*header) || !(p = rb_read_file(path, &n)))
        return NULL;
    if (n != size) {
        free(p);
        return NULL;
    }
    if (*header)
        memmove(p, p + DATA_ROM_HEADER, DATA_ROM_BYTES);
    return p;
}

/* ---- game.dat ---- */

/* The converter works on a thread of its own, for the room it has there: a front end's own may have little. */
typedef struct Work {
    DataJob *job;
    const uint8_t *us, *jp;
    uint8_t *data;
    size_t size;
    double most;                                        /* the part of the whole that this is */
} Work;

static int converting(void *ctx, double f)
{
    Work *w = ctx;
    say(w->job, f * w->most, NULL);
    return !w->job->cancel || !*w->job->cancel;
}

static void *work(void *p)
{
    Work *w = p;
    w->data = convert_cartridge(w->us, &w->size, converting, w, w->job->error, sizeof w->job->error);
    return NULL;
}

static int make_game_dat(DataJob *job, double most)
{
    int header, ok = 0;
    uint8_t *us = data_read_rom(job->us, &header), *jp = data_read_rom(job->jp, &header);
    Work w = { job, us, jp, NULL, 0, most };
    pthread_attr_t room;
    pthread_t thread;

    if (!us || !jp) {
        rb_err(job->error, sizeof job->error, "%s cannot be read", us ? job->jp : job->us);
    } else if (pthread_attr_init(&room) != 0) {
        rb_err(job->error, sizeof job->error, "out of memory");
    } else {
        pthread_attr_setstacksize(&room, 64u << 20);
        if (pthread_create(&thread, &room, work, &w) == 0)
            pthread_join(thread, NULL);
        else
            rb_err(job->error, sizeof job->error, "the system started no thread for the converter");
        pthread_attr_destroy(&room);
    }
    free(us);
    free(jp);
    if (w.data)
        ok = job->out.begin(job->out.ctx, "game.dat", w.size) && job->out.write(job->out.ctx, w.data, w.size) &&
             job->out.end(job->out.ctx);
    free(w.data);
    return ok;
}

/* ---- the movies ---- */

/* the sectors of all of them, a piece at a time, to `write`; `begin` and `end` around each */
static int each_movie(const char *path, const DataOut *out, void (*told)(void *, double), void *ctx, volatile int *cancel, char *error,
                      size_t error_size)
{
    FILE *f = rb_fopen(path, "rb");
    uint8_t *buf = malloc((size_t)PART * MOVIE_SECTOR);
    Movie movie[MOVIES];
    uint64_t total, done = 0;
    int ok = f && buf && movies_find(f, movie);

    if (!ok)
        rb_err(error, error_size, "%s has no movies that can be read", path);
    total = ok ? movies_bytes(movie) : 0;
    for (int i = 0; ok && i < MOVIES; i++) {
        uint32_t left = movie[i].sectors;
        ok = (!out->begin || out->begin(out->ctx, movie[i].name, (uint64_t)left * MOVIE_SECTOR));
        if (ok && !rb_seek(f, (uint64_t)movie[i].first * MOVIE_SECTOR)) {
            rb_err(error, error_size, "%s cannot be read", path);
            ok = 0;
        }
        while (ok && left) {
            uint32_t n = left < PART ? left : PART;
            size_t bytes = (size_t)n * MOVIE_SECTOR;
            if (cancel && *cancel) {
                ok = 0;
            } else if (fread(buf, 1, bytes, f) != bytes) {
                rb_err(error, error_size, "%s ends too early, or cannot be read", path);
                ok = 0;
            } else {
                ok = out->write(out->ctx, buf, bytes);
            }
            left -= n;
            done += bytes;
            if (told)
                told(ctx, (double)done / (double)total);
        }
        ok = ok && (!out->end || out->end(out->ctx));
    }
    free(buf);
    if (f)
        fclose(f);
    return ok;
}

static int summed(void *ctx, const void *p, size_t n)
{
    rb_md5_update(ctx, p, n);
    return 1;
}

int data_movies_md5(const char *path, char hex[33], volatile int *cancel)
{
    char error[600];
    uint8_t sum[16];
    rb_md5 m;
    DataOut out = { &m, NULL, summed, NULL };

    rb_md5_init(&m);
    if (!each_movie(path, &out, NULL, NULL, cancel, error, sizeof error))
        return 0;
    rb_md5_final(&m, sum);
    rb_md5_hex(sum, hex);
    return 1;
}

/* ---- all of it ---- */
enum { CONVERTING = 60 };                               /* hundredths of the whole, where there are movies to copy as well */

static void copying(void *ctx, double f)
{
    say(ctx, (CONVERTING + (100 - CONVERTING) * f) / 100, NULL);
}

int data_make(DataJob *job)
{
    job->error[0] = 0;
    say(job, 0, "Converting the game's data from the ROMs");
    if (!make_game_dat(job, job->disc ? CONVERTING / 100.0 : 1))
        return 0;
    if (!job->disc)
        return 1;
    say(job, CONVERTING / 100.0, "Copying the movies from the disc");
    return each_movie(job->disc, &job->out, copying, job, job->cancel, job->error, sizeof job->error);
}
