/* touch_art.c: the pictures of the touch controls (touch_art.h). */
#include <math.h>
#include <string.h>

#include "data/pause_tables.h"
#include "data/shell_tables.h"
#include "input/touch_art.h"

enum { TILE = 8 };
enum { PEN_WHITE = 1, PEN_GREY = 2, PEN_DARK = 3 };     /* the hand's and the pointer's colours */

static u16 pen(unsigned colour)
{
    return shell_picture(PICTURE_HAND)->colours[colour];
}

/* ---- the game's pictures ---- */

/* By the point it stands on. */
static void put_standing(ArtScreen *screen, int x, int y, const ShellPicture *picture)
{
    for (int row = 0; row < picture->high; row++) {
        for (int column = 0; column < picture->wide; column++) {
            u8 dot = picture->dots[row * picture->wide + column];

            if (dot != 0) {
                art_dot(screen, x + picture->left + column, y + picture->top + row, picture->colours[dot]);
            }
        }
    }
}

/* By its middle. */
static void put_middle(ArtScreen *screen, int x, int y, const ShellPicture *picture)
{
    put_standing(screen, x - picture->left - picture->wide / 2, y - picture->top - picture->high / 2, picture);
}

/* The hand and the pointer turned: by their middle, so many quarters of a turn to the right. One that is not lit is
   grey where the other is white. */
static void put_turned(ArtScreen *screen, int x, int y, const ShellPicture *picture, unsigned quarters, bool lit)
{
    int wide = picture->wide, high = picture->high;
    int across = quarters % 2 == 0 ? wide : high, down = quarters % 2 == 0 ? high : wide;

    for (int row = 0; row < high; row++) {
        for (int column = 0; column < wide; column++) {
            u8 dot = picture->dots[row * wide + column];
            const int to_x[] = { column, high - 1 - row, wide - 1 - column, row };
            const int to_y[] = { row, column, high - 1 - row, wide - 1 - column };

            if (dot != 0) {
                art_dot(screen, x - across / 2 + to_x[quarters], y - down / 2 + to_y[quarters],
                        picture->colours[dot == PEN_WHITE && !lit ? PEN_GREY : dot]);
            }
        }
    }
}

typedef enum ArtWay { WAY_UP, WAY_RIGHT, WAY_DOWN, WAY_LEFT } ArtWay;   /* the pointer's quarters */

static void put_pointer(ArtScreen *screen, int x, int y, ArtWay way, bool lit)
{
    put_turned(screen, x, y, shell_picture(PICTURE_POINTER), way, lit);
}

/* It points to the right of itself. */
static void put_hand(ArtScreen *screen, int x, int y, ArtWay way)
{
    put_turned(screen, x, y, shell_picture(PICTURE_HAND), (way + 3u) % 4, true);
}

/* On the run to the right, with the lines behind. */
static void put_runner(ArtScreen *screen, int x, int y, const TouchLook *look)
{
    enum { RUNS = 4, LINES = 3, LINE_LONG = 8, APART = 9, ABOVE = 27, BEHIND = 17 };
    static const u8 starts[LINES] = { 2, 0, 3 };

    for (int line = 0; line < LINES; line++) {
        int from = x - BEHIND + (starts[line] + look->beat) % RUNS;

        for (int i = 0; i < LINE_LONG; i++) {
            art_dot(screen, from + i, y - ABOVE + line * APART, pen(i < 2 ? PEN_GREY : PEN_WHITE));
            art_dot(screen, from + i, y - ABOVE + line * APART + 1, pen(PEN_DARK));
        }
    }
    put_standing(screen, x, y, member_picture(look->member, MEMBER_RUNS + (look->beat + 1u) % RUNS));
}

/* The middle of a face, so large that the window's frame stays round it. */
static void put_face(ArtScreen *screen, int x, int y, int side, u8 member)
{
    const ShellPicture *face = shell_picture(PICTURE_FACES + member);
    int left = (face->wide - side) / 2, top = (face->high - side) / 2;

    for (int row = 0; row < side; row++) {
        for (int column = 0; column < side; column++) {
            u8 dot = face->dots[(top + row) * face->wide + left + column];

            art_dot(screen, x + column, y + row, face->colours[dot]);
        }
    }
}

static void put_era(ArtScreen *screen, int x, int y, u8 era)
{
    const EraMapPicture *map = &era_map_pictures[era % ERA_MAPS];

    for (int row = 0; row < ERA_MAP_HIGH; row++) {
        for (int column = 0; column < ERA_MAP_WIDE; column++) {
            art_dot(screen, x - ERA_MAP_WIDE / 2 + column, y - ERA_MAP_HIGH / 2 + row, map->colours[row][column]);
        }
    }
}

/* A letter of a lock by its middle, as a dialogue writes it. */
static void put_lock_letter(ArtScreen *screen, int x, int y, TouchSpot spot)
{
    const LockLetter *letter = &lock_letters[spot - SPOT_LETTER_A];
    const u16 colours[] = { 0, pen(PEN_DARK), pen(PEN_GREY), pen(PEN_WHITE) };

    for (int row = 0; row < LOCK_LETTER; row++) {
        for (int column = 0; column < LOCK_LETTER; column++) {
            u8 dot = letter->dots[row][column] % COUNT(colours);

            if (dot != 0) {
                art_dot(screen, x - LOCK_LETTER / 2 + column, y - LOCK_LETTER / 2 + row, colours[dot]);
            }
        }
    }
}

/* ---- windows and words ---- */

static void lighten(ArtScreen *screen, int wide, int high)
{
    for (int y = TOUCH_ART_Y; y < TOUCH_ART_Y + high; y++) {
        for (int x = TOUCH_ART_X; x < TOUCH_ART_X + wide; x++) {
            u32 *dot = &screen->dots[y][x], made = *dot & 0xFF000000;

            for (int part = 0; part < 24 && *dot != 0; part += 8) {
                u32 light = *dot >> part & 0xFF;

                made |= (light + (0xFF - light) / 4) << part;
            }
            *dot = made;
        }
    }
}

/* A word with an edge of its own, so that it can be read where it lies over the window's frame. */
static void draw_caption(ArtScreen *screen, int x, int y, const char *word)
{
    enum { HIGH = 9 };
    static ArtScreen letters;

    art_clear(&letters);
    art_text(&letters, x, y, word, COLOUR_WHITE);
    for (int down = y - 1; down < y + HIGH; down++) {
        for (int across = x - 1; across < SCREEN_WIDTH - 1; across++) {
            bool beside = false;

            for (int i = 0; i < 9; i++) {
                beside |= letters.dots[down + i / 3 - 1][across + i % 3 - 1] != 0;
            }
            if (letters.dots[down][across] != 0) {
                screen->dots[down][across] = letters.dots[down][across];
            } else if (beside) {
                art_dot(screen, across, down, pen(PEN_DARK));
            }
        }
    }
}

/* ---- what is on each ---- */

/* What confirm does where the leader is, in the largest window by its middle: the word is over its lowest lines. */
static void draw_deed(ArtScreen *screen, int x, int y, const TouchLook *look)
{
    enum { FEET = 19 };
    const int nods = look->beat % 2;

    switch (look->deed) {
    case DEED_TALK:
        put_standing(screen, x - 8, y + FEET, member_picture(look->member, MEMBER_STANDS));
        touch_sign(screen, x + 9, y - 9 - nods, SIGN_TALK, SIGN_AS_IT_IS);
        break;
    case DEED_OPEN:
        put_middle(screen, x, y + 8, shell_picture(PICTURE_CHEST));
        put_hand(screen, x, y - 9 + nods, WAY_DOWN);
        break;
    case DEED_SAVE:
        put_middle(screen, x, y + 5, shell_picture(PICTURE_PENCIL));
        put_middle(screen, x + 6, y - 8, shell_picture(PICTURE_SAVE_LIGHT + look->beat));
        break;
    case DEED_ENTER:
        put_standing(screen, x - 9, y + FEET, member_picture(look->member, MEMBER_STANDS));
        touch_sign(screen, x + 9, y + 4, SIGN_DOOR, SIGN_AS_IT_IS);
        break;
    case DEED_BOARD_EPOCH:
        put_middle(screen, x, y + 5, shell_picture(PICTURE_EPOCH_STANDS));
        put_pointer(screen, x, y - 12 + nods, WAY_DOWN, true);
        break;
    case DEED_BOARD_DACTYLS:
        put_middle(screen, x, y + 5, shell_picture(PICTURE_DACTYL_STANDS));
        put_pointer(screen, x, y - 12 + nods, WAY_DOWN, true);
        break;
    case DEED_LAND:
        put_middle(screen, x, y - 5, shell_picture(look->dactyls ? PICTURE_DACTYL_FLIES + look->beat
                                                                 : PICTURE_EPOCH_FLIES + look->beat % 2));
        put_pointer(screen, x, y + 11 + nods, WAY_DOWN, true);
        break;
    case DEED_GO:
        touch_sign(screen, x, y - 1, SIGN_CLOCK, SIGN_AS_IT_IS);
        break;
    case DEED_LOOK:
    case DEED_NONE:
    case TOUCH_DEEDS:
        put_standing(screen, x - 8, y + FEET, member_picture(look->member, MEMBER_STANDS));
        put_hand(screen, x + 9, y - 1, WAY_RIGHT);
        break;
    }
}

/* What a script has the leader do, as the leader does it: the second picture of a step while it is held. */
static void draw_play(ArtScreen *screen, TouchSpot spot, int x, int feet, const TouchLook *look)
{
    unsigned picture = MEMBER_STANDS;

    if (spot >= SPOT_DANCE_1 && spot <= SPOT_DANCE_4) {
        picture = MEMBER_DANCES + 2u * (spot - SPOT_DANCE_1) + look->beat % 2u;
    } else if (spot == SPOT_DANCE_5) {  /* there are poses of four; it waves one arm and the other */
        picture = MEMBER_LEFT_ARM + look->beat % 2u;
    } else if (spot >= SPOT_LEFT_ARM && spot <= SPOT_STARTLE) {
        picture = MEMBER_LEFT_ARM + (unsigned)(spot - SPOT_LEFT_ARM);
    }
    put_standing(screen, x, feet, member_picture(look->member, picture));
}

/* What stands in a window, by its middle. */
static void draw_inside(ArtScreen *screen, TouchSpot spot, int x, int y, const TouchLook *look)
{
    enum { FACE = 36, FEET = 17, FEET_LARGE = 19, BESIDE = 6 };
    static const struct { TouchSpot spot; TouchSign sign; SignTurned turned; } signs[] = {
        { SPOT_BACK, SIGN_BACK, SIGN_AS_IT_IS }, { SPOT_DONE, SIGN_DONE, SIGN_AS_IT_IS },
        { SPOT_ERASE, SIGN_ERASE, SIGN_AS_IT_IS }, { SPOT_TYPE, SIGN_KEYBOARD, SIGN_AS_IT_IS },
        { SPOT_DELETE, SIGN_BIN, SIGN_AS_IT_IS }, { SPOT_LEAVE, SIGN_CLOSE, SIGN_AS_IT_IS },
        { SPOT_RESET, SIGN_RESET, SIGN_AS_IT_IS },
        { SPOT_LESS, SIGN_LESS, SIGN_AS_IT_IS }, { SPOT_MORE, SIGN_MORE, SIGN_AS_IT_IS },
        { SPOT_TIME, SIGN_CLOCK, SIGN_AS_IT_IS }, { SPOT_DRINK, SIGN_CUP, SIGN_AS_IT_IS },
        { SPOT_TURN_LEFT, SIGN_TURN, SIGN_AS_IT_IS }, { SPOT_TURN_RIGHT, SIGN_TURN, SIGN_MIRRORED },
        { SPOT_NEARER, SIGN_NEARER, SIGN_AS_IT_IS }, { SPOT_FARTHER, SIGN_FARTHER, SIGN_AS_IT_IS }
    };

    for (size_t i = 0; i < COUNT(signs); i++) {
        if (signs[i].spot == spot) {
            touch_sign(screen, x, y - (touch_spot_shape(spot).captioned ? 1 : 0), signs[i].sign, signs[i].turned);
            return;
        }
    }
    switch (spot) {
    case SPOT_HAND:
        draw_deed(screen, x, y, look);
        break;
    case SPOT_MENU:
        put_face(screen, x - FACE / 2, y - FACE / 2, FACE, look->member);
        break;
    case SPOT_PARTY:
        put_middle(screen, x, y - 1, shell_picture(PICTURE_EXCHANGE));
        break;
    case SPOT_MAP:
        put_era(screen, x, y - 1, look->era);
        break;
    case SPOT_DASH:
    case SPOT_RUN:
        put_runner(screen, x + 3, y + FEET, look);
        break;
    case SPOT_PAUSE:
        art_pause(screen, x - TILE / 2, y - TILE / 2);
        break;
    case SPOT_NEXT:
        put_pointer(screen, x, y - 1 + (look->beat == 3 ? 1 : look->beat), WAY_DOWN, true);
        break;
    case SPOT_MOVE:
        put_pointer(screen, x, y - 10, WAY_UP, true);
        put_pointer(screen, x, y + 5, WAY_DOWN, true);
        break;
    case SPOT_STOP:
        draw_play(screen, spot, x, y + FEET_LARGE, look);
        break;
    case SPOT_CODE:
        put_lock_letter(screen, x - BESIDE - 1, y - 7, SPOT_LETTER_L);
        put_lock_letter(screen, x + BESIDE + 1, y - 7, SPOT_LETTER_R);
        put_lock_letter(screen, x, y + 6, SPOT_LETTER_A);
        break;
    case SPOT_PAGE_UP:
    case SPOT_PAGE_DOWN: {
        ArtWay way = spot == SPOT_PAGE_UP ? WAY_UP : WAY_DOWN;

        put_pointer(screen, x, y - BESIDE + 1, way, true);
        put_pointer(screen, x, y + BESIDE - 1, way, true);
        break;
    }
    case SPOT_BEFORE:
        put_pointer(screen, x, y, WAY_LEFT, true);
        break;
    case SPOT_AFTER:
        put_pointer(screen, x, y, WAY_RIGHT, true);
        break;
    case SPOT_BOOST:
        put_pointer(screen, x - BESIDE - 1 + look->beat % 2, y - 1, WAY_RIGHT, true);
        put_pointer(screen, x + BESIDE + 1 + look->beat % 2, y - 1, WAY_RIGHT, true);
        break;
    default:
        if (spot >= SPOT_LETTER_A && spot <= SPOT_LETTER_Y) {
            put_lock_letter(screen, x, y, spot);
        } else if (touch_spot_word(spot) != NULL && !touch_spot_shape(spot).captioned) {
            art_text(screen, x - (int)touch_word_letters(spot) * TILE / 2, y - TILE / 2, touch_spot_word(spot),
                     COLOUR_WHITE);
        } else {
            draw_play(screen, spot, x, y + FEET, look);
        }
        break;
    }
}

/* The prompt is on the picture itself, over what is meant or hanging under the leader's feet, and has no window. */
static void draw_prompt(ArtScreen *screen, const TouchLook *look)
{
    const int x = TOUCH_ART_X + TOUCH_PROMPT / 2, y = TOUCH_ART_Y + TOUCH_PROMPT / 2 + look->beat % 2;

    switch (look->deed) {
    case DEED_TALK:
        touch_sign(screen, x, y, SIGN_TALK, look->hangs ? SIGN_UPSIDE_DOWN : SIGN_AS_IT_IS);
        break;
    case DEED_SAVE:
        put_middle(screen, x, y, shell_picture(PICTURE_PENCIL));
        break;
    case DEED_ENTER:
        touch_sign(screen, x, y, SIGN_DOOR, SIGN_AS_IT_IS);
        break;
    case DEED_GO:
        touch_sign(screen, x, y, SIGN_CLOCK, SIGN_AS_IT_IS);
        break;
    case DEED_LAND:
        put_pointer(screen, x, y, WAY_DOWN, true);
        break;
    default:
        put_hand(screen, x, y, look->hangs ? WAY_UP : WAY_DOWN);
        break;
    }
}

/* A button's window with what is on it; whatever is larger than the window ends at its frame. */
static void draw_button(ArtScreen *screen, TouchSpot spot, int x, TouchShape shape, const TouchLook *look)
{
    enum { FRAME = 3 };
    static ArtScreen inside;
    const ArtBox box = { (s16)x, TOUCH_ART_Y, shape.wide / TILE, shape.high / TILE };

    art_window(screen, &box, look->design);
    if (look->held) {
        lighten(screen, touch_spot_wide(spot), shape.high);
    }
    art_clear(&inside);
    draw_inside(&inside, spot, x + shape.wide / 2, TOUCH_ART_Y + shape.high / 2 + look->held, look);
    for (int row = TOUCH_ART_Y + FRAME; row < TOUCH_ART_Y + shape.high - FRAME; row++) {
        for (int column = x + FRAME; column < x + shape.wide - FRAME; column++) {
            if (inside.dots[row][column] != 0) {
                screen->dots[row][column] = inside.dots[row][column];
            }
        }
    }
}

void touch_art_spot(ArtScreen *screen, TouchSpot spot, const TouchLook *look)
{
    enum { CAPTION_OVER = 5 };          /* so many of its rows lie over the window */
    const TouchShape shape = touch_spot_shape(spot);
    int letters = (int)touch_word_letters(spot) * TILE;

    if (spot == SPOT_PROMPT) {
        draw_prompt(screen, look);
        return;
    }
    draw_button(screen, spot, TOUCH_ART_X + (touch_spot_wide(spot) - shape.wide) / 2, shape, look);
    if (shape.captioned) {
        draw_caption(screen, TOUCH_ART_X + (touch_spot_wide(spot) - letters) / 2,
                     TOUCH_ART_Y + shape.high - CAPTION_OVER, touch_spot_word(spot));
    }
}

/* ---- the stick ---- */

/* The ground of a window with its frame outside, which is taken off again, and the four arrows. */
void touch_art_stick(ArtScreen *screen, const TouchLook *look)
{
    enum { FROM_EDGE = 13, MIDDLE = TOUCH_STICK / 2, FAR = TOUCH_STICK - FROM_EDGE };
    static ArtScreen window;
    const ArtBox box = { TOUCH_ART_X - TILE, TOUCH_ART_Y - TILE, TOUCH_STICK / TILE + 2, TOUCH_STICK / TILE + 2 };
    const int x = TOUCH_ART_X, y = TOUCH_ART_Y;

    art_clear(&window);
    art_window(&window, &box, look->design);
    for (int row = y; row < y + TOUCH_STICK; row++) {
        memcpy(&screen->dots[row][x], &window.dots[row][x], TOUCH_STICK * sizeof(u32));
    }
    put_pointer(screen, x + MIDDLE, y + FROM_EDGE, WAY_UP, (look->ways & BUTTON_UP) != 0);
    put_pointer(screen, x + MIDDLE, y + FAR, WAY_DOWN, (look->ways & BUTTON_DOWN) != 0);
    put_pointer(screen, x + FROM_EDGE, y + MIDDLE, WAY_LEFT, (look->ways & BUTTON_LEFT) != 0);
    put_pointer(screen, x + FAR, y + MIDDLE, WAY_RIGHT, (look->ways & BUTTON_RIGHT) != 0);
}

/* A colour in the making, each part 0 to 1. */
typedef struct Light { float red, green, blue; } Light;

static Light light_of(u16 colour)
{
    return (Light){ (float)(colour & 31) / 31, (float)(colour >> 5 & 31) / 31, (float)(colour >> 10 & 31) / 31 };
}

/* So much of the way from one to the other, 0 to 1. */
static Light between(Light from, Light to, float way)
{
    way = way < 0 ? 0 : way > 1 ? 1 : way;
    return (Light){ from.red + (to.red - from.red) * way, from.green + (to.green - from.green) * way,
                    from.blue + (to.blue - from.blue) * way };
}

static u32 pixel_of(Light light, float cover)
{
    return (u32)lroundf(cover * 255) << 24 | (u32)lroundf(light.red * 255) << 16 | (u32)lroundf(light.green * 255) << 8
        | (u32)lroundf(light.blue * 255);
}

/* A design's lightest, its ground's and its darkest colour. The first is see-through. */
typedef struct Design { Light lightest, ground, darkest; } Design;

static Design find_design(const TouchLook *look)
{
    const u16 *colours = pause_window_colours[look->design % PAUSE_WINDOW_DESIGNS];
    unsigned lightest = 1, darkest = 1, ground = 5;     /* the ground's tiles have most of their dots in 4 to 6 */
    float most = -1, least = 4;

    for (unsigned n = 1; n < PAUSE_WINDOW_COLOURS; n++) {
        Light light = light_of(colours[n]);
        float sum = light.red + light.green + light.blue;

        lightest = sum > most ? n : lightest;
        most = fmaxf(sum, most);
        darkest = sum < least ? n : darkest;
        least = fminf(sum, least);
    }
    return (Design){ light_of(colours[lightest]), light_of(colours[ground]), light_of(colours[darkest]) };
}

/* A frame round `half` dots about the middle, by how far a place is inside the edge and how much it is turned to the
   light, which comes from the upper left: a dark line, a ridge that is light on that side, and a dark line again. */
enum { RIM = 5 };
static bool rim_at(const Design *design, float in, float turned, Light *light)
{
    const float line = 1.2f;
    float ridge = (in - line) / (RIM - 2 * line);

    if (in >= RIM) {
        return false;
    }
    *light = design->darkest;
    if (ridge > 0 && ridge < 1) {
        float lit = 0.55f + 0.45f * turned * (ridge < 0.5f ? 1.0f : -1.0f);

        *light = between(design->darkest, design->lightest, 0.25f + 0.75f * lit);
    }
    return true;
}

/* How much of a pixel lies inside the edge. */
static float cover_at(float in, int dot)
{
    float cover = in * (float)dot + 0.5f;

    return cover < 0 ? 0 : cover > 1 ? 1 : cover;
}

void touch_art_round(u32 *pixels, int row, const TouchLook *look)
{
    const Design design = find_design(look);
    const float half = (float)TOUCH_STICK / 2;
    int side = TOUCH_STICK * look->dot;

    for (int y = 0; y < side; y++) {
        for (int x = 0; x < side; x++) {
            float across = ((float)x + 0.5f) / (float)look->dot - half;
            float down = ((float)y + 0.5f) / (float)look->dot - half;
            float far = hypotf(across, down), in = half - far, cover = cover_at(in, look->dot);
            Light light;

            if (cover <= 0) {
                pixels[y * row + x] = 0;
            } else if (rim_at(&design, in, -(across + down) / (far * (float)M_SQRT2), &light)) {
                pixels[y * row + x] = pixel_of(light, cover);
            }
        }
    }
}

/* A ball in the ground's colour, lit from the upper left. */
void touch_art_knob(u32 *pixels, int row, const TouchLook *look)
{
    const Design design = find_design(look);
    const Light white = { 1, 1, 1 }, black = { 0, 0, 0 };
    const float half = (float)TOUCH_KNOB / 2, aside = 0.3f * half;
    int side = TOUCH_KNOB * look->dot;

    for (int y = 0; y < side; y++) {
        for (int x = 0; x < side; x++) {
            float across = ((float)x + 0.5f) / (float)look->dot - half;
            float down = ((float)y + 0.5f) / (float)look->dot - half;
            float far = hypotf(across, down), in = half - far, cover = cover_at(in, look->dot);
            float from_light = hypotf(across + aside, down + aside) / half;
            Light light;

            if (cover <= 0) {
                pixels[y * row + x] = 0;
                continue;
            }
            if (!rim_at(&design, in, -(across + down) / (far * (float)M_SQRT2), &light)) {
                light = between(design.ground, white, 0.75f - 0.8f * from_light + (look->held ? 0.15f : 0));
                light = between(light, black, 0.5f * (from_light - 0.95f));
            }
            pixels[y * row + x] = pixel_of(light, cover);
        }
    }
}

/* ---- what moves ---- */

u8 touch_art_beat(TouchSpot spot, bool held, u32 clock)
{
    switch (spot) {
    case SPOT_HAND:
    case SPOT_NEXT:
        return (u8)(clock / 8 % 4);
    case SPOT_PROMPT:
        return (u8)(clock / 16 % 2);
    case SPOT_DASH:
    case SPOT_RUN:
        return held ? (u8)(clock / 5 % 4) : 0;
    case SPOT_BOOST:
        return held ? (u8)(clock / 4 % 2) : 0;
    case SPOT_DANCE_1:
    case SPOT_DANCE_2:
    case SPOT_DANCE_3:
    case SPOT_DANCE_4:
    case SPOT_DANCE_5:
        return held ? 1 : 0;
    default:
        return 0;
    }
}
