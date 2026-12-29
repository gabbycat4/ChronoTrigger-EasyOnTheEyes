/*
 * btlgfx_figures.h: who is seen in a battle: the eleven figures (three of the party, then eight enemies), the eight
 * effect sprites of an action, their pictures, the marks and colours of a state, the enemies' own walks, and where
 * everybody stands.
 *
 * What a fighter is by the rules (hit points, states, orders) is in battle/fighters.h under the same numbers, 0 to 10,
 * and lists of figures end with FIGHTER_NONE as lists of fighters do. A BattleFigure is only what is seen of him. Where
 * it stands and how it moves is its Mover (btlgfx_ways.h).
 */
#ifndef CT_BTLGFX_FIGURES_H
#define CT_BTLGFX_FIGURES_H

#include "battle/fighters.h"
#include "btlgfx/btlgfx_art.h"
#include "btlgfx/btlgfx_ways.h"
#include "system/flow.h"
#include "video/picture.h"

enum {
    EFFECT_SPRITES = 8,
    NO_PICTURE = 0xFF
};
_Static_assert((int)MOVER_FIGURES == (int)FIGHTERS && (int)MOVER_SPRITES == (int)EFFECT_SPRITES, "a mover for each");

typedef enum FigureHiding {
    FIGURE_SEEN,
    FIGURE_HIDDEN,                      /* a script has taken him off the picture */
    FIGURE_KEPT_BACK                    /* he is not there for anybody yet: not drawn, not aimed at, no name, in
                                           nobody's way */
} FigureHiding;

typedef enum FigureFront {
    FRONT_USUAL,                        /* drawn by how low he stands */
    FRONT_FIRST,                        /* before everybody */
    FRONT_FREE                          /* and nobody is stopped by him (bit 7) */
} FigureFront;

/* An animation that a script has started (sprite_animation, fighter_animation). */
typedef enum Playing { PLAYS_NOT, PLAYS_ONCE, PLAYS_ON } Playing;

enum { TRAIL_COPIES = 4, STATE_MARK_PICTURES = 4 };

/* What the state of a fighter shows as (BattleGfxStateLook): a mark beside him or colours that glow. */
enum { STATE_LOOKS = 15, STATE_LOOK_NONE = 0xFF, STATE_LOOK_WEAK = 0x80 };

/* FigureLook.marks of an enemy. */
enum EnemyMarks {
    ENEMY_FLOATS = 0x80,                /* it stops nobody (FRONT_FREE); others and holes stop it as they do all */
    ENEMY_TALL = 0x20, ENEMY_LEADS = 0x08, ENEMY_IS_PART = 0x04
};

typedef struct BattleFigure {
    bool present;                       /* in this battle ($7E96F5) */
    FigureHiding hiding;                /* $7E9FF7 */
    bool is_out;                        /* fallen, or away for a while: cannot be aimed at ($7EA0A8) */

    /* the picture */
    FigureLook look;                    /* tiles, poses, animations, size (data/field_figures_tables.h): $7E967C */
    u8 picture;                         /* the one last made; NO_PICTURE: make it anew ($7E9907) */
    u8 first_picture;                   /* the one he starts with, which the field gave ($7EA4DC) */
    u8 room, room_listed;               /* of tiles: the one that it is in, and the one that the list of sprites shows */
    u8 sprite_count;
    Sprite sprites[LOOK_SPRITES_MOST];  /* of that picture, their x and y from his place ($7E9F47) */
    u8 palette, usual_palette;          /* the sprites' line of colours, now and usually ($7E993C, $7E9888). 0 is an
                                           enemy's with colours of its own: PALETTE_OWN */
    u8 priority, usual_priority;        /* 0 to 3; an enemy with 0 goes without dissolving ($7E99B5, $7E9F3B) */
    FigureFront front;                  /* $7EA5CD; FRONT_FREE from the start for an enemy that floats */
    bool has_shadow;                    /* a script gave him one ($7EA5D8) */
    bool number_bounces_low;            /* the number over him takes the other table of steps ($7EA0DC) */
    bool part_of_special_enemy;         /* $7EA08C: ENEMY_IS_PART of an enemy's marks */

    /* where and how */
    s8 shift_x, shift_y;                /* he is drawn so many dots beside his place ($7EA4A4, $7EA4AF) */
    u8 usual_speed, usual_delay;        /* of his own walk ($7E98BF, $7E973F) */
    s8 body_x, body_y;                  /* from his place to the middle of his body ($7E9708, $7E9713) */
    bool number_on_body;                /* a number stands over that middle and not over his place ($7EA003): ENEMY_TALL
                                           of an enemy's marks */
    u8 half_width, box_height;          /* $7E971E, $7E9729 */

    /* an animation of a script */
    struct {
        Playing playing;                /* $7EA124 */
        u8 pose;                        /* which part of his body's list */
        u8 step;                        /* 0xFF before the first ($7EA13A) */
        u8 frames;                      /* the picture still stays ($7EA12F) */
        Facing facing;                  /* he had at the last step ($7EA214) */
        bool once_begun;                /* $7EA145 */
        u8 only_step;                   /* one more than the only step to be shown; 0: all ($7EA150) */
    } play;

    /* a way round what stands in the way, a hop of eight steps from square to square (walk_paths.c) */
    struct {
        bool on;                        /* $7EA15B */
        u8 begun;                       /* $7EA166 */
        s8 countdown;                   /* steps left of the hop, below 0 when it is done ($7EA500) */
        u8 turn;                        /* which hop: hop_ways ($7EA517) */
        u8 square;                      /* 16 by 16, the row in the upper four bits ($7EA53D) */
        u8 way_back;                    /* $7EA548 */
        Point place;                    /* $7EA553 */
    } path;

    struct {                            /* $7EAB13 to $7EAB3F */
        u8 frames, width, countdown, delay;
        bool other_side;
    } shake;

    struct {                            /* a trail of copies ($7EA192, $7EAB67 to $7EABE0, $7EAC64) */
        bool on;
        u8 delay, countdown;
        Point places[TRAIL_COPIES];     /* the newest first */
    } trail;

    /* what a script does with his colours */
    u8 flicker_countdown;               /* $7EA17C */
    bool flicker_other;                 /* he is in the effect's colours just now ($7EA187) */

    /* his state */
    u8 look_wanted, look_shown;         /* STATE_LOOK_ or the way ($7EA441, $7EA44C) */
    bool glows;                         /* $7EA46D */
    u8 glow_step;                       /* 0 to 61 ($7EA499) */
    bool state_colours;                 /* two of his colours are others ($7EA478) */
    struct {                            /* $7EA48E, $7EA4BA to $7EA4DB */
        bool on;
        u8 kind;                        /* state_marks: 0 to 7 */
        u8 picture, countdown, delay;
    } mark;

    /* the number over him: four digits that bounce ($7E922D, $7EA3D4) */
    struct {
        bool on;
        Sprite digits[4];
    } number;
} BattleFigure;
extern BattleFigure figures[FIGHTERS];

/* What only an enemy has, by his number 0 to 7. */
enum { ENEMY_FRAMES = 8, ENEMY_MOVE_NONE = 0xFF };
typedef struct EnemyFigure {
    u16 kind;                           /* $7E9853 */
    s16 leader_x, leader_y;             /* from the enemy that leads to him ($7EAA64, $7EAA6C) */

    /* his own animation between actions */
    u8 frames[ENEMY_FRAMES], times[ENEMY_FRAMES];       /* pictures, and rounds each stays, 0 the end ($7E97D9, $7E9799)
                                                           */
    u8 frame, frame_wait;               /* $7E969C, $7E9694 */
    Facing facing_before;               /* those were taken for ($7E96E9) */

    /* his own walk between actions (enemy_wander.c) */
    u8 move;                            /* WantedMove: how he moves now, and what the animation was taken for;
                                           ENEMY_MOVE_NONE ($7E974A) */
    u8 kept_move;                       /* he goes back to it when he stops standing ($7E5E1D) */
    u8 target;                          /* the fighter he walks towards ($7E9752). stands_watching (fighters.h) says
                                           that he has come to him */
    Point watched;                      /* where that fighter stood then ($7E9831) */
    bool walks;                         /* a walk of eight dots is under way ($7E98A7) */
    u8 walk_step;                       /* dots of it done ($7E9737) */
    u8 heading;                         /* $7E9786 */
    Point walk_from;                    /* $7E98AF, $7E98B7 */
    u8 step_countdown;                  /* $7E9819 */
    u8 walk_countdown, walk_pause;      /* frames until he walks on, and how many that are ($7E9897, $7E989F) */
    u8 turned_aside;                    /* his way was closed and he tries another ($7E9791) */
    Point spot;                         /* he makes for ($7EA5E4) */
    bool orbits_back;                   /* $7EA5F4 */
    struct { bool kept; Point middle; u8 angle; bool back; } pace;      /* a round about his first place ($7EA5FD) */
} EnemyFigure;
extern EnemyFigure enemy_figures[ENEMIES];
static inline BattleFigure *enemy_figure(unsigned enemy) { return &figures[FIRST_ENEMY + enemy]; }

/* What only a member of the party has, by the place in the party. */
typedef struct MemberFigure {
    u8 character;                       /* game.march */
    u8 frame_wait;                      /* rounds until the next picture ($7E9689) */
    u8 pose_step;                       /* of his pose; 0xFF begins it anew ($7E968C) */
    u8 pose_before;                     /* the pose his picture was last made for ($7EA103) */
    u8 nearest_enemy;                   /* $7E99DA */
    bool falls;                         /* this action brings him down ($7EA119) */
} MemberFigure;
extern MemberFigure member_figures[MEMBERS];

/* The eight sprites of an action: a weapon, a flash, what flies. Their Movers are sprite_mover's. */
enum { LEADER_NONE = 0xFF, LEADER_SPRITE = 0x40 };
enum { ORDER_BEFORE = 1, ORDER_BEHIND = 2 };
typedef struct EffectSprite {
    bool shown;                         /* $7EA1D8 */
    s16 shift_x, shift_y;               /* this picture's own, from its place ($7EA260) */
    u8 picture;                         /* a layout: 0 to 31 the action's, from 32 the single sprites ($7EA2C0) */
    u8 priority, usual_priority;        /* $7EAB5F, $7EAB57 */
    u8 leader;                          /* whom it goes along with: a figure, LEADER_SPRITE + a sprite, LEADER_NONE
                                           ($7EA437) */
    u8 order[FIGHTERS];                  /* is it drawn before or behind each figure: ORDER_ ($7EA3DF) */
    u8 order_figure;                    /* the figure of the last such command, whom it also circles ($7EAB4F) */
    struct {
        Playing playing;                /* $7EA1A8 */
        u32 frames;                     /* its list: the first in action_frames ($7EA220) */
        u8 steps_a_facing;              /* the step with the middle mark, or 0 ($7EA238) */
        Facing facing_before;           /* $7EA2B8 */
        u8 step;                        /* 0xFF before the first ($7EA1B8) */
        u8 frames_left;                 /* $7EA1B0 */
        bool once_begun;                /* $7EA1C0 */
        bool only_step;                 /* $7EA1C8 */
    } play;
} EffectSprite;
extern EffectSprite effect_sprites[EFFECT_SPRITES];

/* ---- what they share ---- */

typedef struct FigureShow {
    u8 sprite_priority;                 /* 2 or 3: what all of them start with ($7EA5E3) */
    u8 turn;                            /* which group of figures is worked on: 0 the party, 1 to 3 the enemies by three
                                           ($7E00A4) */
    u8 turning_member;                  /* who may turn to an enemy next ($7EA098) */
    bool turning_asked;                 /* bit 7 of it: somebody waits to be next */
    u8 state_turn;                      /* the enemy whose state is looked at next ($7E99D9) */
    bool states_round_done;             /* $7EA102 */
    bool walks_held;                    /* the enemies take no steps of their own: an action begins ($7EA0FD) */
    bool leader_present;                /* the enemies keep their places to one of them ($7EAA63) */
    u8 leader;                          /* $7EA002 */
    bool joined_enemy;                  /* the first and the seventh enemy are one body ($7EA113) */
    bool battle_over;                   /* the marks of states are not drawn any more ($7EA0FE) */
    bool sprites_held;                  /* they stand still: an effect wants it ($7EA028) */
    bool palettes_swapped;              /* the fighters are in the other sprite palettes ($7EA101) */
    u8 pointer_step;                    /* the pointer's colour: 0 to 61 ($7EA4EF) */
    u8 blink_countdown;                 /* until battle_menu.low_life_blink changes ($7EA112) */
} FigureShow;
extern FigureShow figure_show;

/* The twelve colours of an effect that go round on the fighters (script_palettes.c). */
typedef struct ColourRound { bool on, background_too; u8 countdown, period; } ColourRound;
extern ColourRound colour_round;        /* $7EAB4A to $7EAB4E, $7EA08B */

/* The special enemies, who ask something of the picture of their own (special_enemy_table). */
typedef struct SpecialEnemy {
    u8 kind;                            /* 0 none ($7E99D2) */
    bool ends;                          /* bit 7: it ends in its own way */
    u8 first_colour;                    /* it keeps the background's colours from here on for itself ($7E99D3) */
} SpecialEnemy;
extern SpecialEnemy special_enemy;

/* The field by squares of 16 dots, 16 by 16. */
enum { FIELD_SQUARES = 256, SQUARE_WALL = 0x40, SQUARE_HOLE = 0x80 };
extern u8 ground_map[FIELD_SQUARES];    /* SQUARE_ bits: nobody can stand there ($7E7BFD) */
extern u8 taken_squares[FIELD_SQUARES]; /* the same with those that fighters stand on ($7E7CFD) */
static inline unsigned square_of(Point place)
{
    int column = place.x < 0 ? 0 : place.x > 255 ? 15 : place.x >> 4;
    int row = place.y < 0 ? 0 : place.y > 255 ? 15 : place.y >> 4;

    return (unsigned)(row * 16 + column);
}

/* The box a figure stands in, worked out from a place that is tried (fighter_boxes.c). */
typedef struct Box { s16 left, top, right, bottom; } Box;
extern Point box_places[FIGHTERS];       /* $7EA039, $7EA050 */
extern Box boxes[FIGHTERS];              /* $7E975A to $7E977B */
extern bool ground_free;                /* SQUARE_HOLE does not stop whoever is tried ($7E9875) */

/* ---- pictures (fighter_pictures.c, fighter_animation.c) ---- */

/* Makes a figure's picture at once, whatever its size: its tiles into his room of battle_sprite_tiles, and its sprites.
   Nothing if he has it already. Any number of figures may change in one frame. An enemy of LOOK_HUGE always has his
   first picture, as in the original. */
void BattleGfxBuildPicture(unsigned figure, u8 picture);
void BattleGfxAnimate(void);            /* the group figure_show.turn is moved on */
static inline void forget_picture(unsigned figure) { figures[figure].picture = NO_PICTURE; }

/* ---- states (fighter_states.c) ---- */

bool BattleGfxFaceEnemy(unsigned member);       /* true: he has turned */
u8 BattleGfxFindPose(unsigned fighter);         /* the pose his state asks for; sets look_wanted */
void BattleGfxShowState(unsigned fighter);
void BattleGfxStateShowsNot(unsigned fighter);
void BattleGfxCheckStates(void);

/* ---- places (fighter_boxes.c, fighter_questions.c, enemy_wander.c) ---- */

void BattleGfxFindAllBoxes(void);
void BattleGfxFindBox(unsigned figure);         /* from box_places */
bool BattleGfxTouchesFighter(unsigned figure, unsigned other);
bool BattleGfxTouchesObstacle(unsigned figure);
/* Whether two fighters stand no more than so many dots apart: BattleGfxIsWithin4, 4Again, 16, 32, 40 and 64 of the
   original, and BattleGfxMeasure. */
bool BattleGfxIsWithin(unsigned one, unsigned other, unsigned dots);
u8 BattleGfxNearestEnemy(unsigned fighter);     /* the questions 0 and 2 for the display's own use; FIGHTER_NONE: nobody
                                                   */
u8 BattleGfxNearestMember(unsigned fighter);
void BattleGfxEnemiesWander(void);
/* The first of all others whom he touches, FIGHTER_NONE for nobody: BattleGfxTouchesFighter of the original, which went
   through all of them. */
u8 BattleGfxTouchesAnybody(unsigned figure);
/* BattleGfxIsWithin for places where no fighter need stand. */
bool BattleGfxPlacesAreWithin(Point one, Point other, unsigned dots);

/* ---- those who fall (fighter_records.c, enemy_dissolve.c) ---- */

Flow BattleGfxRemoveFallen(void);               /* the enemies that the rules say are beaten leave the picture */
Flow BattleGfxDissolveBattler(unsigned figure);  /* enemy_dissolve.c */

/* ---- the party's poses (party_poses.c) ---- */

void BattleGfxDrawAllFighters(void);            /* everybody's first picture */
Flow BattleGfxPartyReadyPose(void);

/* The line of colours its sprites are drawn in: `palette`, or its own (battle_frame_work.c). */
unsigned figure_palette(unsigned figure);
void BattleGfxOwnColours(void);                 /* once a frame, when all other colours are done */

/* ---- setting up (battle_start_records.c, battle_start_sprites.c) ---- */

void BattleGfxStartRecords(void);
void BattleGfxStartVram(void);
void BattleGfxStartSprites(void);
/* Colours 13 to 15 of the members' palettes are their weapons', for as long as the battle lasts. */
void BattleGfxGiveWeaponColours(void);
void BattleGfxTakeWeaponColours(void);

/* ---- the sprites (battle_sprite_list.c) ---- */

/* picture.sprites: first the menus' hands and marker (menu_sprites, btlgfx_menus.h), then everybody from front to back.
   There is room for all that a battle can show; nothing is left out. */
void BattleGfxBuildSpriteList(void);
void BattleGfxClearSprites(void);
void BattleGfxFollowFigures(void);      /* who was moved behind the frame's work is there in a picture that glides (glide.h) */
void BattleGfxForgetWays(void);         /* as a battle opens: nobody has been anywhere yet */

#endif
