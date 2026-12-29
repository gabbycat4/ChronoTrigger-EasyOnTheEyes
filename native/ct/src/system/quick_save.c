/* quick_save.c: the quick saves: their files, and bringing them back (quick_save.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "data/data.h"
#include "field/field.h"
#include "menu/menu.h"
#include "movie/movie.h"
#include "nshvc/nshvc.h"
#include "sound/message.h"
#include "sound/sound_state.h"
#include "system/language.h"
#include "system/print.h"
#include "system/quick_save.h"
#include "system/state.h"
#include "system/system.h"
#include "video/picture.h"
#include "world/world.h"

/* What any build can read. FILE_VERSION goes up when anything in it changes, Game too. */
enum { FILE_VERSION = 1 };
typedef struct QuickSave {
    u32 version, size;                  /* FILE_VERSION, and that of this record */
    u32 check;                          /* of all the bytes behind it */
    bool has_place;                     /* the party stood free, and game.arrival is where */
    u8 last_saved_place;                /* the saved game that was last saved or loaded */
    Game game;
} QuickSave;

/* And behind it the state, which only the build that made it can: first its own bytes, then the sound's. */
typedef struct StateHead {
    u32 program, data;                  /* the prints of the build and of its data */
    u32 state_bytes, sound_bytes;       /* no bytes of sound: it was not known */
    u32 print;                          /* of all the bytes behind it */
    u32 mark;                           /* DATE_MARK: it has a date. Files from before have none */
    int64_t made;                           /* seconds since 1970 */
} StateHead;
enum { DATE_MARK = 0x45544144 };
typedef struct FileHead { QuickSave quick; StateHead state; } FileHead;
enum { STATE_AT = (sizeof(FileHead) + 15) / 16 * 16 };

static const char *const files[SLOTS] = {
    "quick.sav", "state1.sav", "state2.sav", "state3.sav", "state4.sav", "state5.sav", "state6.sav", "state7.sav",
    "state8.sav", "state9.sav", "undo.sav"
};

typedef struct Slot {
    FileHead head;                      /* of the file that is there */
    bool there;                         /* and it is good */
    bool same_build;                    /* it has a state, which this build can load */
} Slot;
static Slot slots[SLOTS];
static bool wanted;                     /* this one's place is to be loaded as the game starts */
static QuickSave wanted_place;
static u32 program, game_data;          /* this run's prints */

static u32 sum_of(const QuickSave *save)
{
    enum { PRIME = 16777619 };
    const u8 *bytes = (const u8 *)save;
    u32 sum = 2166136261u;

    for (size_t i = offsetof(QuickSave, check) + sizeof save->check; i < sizeof *save; i++) {
        sum = (sum ^ bytes[i]) * PRIME;
    }
    return sum;
}

static void read_head(unsigned slot)
{
    Slot *of = &slots[slot];
    const QuickSave *quick = &of->head.quick;
    const StateHead *state = &of->head.state;
    int bytes;

    memset(of, 0, sizeof *of);
    bytes = nshvc_save_read(files[slot], &of->head, sizeof of->head);
    of->there = bytes == (int)sizeof of->head && quick->version == FILE_VERSION && quick->size == sizeof *quick
        && quick->check == sum_of(quick);
    of->same_build = of->there && state->mark == DATE_MARK && state->state_bytes != 0 && state->program == program
        && state->data == game_data;
}

void quick_save_start(void)
{
    program = program_print();
    game_data = data_print();
    for (unsigned slot = 0; slot < SLOTS; slot++) {
        read_head(slot);
    }
}

const Game *quick_save_game(unsigned slot)
{
    return slots[slot].there ? &slots[slot].head.quick.game : NULL;
}

SlotKind quick_save_kind(unsigned slot)
{
    const Slot *of = &slots[slot];

    return !of->there ? SLOT_EMPTY : of->same_build ? SLOT_EXACT : of->head.quick.has_place ? SLOT_PLACE : SLOT_LOST;
}

bool quick_save_date(unsigned slot, char text[SAVE_DATE])
{
    static const char months[12][4] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    time_t made = (time_t)slots[slot].head.state.made;
    const struct tm *when;

    if (!slots[slot].there || slots[slot].head.state.mark != DATE_MARK) {
        return false;
    }
    when = localtime(&made);
    if (when == NULL) {
        return false;
    }
    snprintf(text, SAVE_DATE, "%s %2u %02u:%02u", months[(unsigned)when->tm_mon % 12], (unsigned)when->tm_mday % 100,
             (unsigned)when->tm_hour % 100, (unsigned)when->tm_min % 100);
    return true;
}

unsigned quick_save_newest(void)
{
    unsigned newest = SLOTS;

    for (unsigned slot = 0; slot < SLOT_UNDO; slot++) {
        if (quick_save_can_load(slot) && (newest == SLOTS || slots[slot].head.state.made > slots[newest].head.state.made)) {
            newest = slot;
        }
    }
    return newest;
}

/* ---- making it ---- */

/* The record, whose bytes are all 0 before. Whoever has the screen knows whether the party stands free, and where. */
static void note_game(QuickSave *quick)
{
    const FrameWork *work = system_frame_work_now();

    quick->version = FILE_VERSION;
    quick->size = sizeof *quick;
    quick->last_saved_place = last_saved_place;
    quick->game = game;
    if (work != NULL && work->run == FieldFrameWork && !movie_shows() && FieldMayQuickSave()) {
        quick->has_place = true;
        FieldQuickNote(&quick->game);
    } else if (work != NULL && work->run == WorldFrameWork && !movie_shows() && WorldMayQuickSave()) {
        quick->has_place = true;
        WorldQuickNote(&quick->game);
    }
    quick->check = sum_of(quick);
}

/* All of a new file; gives back how many bytes it has, 0 if it cannot be made. */
static size_t make_file(u8 *file)
{
    FileHead made;
    size_t state = state_copy_size(), sound = sound_state_size();
    u8 *at = file + STATE_AT;

    memset(&made, 0, sizeof made);
    if (!state_copy(at)) {
        return 0;
    }
    if (!sound_state_copy(at + state)) {
        fprintf(stderr, "quick save: made without the sound\n");
        sound = 0;
    }
    note_game(&made.quick);
    made.state = (StateHead){
        .program = program, .data = game_data, .state_bytes = (u32)state, .sound_bytes = (u32)sound,
        .print = print_of(at, state + sound), .mark = DATE_MARK, .made = (int64_t)time(NULL)
    };
    memcpy(file, &made, sizeof made);
    return STATE_AT + state + sound;
}

/* What stands in the file afterwards is looked at, as that is what will be loaded. One that could not be written leaves
   the older one as it was. */
bool quick_save_make(unsigned slot)
{
    u8 *file = calloc(1, STATE_AT + state_copy_size() + sound_state_size());
    size_t bytes = file != NULL ? make_file(file) : 0;
    bool written = bytes != 0 && nshvc_save_write(files[slot], file, (u32)bytes) == 0;

    if (written) {
        read_head(slot);
        written = slots[slot].there && memcmp(&slots[slot].head, file, sizeof slots[slot].head) == 0;
    }
    if (!written) {
        fprintf(stderr, "quick save: %s could not be written\n", files[slot]);
    }
    free(file);
    return written;
}

/* ---- loading it ---- */

bool quick_save_can_load(unsigned slot)
{
    return quick_save_kind(slot) == SLOT_EXACT || quick_save_kind(slot) == SLOT_PLACE;
}

/* The state in the place of the one there is. The saved games are not of it: they stay as they are now. The game is in
   the language it was in when the state was made, until it changes (language.h). */
static bool take_state(u8 *state, size_t bytes, u8 *sound)
{
    if (sound != NULL && !sound_state_unpack(sound)) {
        return false;
    }
    if (!state_take(state, bytes)) {
        return false;
    }
    data_language(language_japanese);
    picture_came_back();
    saved_games_read_again();
    sound_state_take(sound);
    return true;
}

static bool load_state(const Slot *of, const char *name, bool keeps)
{
    const FileHead head = of->head;     /* undo.sav is written anew here, and may be the one that is loaded */
    size_t state = head.state.state_bytes, sound = head.state.sound_bytes, bytes = STATE_AT + state + sound;
    u8 *file;
    bool taken;

    if (sound != 0 && sound != sound_state_size()) {
        return false;
    }
    file = malloc(bytes);
    taken = file != NULL && nshvc_save_read(name, file, (u32)bytes) == (int)bytes
        && memcmp(file, &head, sizeof head) == 0 && print_of(file + STATE_AT, state + sound) == head.state.print;
    if (taken && keeps) {
        (void)quick_save_make(SLOT_UNDO);
    }
    taken = taken && take_state(file + STATE_AT, state, sound != 0 ? file + STATE_AT + state : NULL);
    free(file);
    return taken;
}

/* When the state is not good after all, the place still is. */
bool quick_save_load(unsigned slot, bool keeps)
{
    const Slot *of = &slots[slot];

    if (of->same_build && load_state(of, files[slot], keeps)) {
        return true;
    }
    if (!of->there || !of->head.quick.has_place) {
        return false;
    }
    wanted_place = of->head.quick;
    if (keeps) {
        (void)quick_save_make(SLOT_UNDO);
    }
    wanted = true;
    system_restart();
    return true;
}

bool quick_save_return(void)
{
    if (!wanted) {
        return false;
    }
    wanted = false;
    game = wanted_place.game;
    language_names_fit(&game);
    last_saved_place = wanted_place.last_saved_place;
    play_time_stopped = false;
    SoundRequest(SOUND_MONO, game.settings.mono, 0, 0);
    return true;
}
