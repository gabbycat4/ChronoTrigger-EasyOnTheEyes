/*
 * shell_tables.h: what the program round the game shows of it: the pictures of the touch controls (input/touch_art.h),
 * which are here all together because the controls lie over every part of the game, and the names that the game itself
 * gives.
 */
#ifndef CT_SHELL_TABLES_H
#define CT_SHELL_TABLES_H

#include "data/data.h"
#include "system/game.h"
#include "video/picture.h"

/* What the seven and the Epoch are called before the player names them. The game's first
   script writes them as a new game begins. */
extern const u8 (*first_names)[NAME_LETTERS];

/* A, B, L, R, X and Y as the dialogues write them, in the order of the lock's TouchSpots. */
enum { LOCK_LETTERS = 6, LOCK_LETTER = 12 };
typedef struct LockLetter { u8 dots[LOCK_LETTER][LOCK_LETTER]; } LockLetter;
extern const LockLetter *lock_letters;

/* ---- pictures ---- */

typedef struct ShellPicture {
    u8 wide, high;
    s8 left, top;                       /* its first dot, from the point it stands on */
    u16 colours[16];
    u8 dots[];                          /* row by row; 0 is see-through */
} ShellPicture;

typedef enum ShellPictureNumber {
    PICTURE_HAND,                       /* the menus' */
    PICTURE_POINTER,                    /* a triangle that points up */
    PICTURE_EXCHANGE, PICTURE_PENCIL,   /* of the main menu's choices: the marching order, and saving */
    PICTURE_CHEST,
    PICTURE_SAVE_LIGHT,                 /* four */
    PICTURE_EPOCH_STANDS = PICTURE_SAVE_LIGHT + 4,
    PICTURE_EPOCH_FLIES,                /* two */
    PICTURE_DACTYL_STANDS = PICTURE_EPOCH_FLIES + 2,
    PICTURE_DACTYL_FLIES,               /* four */
    PICTURE_FACES = PICTURE_DACTYL_FLIES + 4,   /* 48 dots square: the seven and the Epoch */
    PICTURE_MEMBERS = PICTURE_FACES + NAMES     /* of each member those of MemberPicture */
} ShellPictureNumber;

typedef enum MemberPicture {
    MEMBER_STANDS,
    MEMBER_RUNS,                        /* four, to the right */
    MEMBER_DANCES = MEMBER_RUNS + 4,    /* two each for the four figures of the dance of old, in the script's order */
    MEMBER_LEFT_ARM = MEMBER_DANCES + 8, MEMBER_RIGHT_ARM, MEMBER_LAUGHS, MEMBER_STARTS,    /* as their clone does */
    MEMBER_PICTURES
} MemberPicture;
enum { SHELL_PICTURES = PICTURE_MEMBERS + CHARACTERS * MEMBER_PICTURES };

const ShellPicture *shell_picture(unsigned number);
static inline const ShellPicture *member_picture(u8 member, unsigned picture)
{
    return shell_picture(PICTURE_MEMBERS + member * MEMBER_PICTURES + picture);
}

/* Each world from above, in 15-bit colours. */
enum { ERA_MAP_WIDE = 32, ERA_MAP_HIGH = 21 };
typedef struct EraMapPicture { u16 colours[ERA_MAP_HIGH][ERA_MAP_WIDE]; } EraMapPicture;
enum { ERA_MAPS = 8 };
extern const EraMapPicture *era_map_pictures;

#endif
