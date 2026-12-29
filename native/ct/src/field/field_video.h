/*
 * field_video.h: the picture of a place, which the field and the battles fought in it share. The field owns it; the
 * battle's display (btlgfx/) writes its windows and its fighters into the same sets and maps.
 *
 * The picture is mode 1 with layer 3 in front. Layers 1 and 2 have one set of tiles, layer 3 a set of its own.
 *
 * Each layer's map holds the whole place, however large it is: the original sent a strip of it at each step, here
 * nothing is sent as the view moves. A layer that is smaller than FIELD_MAP_CELLS is there so many times over that the
 * map is full, so that it goes round as the original's did. Below that, from row FIELD_WINDOW_ROWS on, a map has the
 * rows of the windows that lie over the picture: the dialogue's frame and letters, the battle's windows. In the
 * original the lines of a window showed another map; here they show these rows of the same map, by their own scroll
 * (picture_lines). As a map has more rows than go round, whoever scrolls keeps each line's row within the place's own
 * rows: FieldRowScroll.
 *
 * What the picture is made of lies in field_screen, as numbers that the main program changes at any time. Nobody writes
 * them into `picture` but FieldScreenShow, which the frame work of whoever has the screen calls once a frame, before
 * what that one adds. So the layers, the sprites and the colours of a frame always belong together.
 *
 * A battle takes the picture over like this (battle_handover.c, battle_return.c):
 *
 *  - The field has closed its window, taken away its effects, and filled battle_request (system/game.h). field_screen says
 *    how the place is seen; it stays the place's throughout. The battle keeps what it changes of it in variables of its own
 *    and lays it over `picture`, or it changes field_screen and puts that back.
 *  - Then BattleRun is called. It sets a frame work of its own with system_frame_work and puts the field's back before it is
 *    done. Its frame work calls, in this order: FieldBattlePicture (the layers that move by themselves go on, and
 *    FieldScreenShow), FieldBattleLines (what the place changes by line), and then what is the battle's own.
 *  - It writes its windows into rows FIELD_BATTLE_ROWS on of the maps, its font into field_over_tiles from
 *    FIELD_OVER_LETTERS on, and its colours into the sprites' half of shown_colours and screen_colours and into palettes 0
 *    of the layers. The sprites are picture.sprites, all of them its own, and so are their tiles: it points
 *    picture.sprite_tiles at a set of its own, and FieldSpritesShow points it back.
 *  - The rows of the place, its tiles and its palettes 1 to 7 are the place's. A battle that changes them need not put
 *    them back: afterwards the field makes maps, tiles of its windows and the sprites' colours anew. It does not load the
 *    place's own tiles and colours again, as the original did not.
 *  - FieldCutShow comes last in its frame work, when all lines and windows are set.
 *  - Everything that stands on the ground is drawn `field_slide_x` columns further right and `field_slide_y` rows further
 *    down than its place on the screen: fighters, effects, hands that point at fighters. The windows are not.
 */
#ifndef CT_FIELD_VIDEO_H
#define CT_FIELD_VIDEO_H

#include "video/picture.h"

enum {
    FIELD_LAYERS = 3,
    FIELD_MAP_CELLS = 128,              /* the largest place: 64 map tiles of 16 dots each way */
    FIELD_WINDOW_ROWS = 128,            /* the first of the windows' rows, and how many there are */
    FIELD_WINDOW_ROWS_COUNT = 64,
    FIELD_MAP_ROWS = FIELD_WINDOW_ROWS + FIELD_WINDOW_ROWS_COUNT,
    /* the windows' rows: the original's own maps, 32 rows each */
    FIELD_DIALOGUE_ROWS = FIELD_WINDOW_ROWS,        /* layer 1 the frame, layer 3 the letters (its map at word 0x1C00) */
    FIELD_BATTLE_ROWS = FIELD_WINDOW_ROWS + 32,     /* layer 3 (and 1) in a battle: (its map at word 0x7800) */

    FIELD_SIDE_TILES = 1024,            /* of 16 colours, for layers 1 and 2: in front of these those of the place, by the
                                           original's numbers; from here on the scenery at its sides (map_sides.c) */
    FIELD_GROUND_TILES = FIELD_SIDE_TILES + 8192,
    FIELD_FRAME_TILES = 0x0F0,          /* the first of the 16 of the window's frame; and four more */
    FIELD_FRAME_TILES_MORE = 0x3FC,
    FIELD_OVER_TILES = FIELD_SIDE_TILES + 8192,     /* of 4 colours, for layer 3: its scenery at the sides from there on too */
    FIELD_OVER_POINTER = 0x0FC,         /* the four of the pointer of a choice */
    FIELD_OVER_LETTERS = 0x100,         /* from here on the dialogue's letters, in a battle the font */
    FIELD_FIGURE_TILES = 0x200,         /* sprite tiles, of 16 colours: in front of these the small sprites and the
                                           effects', by the original's numbers; from here on each object has a room
                                           (object_tile) */
    FIELD_FIGURE_ROOM = 6 * 16,
    FIELD_FIGURES = 64,                 /* FIELD_OBJECTS (field_objects.h) */
    FIGURE_ROOMS = 2,                   /* each: the one that the picture shows, and the one for its next pose */
    FIELD_SPRITE_TILES = FIELD_FIGURE_TILES + FIELD_FIGURES * FIGURE_ROOMS * FIELD_FIGURE_ROOM,
    FIELD_FIGURE_PALETTES = 8           /* object n's colours: sprite palette FIELD_FIGURE_PALETTES + n
                                           (field_colours.h) */
};

extern TileSet field_ground_tiles, field_over_tiles, field_sprite_tiles;
extern TileMap field_maps[FIELD_LAYERS];

/* The rows of a layer's own map after which it goes round, in cells: a power of two. */
static inline int FieldLayerRows(int layer) { (void)layer; return FIELD_MAP_CELLS; }
/* The columns and rows of the picture that a layer stands further right and down: all of field_slide for one that goes
   along with the view, half for one of half speed, nothing for one that is on its own (field_view.c). */
int FieldLayerSlideX(int layer);
int FieldLayerSlideY(int layer);

/* The row scroll of a layer on a line so that the row it shows is within the place's rows, of which there are `rows`
   (a power of two): what picture_lines wants for a line of the place. `line` counts from the screen's first; `scroll`
   is the layer's. */
static inline s32 FieldRowScroll(s32 scroll, int line, int rows)
{
    int dots = rows * 8;
    int row = (scroll + line + 1) & (dots - 1);

    return row - line - 1;
}

/* ---- how the place is seen ---- */

/* The colour mathematics, $7E0BE0: which layers' dots are mixed with the sub screen, or the tint where that is empty. */
typedef struct ColourMixing {
    u8 layers;                          /* SHOW_ bits */
    bool subtract, half;
} ColourMixing;
ColourMixing FieldMixingOf(u8 setting); /* from the byte of a place's record or a script: bits 0 to 5, 6 half, 7
                                           subtract */
u8 FieldMixingByte(ColourMixing mixing);

/* The fixed colour, $7E0121: one strength in some of the three parts of a colour. */
enum { TINT_RED = 1, TINT_GREEN = 2, TINT_BLUE = 4 };
typedef struct Tint {
    u8 parts;                           /* TINT_ bits */
    u8 strength;                        /* 0 to 31 */
} Tint;
static inline u16 field_tint_colour(Tint tint)
{
    unsigned strength = tint.strength & 31u;

    return (u16)((tint.parts & TINT_RED ? strength : 0) | (tint.parts & TINT_GREEN ? strength << 5 : 0)
                 | (tint.parts & TINT_BLUE ? strength << 10 : 0));
}

typedef struct FieldScreen {
    s32 scroll_x[FIELD_LAYERS];         /* the dot of each layer's map in the screen's first column; $7E1D87. In the
                                           picture the screen stands field_slide_x further right, field_slide_y further
                                           down */
    s32 scroll_y[FIELD_LAYERS];         /* and the row above the one on the screen's first line. Both on the place's
                                           own map: they do not go round until FieldScreenShow */
    u8 main, sub;                       /* SHOW_ bits: $7F1520, $7F1521. The place's own are field_map's (field_map.h) */
    ColourMixing mixing;
    Tint tint;
    ColourRegion unmixed;               /* where no mathematics is done, by window 2 ($7E0BDE); REGION_NEVER:
                                           everywhere it is */
    u8 brightness;                      /* 0 to 15: $7E0119 */
    s16 shake_x, shake_y;               /* the sprites, and all layers but those on their own, stand so many dots further
                                           left and up, 0 or 1: $7E1D4E */
    bool waves[FIELD_LAYERS];           /* $7E1DFD, $7E1DF9: layers 2 and 3 */
    u8 wave_line;                       /* $7E1DFB: the wave goes on by one a frame, and along with layer 3 */
} FieldScreen;
extern FieldScreen field_screen;

/* The sprites of a place, from front to back: as many as there are to be seen, on the original's screen's own columns and
   lines. FieldSpritesShow adds field_slide to them. */
enum { FIELD_SPRITES = SPRITES };
extern Sprite field_sprites[FIELD_SPRITES];
extern u16 field_sprite_count;

/* ---- a wide picture (docs/ct/native/WIDE_VIEW.md, "Places") ---- */

/* How far the game's own screen stands from its place in the picture, so that the picture ends where the place does. */
extern s16 field_slide_x, field_slide_y;
/* What of the picture shows the place: the first and the last column and line. Beyond it is black. */
typedef struct FieldCut { s16 left, right, top, foot; } FieldCut;
extern FieldCut field_cut;

/* How far the camera that is shown is from the game's, in 256ths of a dot, and how much further to the right and down the
   place's edges are seen for it (field_camera.c). For a picture that glides. */
typedef struct FieldEase { s16 x, y; FieldCut cut; } FieldEase;
extern FieldEase field_ease;
void FieldCameraForget(void);           /* a place begins */
void FieldCameraWent(int x, int y);     /* the view has made a step, in 16ths of a dot */
void FieldCameraGoesOn(void);           /* a frame on, behind FieldViewFit */
/* An ease that shows nothing past the place that the game's camera does not (field_view.c). */
int FieldEaseWithin(bool across, int ease);
void FieldCutEase(void);                /* field_ease.cut */

/* ---- field_video.c ---- */

void FieldPictureStart(void);           /* the sets, the maps and the mode; what is in them stays */
void FieldScreenShow(void);             /* field_screen and shown_colours into `picture`, all lines alike */
void FieldSpritesShow(void);            /* field_sprites, their tiles and the objects' palettes into it; not in a
                                           battle */
void FieldCutShow(void);                /* blackens what lies beyond field_cut, whatever lines and windows say: the
                                           last thing of a frame, for a frame work that changes any of them */

/* The place's colours lie in screen_colours and shown_colours (system/game.h). */

#endif
