/* touch.c: which controls the fingers hold, and where the controls are (touch.h). */
#include <math.h>
#include <string.h>

#include "input/touch.h"
#include "input/typing.h"
#include "system/settings.h"
#include "video/picture.h"
#include "video/view.h"

enum { FINGERS = COUNT(((nshvc_input *)0)->touch) };

/* What a finger is on. It keeps to that wherever it goes. */
typedef enum FingerOn { ON_NOTHING, ON_PAUSE, ON_STICK, ON_SPOT, ON_PICTURE, ON_TARGETS } FingerOn;
typedef struct Finger {
    int32_t id;
    FingerOn on;
    TouchSpot spot;                     /* ON_SPOT; and SPOT_NEXT ON_PICTURE */
    u16 age;                            /* updates that it has been there */
    Buttons holds;
} Finger;

/* A tap on a button, kept in mind until the game has answered it or the time is up. */
typedef struct Asked {
    TouchSpot spot;
    u8 left;                            /* updates; 0: nothing is asked */
} Asked;

static Finger fingers[FINGERS];
static unsigned finger_count;
static bool shows, was_read;
static bool tapped;
static float tap_x, tap_y;
static TouchPoint point;                /* in a menu or a battle */
static int32_t point_finger;            /* whose it is */
static bool point_new;                  /* it has just come down */
static int point_from;                  /* on this line of the picture */
static TouchChoice choice = { .on = NO_TARGET, .taken = NO_TARGET };
static u8 choice_left;                  /* updates for which the last one taken still counts */
static TouchGame doing;                 /* what the controls go by now */
static u8 passing;                      /* updates that something else has gone on which may pass */
static TouchStick stick;
static bool dashes;                     /* switched on by a tap */
static Asked asked;
static s32 screen_wide, screen_high;    /* pixels, as the fingers were read last; 0: they have not been */

/* ---- where they are ---- */

/* In dots. All together they need so much room: the stick at one side and two buttons at the other, and three
   buttons one over the other. */
enum {
    EDGE = 6, GAP = 6, CAPTION_BELOW = 4,
    LARGE = 48, USUAL = 40, FLAT = 32, PAUSE = 24,
    ALL_WIDE = 2 * EDGE + TOUCH_STICK + USUAL + LARGE + 3 * GAP,
    ALL_HIGH = 2 * EDGE + 2 * (LARGE + CAPTION_BELOW) + USUAL + CAPTION_BELOW + 2 * GAP
};
/* A dot is as large as the picture's own where the game fills the screen's shorter side, but no more than so many of
   the system's points: on a tablet the thumbs still reach everything. */
#define DOT_MOST 2.3f

static int smaller(int a, int b)
{
    return a < b ? a : b;
}

/* The part of the screen they have, and the pixels of a dot. */
typedef struct Room { int left, top, right, bottom, dot; } Room;

static Room find_room(void)
{
    nshvc_display window = nshvc_display_info();
    Room room = {
        .left = (int)window.safe_left, .top = (int)window.safe_top,
        .right = window.width - (int)window.safe_right, .bottom = window.height - (int)window.safe_bottom
    };
    int wide = room.right - room.left, high = room.bottom - room.top;
    int most = (int)(DOT_MOST * (window.scale > 0 ? window.scale : 1));

    room.dot = smaller(smaller(wide / ALL_WIDE, high / ALL_HIGH), most > 1 ? most : 1);
    room.dot = smaller(room.dot, smaller(window.width, window.height) / SCREEN_LINES);
    if (room.dot < 0) {
        room.dot = 0;
    }
    return room;
}

/* ---- where the buttons and the stick are ---- */

/* What the button under the right thumb does now. */
static const char *deed_word(void)
{
    static const char *const words[TOUCH_DEEDS] = {
        [DEED_TALK] = "Talk", [DEED_LOOK] = "Look",
        [DEED_OPEN] = "Open",
        [DEED_SAVE] = "Save", [DEED_ENTER] = "Enter",
        [DEED_BOARD_EPOCH] = "Board",
        [DEED_BOARD_DACTYLS] = "Fly", [DEED_LAND] = "Land",
        [DEED_GO] = "Go"
    };

    return words[doing.deed];
}

const char *touch_spot_word(TouchSpot spot)
{
    static const char *const words[TOUCH_SPOTS] = {
        [SPOT_MENU] = "Menu", [SPOT_PARTY] = "Party",
        [SPOT_TIME] = "Time",
        [SPOT_MAP] = "Map", [SPOT_DASH] = "Run",
        [SPOT_MOVE] = "Move",
        [SPOT_STOP] = "Stop", [SPOT_DRINK] = "Drink",
        /* The leader is shown in the figure; a longer word is wider than the button. */
        [SPOT_DANCE_1] = "1", [SPOT_DANCE_2] = "2",
        [SPOT_DANCE_3] = "3", [SPOT_DANCE_4] = "4",
        [SPOT_DANCE_5] = "5",
        [SPOT_LEFT_ARM] = "Left", [SPOT_RIGHT_ARM] = "Right",
        [SPOT_LAUGH] = "Laugh", [SPOT_STARTLE] = "Gasp",
        [SPOT_CODE] = "Code", [SPOT_LEAVE] = "Close",
        [SPOT_DELETE] = "Delete", [SPOT_RESET] = "Reset",
        [SPOT_LESS_TEN] = "-10", [SPOT_MORE_TEN] = "+10",
        [SPOT_RUN] = "Run", [SPOT_BOOST] = "Boost"
    };

    return spot == SPOT_HAND ? deed_word() : words[spot];
}

static bool is_letter(TouchSpot spot)
{
    return spot >= SPOT_LETTER_A && spot <= SPOT_LETTER_Y;
}

/* What is done again and again has the largest. */
TouchShape touch_spot_shape(TouchSpot spot)
{
    if (is_letter(spot)) {
        return (TouchShape){ USUAL, USUAL, false };
    }
    switch (spot) {
    case SPOT_HAND:
    case SPOT_MENU:
    case SPOT_STOP:
    case SPOT_DRINK:
    case SPOT_BOOST:
        return (TouchShape){ LARGE, LARGE, true };
    case SPOT_PAUSE:
        return (TouchShape){ PAUSE, PAUSE, false };
    case SPOT_PROMPT:
        return (TouchShape){ TOUCH_PROMPT, TOUCH_PROMPT, false };
    case SPOT_NEXT:
        return (TouchShape){ USUAL, USUAL, false };
    case SPOT_BACK:
    case SPOT_DONE:
    case SPOT_ERASE:
    case SPOT_TYPE:
    case SPOT_LESS:
    case SPOT_MORE:
    case SPOT_LESS_TEN:
    case SPOT_MORE_TEN:
    case SPOT_PAGE_UP:
    case SPOT_PAGE_DOWN:
    case SPOT_BEFORE:
    case SPOT_AFTER:
    case SPOT_TURN_LEFT:
    case SPOT_TURN_RIGHT:
    case SPOT_NEARER:
    case SPOT_FARTHER:
        return (TouchShape){ USUAL, FLAT, false };
    case SPOT_LEAVE:
    case SPOT_DELETE:
    case SPOT_RESET:
        return (TouchShape){ USUAL, FLAT, true };
    default:
        return (TouchShape){ USUAL, USUAL, true };
    }
}

int touch_spot_wide(TouchSpot spot)
{
    enum { LETTER = 8, OUTLINE = 1 };
    TouchShape shape = touch_spot_shape(spot);
    int word = shape.captioned ? (int)touch_word_letters(spot) * LETTER + 2 * OUTLINE : 0;

    return word > shape.wide ? word : shape.wide;
}

int touch_spot_high(TouchSpot spot)
{
    TouchShape shape = touch_spot_shape(spot);

    return shape.high + (shape.captioned ? CAPTION_BELOW : 0);
}

unsigned touch_word_letters(TouchSpot spot)
{
    const char *word = touch_spot_word(spot);

    return word != NULL ? (unsigned)strlen(word) : 0;
}

/* How far a word hangs out over each side of its window. */
static int word_beyond(const Room *room, TouchSpot spot)
{
    return (touch_spot_wide(spot) - touch_spot_shape(spot).wide) / 2 * room->dot;
}

/* A button by its window's lower right corner, and by its lower left one: the windows stand in line, whatever is
   written on them. */
static TouchPlace place_by_right(const Room *room, TouchSpot spot, int right, int bottom)
{
    int wide = touch_spot_wide(spot) * room->dot, high = touch_spot_high(spot) * room->dot;

    return (TouchPlace){ right + word_beyond(room, spot) - wide, bottom - high, wide, high };
}

static TouchPlace place_by_left(const Room *room, TouchSpot spot, int left, int bottom)
{
    TouchPlace place = place_by_right(room, spot, 0, bottom);

    place.x = left - word_beyond(room, spot);
    return place;
}

/* Over another one, ending at the right where that does, and beside it at the left, standing as low. */
static TouchPlace place_over(const Room *room, TouchSpot spot, const TouchPlace places[TOUCH_SPOTS], TouchSpot other)
{
    int right = places[other].x + places[other].wide - word_beyond(room, other);

    return place_by_right(room, spot, right, places[other].y - GAP * room->dot);
}

static TouchPlace place_beside(const Room *room, TouchSpot spot, const TouchPlace places[TOUCH_SPOTS], TouchSpot other)
{
    int left = places[other].x + word_beyond(room, other);

    return place_by_right(room, spot, left - GAP * room->dot, places[other].y + places[other].high);
}

/* The pixel where one of the game's columns or lines begins on the screen. The picture is as wide as that. */
static int column_at(int column)
{
    return (column + view.margin) * nshvc_display_info().width / (SCREEN_WIDTH + 2 * view.margin);
}

static int line_at(int line)
{
    return view.top + (line + picture_rows_above()) * view.high / (SCREEN_LINES + 2 * view.margin_rows);
}

/* A prompt stands on the picture, over what it is for, but stays inside what the screen leaves free. */
static TouchPlace prompt_place(const Room *room)
{
    int dot = room->dot, side = TOUCH_PROMPT * dot;
    int x = column_at(doing.prompt.x) - side / 2, y = line_at(doing.prompt.y) - (doing.prompt.hangs ? 0 : side);
    int left = room->left + EDGE * dot, right = room->right - EDGE * dot - side;
    int top = room->top + EDGE * dot, bottom = room->bottom - EDGE * dot - side;

    return (TouchPlace){ x < left ? left : smaller(x, right), y < top ? top : smaller(y, bottom), side, side };
}

/* The picture leaves a button's room beside its middle, where the windows are. */
static bool is_beside_windows(const Room *room)
{
    return column_at(0) >= room->left + (EDGE + USUAL) * room->dot;
}

/* Where the lowest buttons stand: at the foot of the screen, or, where a window would lie under them because the
   picture leaves too little beside it, at the foot of what the windows leave free. */
static int foot(const Room *room)
{
    int bottom = room->bottom - EDGE * room->dot;
    bool beside = is_beside_windows(room) && doing.layout != TOUCH_RACE;    /* the stick is wider than such a side */

    if (doing.free_to <= doing.free_from || beside) {
        return bottom;
    }
    return smaller(bottom, line_at(doing.free_to) - EDGE / 2 * room->dot);
}

/* A menu fills the middle of the picture, and the buttons are beside it: what leads back and makes less at the left,
   what goes on and makes more at the right, each always as high as its counterpart. */
static void place_menu_spots(const Room *room, TouchPlace places[TOUCH_SPOTS])
{
    static const struct { TouchSpot spot; bool at_left; u8 step; } steps[] = {
        { SPOT_BACK, true, 0 }, { SPOT_ERASE, true, 0 }, { SPOT_LESS, true, 1 }, { SPOT_BEFORE, true, 1 },
        { SPOT_RESET, true, 1 }, { SPOT_LESS_TEN, true, 2 },
        { SPOT_DONE, false, 0 }, { SPOT_DELETE, false, 0 }, { SPOT_NEXT, false, 0 }, { SPOT_MORE, false, 1 },
        { SPOT_AFTER, false, 1 }, { SPOT_TYPE, false, 1 }, { SPOT_PAGE_DOWN, false, 1 }, { SPOT_MORE_TEN, false, 2 },
        { SPOT_PAGE_UP, false, 2 }, { SPOT_LEAVE, false, 3 }
    };
    int dot = room->dot, left = room->left + EDGE * dot, right = room->right - EDGE * dot;
    int bottom = foot(room), step = (FLAT + GAP) * dot;

    for (size_t i = 0; i < COUNT(steps); i++) {
        TouchSpot spot = steps[i].spot;
        int stands = bottom - steps[i].step * step;

        places[spot] = steps[i].at_left ? place_by_left(room, spot, left, stands)
                                        : place_by_right(room, spot, right, stands);
    }
}

/* A battle: what leads back is at the left, under the one that is held to run, and what goes on at the right, with
   the pages of a list and the windows' other place over it. */
static void place_battle_spots(const Room *room, TouchPlace places[TOUCH_SPOTS])
{
    int dot = room->dot, left = room->left + EDGE * dot, right = room->right - EDGE * dot, bottom = foot(room);

    places[SPOT_BACK] = place_by_left(room, SPOT_BACK, left, bottom);
    places[SPOT_RUN] = place_by_left(room, SPOT_RUN, left, places[SPOT_BACK].y - GAP * dot);
    places[SPOT_NEXT] = place_by_right(room, SPOT_NEXT, right, bottom);
    places[SPOT_DONE] = place_by_right(room, SPOT_DONE, right, bottom);
    places[SPOT_PAGE_DOWN] = place_over(room, SPOT_PAGE_DOWN, places, SPOT_DONE);
    places[SPOT_PAGE_UP] = place_over(room, SPOT_PAGE_UP, places, SPOT_PAGE_DOWN);
    places[SPOT_MOVE] = place_over(room, SPOT_MOVE, places, SPOT_NEXT);
    if (doing.spots & SPOT_BIT(SPOT_PAGE_DOWN)) {
        /* Beside the windows there is a column of them, and in the free ground no room for so many in one. */
        places[SPOT_MOVE] = is_beside_windows(room) ? place_over(room, SPOT_MOVE, places, SPOT_PAGE_UP)
                                                    : place_beside(room, SPOT_MOVE, places, SPOT_DONE);
    }
}

/* The boost is under the right thumb, and the view over it. */
static void place_race_spots(const Room *room, TouchPlace places[TOUCH_SPOTS])
{
    int right = room->right - EDGE * room->dot, bottom = foot(room);

    places[SPOT_BOOST] = place_by_right(room, SPOT_BOOST, right, bottom);
    places[SPOT_TURN_RIGHT] = place_over(room, SPOT_TURN_RIGHT, places, SPOT_BOOST);
    places[SPOT_TURN_LEFT] = place_beside(room, SPOT_TURN_LEFT, places, SPOT_TURN_RIGHT);
    places[SPOT_NEARER] = place_over(room, SPOT_NEARER, places, SPOT_TURN_RIGHT);
    places[SPOT_FARTHER] = place_beside(room, SPOT_FARTHER, places, SPOT_NEARER);
}

/* The pause's button has the upper left corner, or, where a battle's windows reach so far, that of the ground they
   leave free. */
static TouchPlace pause_place(const Room *room)
{
    int edge = EDGE * room->dot, side = PAUSE * room->dot, top = room->top + edge;
    int from = line_at(doing.free_from) + edge;

    if (doing.layout == TOUCH_BATTLE && !is_beside_windows(room) && from > top) {
        top = from;
    }
    return (TouchPlace){ room->left + edge, top, side, side };
}

/* What a script asks for: one alone has the corner under the thumb. Of several those that belong together stand
   together, as two arms do; where the party goes about meanwhile they are in one row above its own buttons. */
static void place_asked_spots(const Room *room, TouchPlace places[TOUCH_SPOTS])
{
    enum { ROW_MOST = 6, EACH_WIDE = USUAL + GAP, EACH_HIGH = USUAL + CAPTION_BELOW + GAP, FEW = 4 };
    static const TouchSpot alone[] = { SPOT_STOP, SPOT_DRINK };
    static const TouchSpot several[] = {
        SPOT_DANCE_1, SPOT_DANCE_2, SPOT_DANCE_3, SPOT_DANCE_4, SPOT_DANCE_5, SPOT_LEFT_ARM, SPOT_RIGHT_ARM,
        SPOT_LAUGH, SPOT_STARTLE, SPOT_LETTER_A, SPOT_LETTER_B, SPOT_LETTER_L, SPOT_LETTER_R, SPOT_LETTER_X,
        SPOT_LETTER_Y, SPOT_CODE
    };
    int dot = room->dot, right = room->right - EDGE * dot, bottom = foot(room), count = 0, across, n = 0;

    for (size_t i = 0; i < COUNT(alone); i++) {
        places[alone[i]] = place_by_right(room, alone[i], right, bottom);
    }
    for (size_t i = 0; i < COUNT(several); i++) {
        count += (doing.spots & SPOT_BIT(several[i])) != 0;
    }
    if (doing.layout == TOUCH_WALK) {
        across = ROW_MOST;
        bottom = places[SPOT_MENU].y - GAP * dot;
    } else {
        across = count > FEW ? ROW_MOST / 2 : FEW / 2;
        if (doing.spots & SPOT_BIT(SPOT_STOP)) {
            bottom = places[SPOT_STOP].y - GAP * dot;
        }
    }
    across = count < across ? count : across;
    for (size_t i = 0; i < COUNT(several); i++) {
        if (doing.spots & SPOT_BIT(several[i])) {
            int from_right = across - 1 - n % across, rows_below = (count - 1) / across - n / across;

            places[several[i]] = place_by_right(room, several[i], right - from_right * EACH_WIDE * dot,
                                                bottom - rows_below * EACH_HIGH * dot);
            n++;
        }
    }
}

/* Going about: what can be done there is in the corner under the thumb, and running beside it. The menu stands above
   it, always in the same place, and beside that who goes along, or the time. The map is in the upper right corner,
   the pause's button in the upper left one, whatever the game is doing. */
static void place_spots(const Room *room, TouchPlace places[TOUCH_SPOTS])
{
    int dot = room->dot, right = room->right - EDGE * dot, bottom = room->bottom - EDGE * dot;
    u64 there = doing.spots | SPOT_BIT(SPOT_PAUSE);

    places[SPOT_HAND] = place_by_right(room, SPOT_HAND, right, bottom);
    places[SPOT_MENU] = place_over(room, SPOT_MENU, places, SPOT_HAND);
    places[SPOT_DASH] = place_beside(room, SPOT_DASH, places, SPOT_HAND);
    places[SPOT_PARTY] = place_beside(room, SPOT_PARTY, places, SPOT_MENU);
    places[SPOT_TIME] = place_beside(room, SPOT_TIME, places, SPOT_MENU);
    places[SPOT_MAP] = place_by_right(room, SPOT_MAP, right, room->top + (EDGE + touch_spot_high(SPOT_MAP)) * dot);
    places[SPOT_PAUSE] = pause_place(room);
    places[SPOT_PROMPT] = prompt_place(room);
    place_race_spots(room, places);
    if (doing.layout == TOUCH_BATTLE) {
        place_menu_spots(room, places);
        place_battle_spots(room, places);
    } else {
        place_menu_spots(room, places);
        places[SPOT_NEXT] = place_by_right(room, SPOT_NEXT, right, foot(room));
        places[SPOT_MOVE] = doing.layout == TOUCH_MENU
            ? place_by_left(room, SPOT_MOVE, room->left + EDGE * dot, places[SPOT_BACK].y - GAP * dot)
            : place_over(room, SPOT_MOVE, places, SPOT_NEXT);
    }
    place_asked_spots(room, places);
    if (there & (SPOT_BIT(SPOT_STOP) | SPOT_BIT(SPOT_DRINK))) {
        there &= ~SPOT_BIT(SPOT_HAND);  /* it has that one's place, and does the same */
    }
    for (unsigned spot = 0; spot < TOUCH_SPOTS; spot++) {
        if (!(there >> spot & 1)) {
            places[spot] = (TouchPlace){ 0 };
        }
    }
}

static bool has_stick(void)
{
    return doing.layout == TOUCH_WALK || doing.layout == TOUCH_RACE;
}

/* While no thumb is on it, it waits at the lower left. */
static TouchStick stick_at_rest(const Room *room)
{
    float x = (float)(room->left + (EDGE + TOUCH_STICK / 2) * room->dot);
    float y = (float)(foot(room) - TOUCH_STICK / 2 * room->dot);

    return (TouchStick){ .x = x, .y = y, .knob_x = x, .knob_y = y };
}

int touch_spot_places(TouchPlace places[TOUCH_SPOTS], TouchStick *shown)
{
    Room room = find_room();

    if (room.dot == 0) {
        return 0;
    }
    place_spots(&room, places);
    *shown = stick.held ? stick : stick_at_rest(&room);
    shown->there = has_stick();
    return room.dot;
}

int touch_column_beside_stick(void)
{
    enum { APART = 4 };
    Room room = find_room();
    int right = room.left + (EDGE + TOUCH_STICK) * room.dot, wide = nshvc_display_info().width;

    return wide <= 0 ? 0 : right * (SCREEN_WIDTH + 2 * view.margin) / wide - view.margin + APART;
}

/* ---- the stick ---- */

enum { STICK_REACH = (TOUCH_STICK - TOUCH_KNOB) / 2 };  /* dots: the ball stays inside the window */

static void move_stick(const Room *room, float x, float y)
{
    float reach = (float)(STICK_REACH * room->dot);
    float across = x - stick.x, down = y - stick.y, far = hypotf(across, down);

    if (far > reach) {
        stick.x += across * (far - reach) / far;
        stick.y += down * (far - reach) / far;
    }
    stick.knob_x = x;
    stick.knob_y = y;
}

enum { STICK_BEGINS = 9, STICK_ENDS = 6 };      /* dots from the middle */

/* One of so many ways, a full turn shared among them alike. The present one reaches a little over its own share, and
   the stick a little nearer to the middle while it points somewhere, so that a thumb that trembles does not turn the
   party about. */
static Buttons stick_points(const Room *room)
{
    static const Buttons ways[] = {
        BUTTON_RIGHT, BUTTON_RIGHT | BUTTON_DOWN, BUTTON_DOWN, BUTTON_DOWN | BUTTON_LEFT,
        BUTTON_LEFT, BUTTON_LEFT | BUTTON_UP, BUTTON_UP, BUTTON_UP | BUTTON_RIGHT
    };
    const float turn = 2 * (float)M_PI, kept = 0.14f;   /* of a turn's angle in radians: 8 degrees */
    bool eight = doing.eight_ways || doing.layout == TOUCH_RACE;
    unsigned count = eight ? 8 : 4, apart = eight ? 1 : 2, nearest;
    float across = stick.knob_x - stick.x, down = stick.knob_y - stick.y, share = turn / (float)count, angle;

    if (hypotf(across, down) < (float)((stick.ways == 0 ? STICK_BEGINS : STICK_ENDS) * room->dot)) {
        return 0;
    }
    angle = atan2f(down, across);
    for (unsigned way = 0; way < count && stick.ways != 0; way++) {
        float away = remainderf(angle - (float)way * share, turn);

        if (ways[way * apart] == stick.ways && fabsf(away) < share / 2 + kept) {
            return stick.ways;
        }
    }
    nearest = (unsigned)(lroundf(angle / share) + (long)count) % count;
    return ways[nearest * apart];
}

/* ---- the buttons ---- */

/* updates: a moment is more than a step on a world's tile takes, and the dial's needle can turn for that long */
enum { MOMENT = 40, SHORTLY = 10, JUST = 4, DIAL_TURNS = 150 };

/* The pad's buttons that each stands for, as the game is delivered; how long a tap of it is kept in mind; whether
   the party stops for it; and whether it does its work for as long as a finger is on it. */
static const struct { Buttons holds; u8 lasts; bool stops, as_long; } spot_works[TOUCH_SPOTS] = {
    [SPOT_HAND] = { BUTTON_A, SHORTLY, false, true }, [SPOT_PROMPT] = { BUTTON_A, SHORTLY, false, true },
    [SPOT_MENU] = { BUTTON_X, MOMENT, true, false }, [SPOT_PARTY] = { BUTTON_Y, MOMENT, true, false },
    [SPOT_TIME] = { BUTTON_Y, MOMENT, true, false }, [SPOT_MAP] = { BUTTON_SELECT, MOMENT, true, false },
    [SPOT_DASH] = { BUTTON_B, 0, false, true },
    [SPOT_NEXT] = { BUTTON_A, JUST, false, true }, [SPOT_MOVE] = { BUTTON_Y, JUST, false, false },
    [SPOT_STOP] = { BUTTON_A, JUST, false, true }, [SPOT_DRINK] = { BUTTON_A, 0, false, true },
    [SPOT_DANCE_1] = { BUTTON_X, SHORTLY, false, false }, [SPOT_DANCE_2] = { BUTTON_Y, SHORTLY, false, false },
    [SPOT_DANCE_3] = { BUTTON_L, SHORTLY, false, false }, [SPOT_DANCE_4] = { BUTTON_R, SHORTLY, false, false },
    [SPOT_DANCE_5] = { BUTTON_B, SHORTLY, false, false },
    [SPOT_LEFT_ARM] = { BUTTON_L, JUST, false, true }, [SPOT_RIGHT_ARM] = { BUTTON_R, JUST, false, true },
    [SPOT_LAUGH] = { BUTTON_Y, JUST, false, true }, [SPOT_STARTLE] = { BUTTON_A, JUST, false, true },
    [SPOT_LETTER_A] = { BUTTON_A, JUST, false, true }, [SPOT_LETTER_B] = { BUTTON_B, JUST, false, true },
    [SPOT_LETTER_L] = { BUTTON_L, JUST, false, true }, [SPOT_LETTER_R] = { BUTTON_R, JUST, false, true },
    [SPOT_LETTER_X] = { BUTTON_X, JUST, false, true }, [SPOT_LETTER_Y] = { BUTTON_Y, JUST, false, true },
    [SPOT_CODE] = { BUTTON_L | BUTTON_R | BUTTON_A, SHORTLY, false, true },
    [SPOT_BACK] = { BUTTON_B, JUST, false, true }, [SPOT_DONE] = { BUTTON_START, JUST, false, true },
    [SPOT_ERASE] = { BUTTON_B, JUST, false, true }, [SPOT_DELETE] = { BUTTON_L | BUTTON_R, JUST, false, true },
    [SPOT_RESET] = { BUTTON_START, JUST, false, true },
    [SPOT_LEAVE] = { BUTTON_B | BUTTON_START, JUST, false, true },
    [SPOT_LESS] = { BUTTON_LEFT, 0, false, true }, [SPOT_MORE] = { BUTTON_RIGHT, 0, false, true },
    [SPOT_LESS_TEN] = { BUTTON_DOWN, 0, false, true }, [SPOT_MORE_TEN] = { BUTTON_UP, 0, false, true },
    [SPOT_PAGE_UP] = { BUTTON_R, 0, false, true }, [SPOT_PAGE_DOWN] = { BUTTON_L, 0, false, true },
    [SPOT_BEFORE] = { BUTTON_L, 0, false, true }, [SPOT_AFTER] = { BUTTON_R, 0, false, true },
    [SPOT_RUN] = { BUTTON_L | BUTTON_R, 0, false, true },
    [SPOT_BOOST] = { BUTTON_B, SHORTLY, false, true },
    [SPOT_TURN_LEFT] = { BUTTON_L, 0, false, true }, [SPOT_TURN_RIGHT] = { BUTTON_R, 0, false, true },
    [SPOT_NEARER] = { BUTTON_A, 0, false, true }, [SPOT_FARTHER] = { BUTTON_X, 0, false, true }
};

static Buttons spot_buttons(TouchSpot spot)
{
    return spot == SPOT_DONE && doing.done_confirms ? BUTTON_A : spot_works[spot].holds;
}

static bool is_there(TouchSpot spot)
{
    return (doing.spots >> spot & 1) != 0;
}

/* What a finger on a button holds. One that has gone meanwhile does nothing any more; but scripts look for a button
   that is down, so where the party goes about the hand's is as long as it is. Running is only where it is offered: a
   finger may stay on it from one map to a world or to a scene. */
static Buttons spot_holds(TouchSpot spot)
{
    bool lasting = doing.layout == TOUCH_WALK && (spot == SPOT_HAND || spot == SPOT_PROMPT);

    if (!spot_works[spot].as_long || (!is_there(spot) && !lasting)) {
        return 0;
    }
    return spot_buttons(spot);
}

static void ask(TouchSpot spot)
{
    if (spot_works[spot].lasts != 0) {
        /* The needle of the dial answers nothing while it turns. */
        asked = (Asked){ .spot = spot, .left = doing.layout == TOUCH_DIAL ? DIAL_TURNS : spot_works[spot].lasts };
    }
}

/* What the asked button holds in this update. Where only a new press counts it is let go and pressed again, a few
   updates each, until it is answered. */
static Buttons asked_holds(void)
{
    enum { PRESS = 4 };

    if (asked.left == 0) {
        return 0;
    }
    if (doing.new_presses_only && spot_works[asked.spot].stops && (MOMENT - asked.left) / PRESS % 2 != 0) {
        return 0;
    }
    return spot_buttons(asked.spot);
}

bool touch_spot_held(TouchSpot spot)
{
    if (spot == SPOT_PROMPT) {
        return true;                    /* it is there to be read, so nothing is seen through it */
    }
    if ((asked.left != 0 && asked.spot == spot) || (spot == SPOT_DASH && dashes)) {
        return true;
    }
    for (unsigned i = 0; i < finger_count; i++) {
        bool shows_it = fingers[i].on == ON_SPOT || (fingers[i].on == ON_PICTURE && spot == SPOT_NEXT);

        if (shows_it && fingers[i].spot == spot) {
            return true;
        }
    }
    return false;
}

/* ---- what the game is doing ---- */

static void forget_asked(void)
{
    asked = (Asked){ 0 };
}

static void give_point_up(void)
{
    point.held = false;
    point.given_up = true;
    choice.on = NO_TARGET;
    choice.taken = NO_TARGET;
}

/* What a finger is on belongs to the controls that were there; only the thumbs stay on the stick and on Run, for
   when the party can go about again. */
static void change_layout(TouchGame now)
{
    doing = now;
    forget_asked();
    give_point_up();
    for (unsigned i = 0; i < finger_count; i++) {
        bool runs = fingers[i].on == ON_SPOT && fingers[i].spot == SPOT_DASH;

        if (fingers[i].on != ON_STICK && !runs) {
            fingers[i].on = ON_NOTHING;
        }
        fingers[i].holds = 0;
    }
}

static void follow_game(void)
{
    enum { PASSES = 24 };               /* updates */
    TouchGame now = touch_game();

    now.spots &= ~SPOT_BIT(SPOT_PROMPT);
    if (now.deed == DEED_NONE) {
        now.spots &= ~SPOT_BIT(SPOT_HAND);
    } else if (now.prompt_shown) {
        now.spots |= SPOT_BIT(SPOT_PROMPT);
    }
    if (now.layout == doing.layout) {
        if (now.target_count != doing.target_count) {
            give_point_up();
        }
        doing = now;
        passing = 0;
    } else if (now.may_pass && passing < PASSES) {
        passing++;
        doing.spots &= ~(SPOT_BIT(SPOT_PROMPT) | SPOT_BIT(SPOT_NEXT));      /* what they were for is being done */
        doing.target_count = 0;
    } else {
        change_layout(now);
        passing = 0;
    }
    if (asked.left != 0) {
        asked.left--;
    }
    if (choice_left != 0 && --choice_left == 0) {
        choice.taken = NO_TARGET;
    }
}

const TouchGame *touch_doing(void)
{
    return &doing;
}

/* The game's dot under a place on the screen. */
static void find_dot(float x, float y, int *column, int *line)
{
    nshvc_display window = nshvc_display_info();
    float columns = (float)(SCREEN_WIDTH + 2 * view.margin), lines = (float)(SCREEN_LINES + 2 * view.margin_rows);

    *column = (int)floorf(x / (float)window.width * columns) - view.margin;
    *line = (int)floorf((y - (float)view.top) / (float)view.high * lines) - picture_rows_above();
}

/* ---- what the fingers hold ---- */

/* The button that a place is on or right beside; TOUCH_SPOTS: none. */
static TouchSpot spot_at(const Room *room, float x, float y)
{
    TouchPlace places[TOUCH_SPOTS];
    float beside = (float)(GAP / 2 * room->dot);

    place_spots(room, places);
    for (unsigned spot = 0; spot < TOUCH_SPOTS; spot++) {
        const TouchPlace *place = &places[spot];

        if (place->wide != 0 && x >= (float)place->x - beside && x < (float)(place->x + place->wide) + beside
            && y >= (float)place->y - beside && y < (float)(place->y + place->high) + beside) {
            return (TouchSpot)spot;
        }
    }
    return TOUCH_SPOTS;
}

/* The left thumb's part of the screen, under the pause's button. */
static bool on_stick_side(const Room *room, float x, float y)
{
    const float share = 0.45f;

    return x < (float)room->left + share * (float)(room->right - room->left)
        && y >= (float)(room->top + (EDGE + PAUSE) * room->dot);
}

static bool touches_picture_itself(void)
{
    return doing.layout == TOUCH_MENU || doing.layout == TOUCH_BATTLE;
}

/* A script waits for one of its own controls, so what lies beside them is nothing. */
static bool script_asks(void)
{
    const u64 all = SPOT_BIT(SPOT_CODE + 1) - SPOT_BIT(SPOT_STOP);

    return (doing.spots & all) != 0;
}

/* The target that a place is on or beside, by the nearest middle of those within reach. */
static s8 target_at(float x, float y)
{
    enum { REACH = 6 };                 /* dots outside */
    int column, line, best = 0;
    s8 found = NO_TARGET;

    find_dot(x, y, &column, &line);
    for (unsigned n = 0; n < doing.target_count && n < TOUCH_TARGETS; n++) {
        const TouchTarget *target = &doing.targets[n];
        int across = 2 * column + 1 - (2 * target->x + target->wide);
        int down = 2 * line + 1 - (2 * target->y + target->high);
        int far = across * across + down * down;
        bool within = column >= target->x - REACH && column < target->x + target->wide + REACH
            && line >= target->y - REACH && line < target->y + target->high + REACH;

        if (within && (found == NO_TARGET || far < best)) {
            found = (s8)n;
            best = far;
        }
    }
    return found;
}

static Finger came_down(const Room *room, int32_t id, float x, float y)
{
    Finger finger = { .id = id, .on = ON_NOTHING };
    TouchSpot spot = spot_at(room, x, y);

    if (spot == SPOT_PAUSE) {
        finger.on = ON_PAUSE;
    } else if (spot != TOUCH_SPOTS && !(spot == SPOT_NEXT && doing.layout == TOUCH_TALK)) {
        finger.on = ON_SPOT;
        finger.spot = spot;
        ask(spot);
        if (spot == SPOT_TYPE) {
            typing_switch_keyboard();
        }
    } else if (touches_picture_itself()) {
        finger.on = ON_PICTURE;
        finger.spot = TOUCH_SPOTS;
        point = (TouchPoint){ .number = (u8)(point.number + 1), .held = true };
        point_finger = id;
        point_new = true;
    } else if (doing.target_count != 0) {
        finger.on = ON_TARGETS;
        finger.spot = TOUCH_SPOTS;
    } else if (has_stick()) {
        if (!stick.held && on_stick_side(room, x, y)) {
            finger.on = ON_STICK;
            stick = (TouchStick){ .held = true, .x = x, .y = y, .knob_x = x, .knob_y = y };
        }
    } else if (!script_asks() && doing.layout != TOUCH_DIAL) {
        finger.on = ON_PICTURE;         /* SPOT_NEXT too: it says what a touch anywhere does */
        finger.spot = doing.layout == TOUCH_TALK ? SPOT_NEXT : TOUCH_SPOTS;
        if (doing.layout == TOUCH_TALK) {
            ask(SPOT_NEXT);
        }
    }
    return finger;
}

static Buttons finger_holds(const Finger *finger)
{
    switch (finger->on) {
    case ON_SPOT:
        return spot_holds(finger->spot);
    case ON_PICTURE:
        if (touches_picture_itself()) {
            return 0;                   /* they look themselves for it (touch_point) */
        }
        return doing.layout == TOUCH_LOOK ? BUTTON_B : BUTTON_A;
    case ON_PAUSE:
    case ON_TARGETS:
    case ON_STICK:
    case ON_NOTHING:
        break;
    }
    return 0;
}

/* A finger that is gone: a tap on Run switches it on or off, and what it was lifted on is taken. */
static void was_lifted(const Finger *finger)
{
    enum { TAP = 15, TAKEN_FOR = 30 };  /* updates */

    if (finger->on == ON_SPOT && finger->spot == SPOT_DASH && finger->age < TAP) {
        dashes = !dashes;
    } else if (finger->on == ON_TARGETS && choice.on != NO_TARGET) {
        choice.number++;
        choice.taken = choice.on;
        choice_left = TAKEN_FOR;
    }
}

static const Finger *find_finger(const Finger *of, unsigned count, int32_t id)
{
    for (unsigned i = 0; i < count; i++) {
        if (of[i].id == id) {
            return &of[i];
        }
    }
    return NULL;
}

/* The line that a place on the picture stands for where some are seen further down (picture.lowered_by): their own
   there, and between them and those above none of either, but right below the last one that is still meant. */
static int line_meant(int line)
{
    enum { STILL_MEANT = 8, NOWHERE = -0x1000 };
    int first = picture.lowered_first;

    if (picture.lowered_by <= 0 || line < first) {
        return line;
    }
    if (line >= first + picture.lowered_by) {
        return line - picture.lowered_by;
    }
    return line < first + STILL_MEANT ? first - 1 : NOWHERE;
}

/* Where the finger on the picture is now; once it is gone it has been lifted where it was last. */
static void follow_point(const nshvc_input *input)
{
    int column, line;

    if (!point.held) {
        return;
    }
    point.held = false;
    for (unsigned i = 0; i < input->touches && i < FINGERS; i++) {
        if (input->touch[i].id == point_finger) {
            find_dot(input->touch[i].x, input->touch[i].y, &column, &line);
            if (point_new) {
                point_new = false;
                point_from = line;
            }
            point.held = true;
            point.column = (s16)column;
            point.line = (s16)line_meant(line);
            point.moved = (s16)(line - point_from);
        }
    }
}

TouchPoint touch_point(void)
{
    return point;
}

TouchChoice touch_choice(void)
{
    return choice;
}

/* On a screen that has another size nothing is where it was, and neither is a finger that stayed on it: it does not
   count until it is lifted. */
static void follow_screen(void)
{
    nshvc_display window = nshvc_display_info();

    if (window.width <= 0 || window.height <= 0 || (window.width == screen_wide && window.height == screen_high)) {
        return;
    }
    if (screen_wide != 0) {
        touch_let_go();
    }
    screen_wide = window.width;
    screen_high = window.height;
}

/* What has gone since the last update. */
static void follow_lifted(const nshvc_input *input)
{
    for (unsigned i = 0; i < finger_count; i++) {
        bool still = false;

        for (unsigned t = 0; t < input->touches && t < FINGERS; t++) {
            still = still || input->touch[t].id == fingers[i].id;
        }
        if (!still) {
            was_lifted(&fingers[i]);
        }
    }
    choice.on = NO_TARGET;
}

void touch_read(const nshvc_input *input)
{
    Finger now[FINGERS];
    unsigned count = 0;
    bool on_stick = false, shown = shows;
    Room room = find_room();
    bool there = room.dot != 0;

    tapped = false;
    touch_asked_update();
    follow_screen();
    follow_game();
    follow_lifted(input);
    if (!was_read) {
        was_read = true;
        shows = !settings_has_window();
    }
    for (unsigned i = 0; i < input->touches && i < FINGERS; i++) {
        const Finger *before = find_finger(fingers, finger_count, input->touch[i].id);
        float x = input->touch[i].x, y = input->touch[i].y;
        Finger finger = { .id = input->touch[i].id };

        if (before != NULL) {
            finger = *before;
            finger.age += finger.age != UINT16_MAX;
        } else {
            tapped = true;
            tap_x = x;
            tap_y = y;
            shows = true;
            /* The touch that brings the controls up is not on any of them yet. */
            if (there && shown) {
                finger = came_down(&room, finger.id, x, y);
            }
        }
        if (finger.on == ON_STICK) {
            on_stick = true;
            move_stick(&room, x, y);
            stick.ways = stick_points(&room);
        } else if (finger.on == ON_TARGETS) {
            choice.on = target_at(x, y);
        }
        finger.holds = there ? finger_holds(&finger) : 0;
        now[count++] = finger;
    }
    for (unsigned i = 0; i < count; i++) {
        fingers[i] = now[i];
    }
    finger_count = count;
    follow_point(input);
    if (!on_stick) {
        stick = stick_at_rest(&room);
    }
}

void touch_let_go(void)
{
    for (unsigned i = 0; i < finger_count; i++) {
        fingers[i].on = ON_NOTHING;
        fingers[i].holds = 0;
    }
    stick.held = false;
    stick.ways = 0;
    forget_asked();
    give_point_up();
}

Buttons touch_held(void)
{
    bool stops = asked.left != 0 && spot_works[asked.spot].stops;
    Buttons holds = asked_holds();

    if (has_stick() && !stops) {
        holds |= stick.ways;
    }
    if (dashes && is_there(SPOT_DASH)) {
        holds |= BUTTON_B;
    }
    for (unsigned i = 0; i < finger_count; i++) {
        holds |= fingers[i].holds;
    }
    return holds;
}

bool touch_holds_pause(void)
{
    for (unsigned i = 0; i < finger_count; i++) {
        if (fingers[i].on == ON_PAUSE) {
            return true;
        }
    }
    return false;
}

bool touch_shows(void)
{
    return shows;
}

void touch_put_away(void)
{
    shows = false;
    dashes = false;
}

bool touch_tapped(float *x, float *y)
{
    *x = tap_x;
    *y = tap_y;
    return tapped;
}
