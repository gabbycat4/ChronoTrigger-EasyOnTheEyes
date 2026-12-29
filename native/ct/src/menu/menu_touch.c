/*
 * menu_touch.c: the menus on a touch screen. Whatever is on the picture is touched itself. For the steps of the
 * screens a finger does what the hand and the buttons do, so that each of them stays as it is.
 *
 *   a touch                 takes what it is lifted from: a choice, a member, a word, yes or no, a letter. Where it
 *                           matters what is taken (a thing, a technique, a ware, a saved game, a setting) the first
 *                           touch leads the hand there, which shows what it is, and the next one takes it
 *   a finger that stays     the hand goes along with it
 *   a list                  goes along with the finger, and goes on when the finger was quick
 *   two that change places  one is taken hold of and let go on the other; in the bag it is held for a moment first
 *   a swipe sideways        the next member, the next kind of techniques, the next choice of the first screen
 *   a value                 is touched where it stands, and follows the finger
 *
 * What is to be seen but belongs to another step, as the word above the bag's list, is touched all the same: what leads
 * there is done, and the touch counts when its step has come. That and all else that takes more than a frame is an
 * errand: each frame looks at how things stand and does the next thing.
 */
#include <stdlib.h>

#include "input/controls.h"
#include "input/pads.h"
#include "input/touch.h"
#include "input/typing.h"
#include "menu/menu.h"
#include "menu/menu_gear.h"
#include "menu/menu_items.h"
#include "menu/menu_party.h"
#include "menu/menu_saves.h"
#include "menu/menu_settings.h"
#include "menu/menu_shops.h"
#include "menu/menu_tech.h"
#include "menu/menu_touch.h"

/* ---- the steps that wait for the player ---- */

enum { AT_MAIN_CHOOSE = 1 };
enum { AT_GEAR_MEMBER = 1, AT_GEAR_PLACE, AT_GEAR_ITEM };
enum {
    AT_ITEMS_WORDS = 1, AT_ITEMS_FIRST, AT_ITEMS_SECOND, AT_ITEMS_FACTS = 5,
    AT_ITEMS_TARGETS                    /* no step of its own: AT_ITEMS_SECOND while a thing is used on somebody */
};
enum { AT_TECHS_MEMBER = 2, AT_TECHS_LIST, AT_TECHS_TARGET };
enum { AT_ORDER_TAKE = 1, AT_ORDER_PUT };
enum { AT_SAVE_SLOT = 1, AT_SAVE_QUESTION, AT_SAVE_NOTICE };
enum { AT_FILES_CHOOSE = 1, AT_FILES_FINISHED, AT_FILES_DELETE };
enum {
    AT_SHOP_COMMAND = 1, AT_SHOP_BUY, AT_SHOP_SELL, AT_SHOP_SELL_COUNT, AT_SHOP_BUY_COUNT, AT_SHOP_MEMBER,
    AT_SHOP_WORN, AT_SHOP_PUT_ON
};
enum { AT_NAMING_LETTERS = 1, AT_NAMING_MODE, AT_NAMING_NOTICE = 4 };
enum { TOUCH_STEPS = 9 };

static u8 step_meant(void)
{
    enum { FIRST_TARGET = 12 };
    bool targets = menu_screen == SCREEN_ITEMS && menu_step == AT_ITEMS_SECOND
        && menu_cursor >= FIRST_TARGET;

    return targets ? AT_ITEMS_TARGETS : menu_step;
}

static bool in_step(MenuScreen screen, u8 step)
{
    return menu_screen == screen && step_meant() == step;
}

/* ---- the hand's places, by what stands there ---- */

/* Places of the hand that belong together. What a finger can touch of each begins `before` dots left of the hand and
   `above` lines over it. A list has more rows than places: `top` is its first row in sight. */
typedef enum GroupName {
    GROUP_NONE,
    GROUP_GEAR_MEMBERS, GROUP_WORN, GROUP_WEARABLE,
    GROUP_BAG, GROUP_BAG_WORDS, GROUP_BAG_TARGETS,
    GROUP_TECH_MEMBERS, GROUP_TECHS, GROUP_TECH_TARGETS,
    GROUP_SETTING_SIGNS, GROUP_OWN_BUTTONS,
    GROUP_ACTIVE, GROUP_ACTIVE_ALONE, GROUP_WAITING,
    GROUP_SLOTS, GROUP_SAVE_ANSWERS, GROUP_FILES, GROUP_DELETE_ANSWERS,
    GROUP_SHOP_WORDS, GROUP_BUY, GROUP_SELL, GROUP_SHOP_MEMBERS, GROUP_SHOP_WORN, GROUP_SHOP_WEARABLE,
    GROUP_MODES,
    GROUPS
} GroupName;

typedef struct PlaceGroup {
    u8 first, count;
    u8 before, wide;
    u8 above, high;
    bool shows_first;                   /* the first touch only leads the hand there */
    const u8 *top;
} PlaceGroup;

static const PlaceGroup place_groups[GROUPS] = {
    [GROUP_GEAR_MEMBERS] = { 0, 3, 0, 104, 19, 48, false, &member_scroll },
    [GROUP_WORN] = { 0, 4, 8, 136, 3, 12, false, NULL },
    [GROUP_WEARABLE] = { 4, 8, 0, 104, 3, 12, true, &wearable_scroll },

    [GROUP_BAG] = { 0, 10, 8, 224, 3, 12, true, &bag_scroll },
    [GROUP_BAG_WORDS] = { 10, 2, 16, 96, 15, 32, false, NULL },
    [GROUP_BAG_TARGETS] = { 12, 3, 0, 128, 19, 40, true, NULL },

    [GROUP_TECH_MEMBERS] = { 11, 3, 0, 120, 19, 48, false, &tech_member_scroll },
    [GROUP_TECHS] = { 0, 8, 0, 120, 3, 12, true, &tech_list_scroll },
    [GROUP_TECH_TARGETS] = { 8, 3, 0, 128, 15, 32, true, NULL },

    [GROUP_SETTING_SIGNS] = { 0, 10, 0, 48, 11, 32, true, NULL },
    [GROUP_OWN_BUTTONS] = { 15, 6, 16, 128, 3, 12, true, NULL },

    [GROUP_ACTIVE] = { 0, 3, 0, 120, 19, 48, false, NULL },
    [GROUP_ACTIVE_ALONE] = { 0, 3, 0, 136, 19, 48, false, NULL },
    [GROUP_WAITING] = { 3, 4, 104, 120, 19, 48, false, &order_list_scroll },

    [GROUP_SLOTS] = { 0, 3, 0, 240, 13, 32, true, NULL },
    [GROUP_SAVE_ANSWERS] = { 3, 2, 8, 72, 4, 16, false, NULL },
    [GROUP_FILES] = { 0, 3, 0, 240, 13, 32, true, NULL },
    [GROUP_DELETE_ANSWERS] = { 4, 2, 8, 72, 4, 16, false, NULL },

    [GROUP_SHOP_WORDS] = { 8, 2, 8, 48, 7, 24, false, NULL },
    [GROUP_BUY] = { 0, 8, 0, 152, 3, 12, true, &buy_scroll },
    [GROUP_SELL] = { 0, 8, 0, 152, 3, 12, true, &sell_scroll },
    [GROUP_SHOP_MEMBERS] = { 12, 7, 0, 32, 19, 64, false, NULL },
    [GROUP_SHOP_WORN] = { 0, 4, 16, 136, 3, 12, false, NULL },
    [GROUP_SHOP_WEARABLE] = { 4, 8, 0, 104, 3, 12, true, &wearable_scroll },

    [GROUP_MODES] = { 0, 2, 16, 128, 4, 16, true, NULL }
};

/* Places side by side. */
static u8 columns_of(GroupName group)
{
    return group == GROUP_BAG ? bag_places_a_row() : 1;
}

/* So many rows of a list lie beyond those in sight; 0: it has no more, or is none. */
static int list_end(GroupName group)
{
    const int waiting_in_sight = place_groups[GROUP_WAITING].count;

    switch (group) {
    case GROUP_GEAR_MEMBERS:
        return member_last_scroll;
    case GROUP_TECH_MEMBERS:
        return members_shown_count > PARTY ? members_shown_count - PARTY : 0;
    case GROUP_WAITING:
        return movable_reserve > waiting_in_sight ? movable_reserve - waiting_in_sight : 0;
    default:
        return place_groups[group].top != NULL ? list_last_top : 0;
    }
}

/* Those behind them are dark, and the hand does not go there. */
static u8 shop_members_reached(void)
{
    return members_shown_count < shop_member_count ? members_shown_count : shop_member_count;
}

/* Whether there is anything at a place now. The hand never goes to the others. */
static bool place_in_use(GroupName group, u8 place)
{
    unsigned n = (unsigned)place - place_groups[group].first;

    switch (group) {
    case GROUP_GEAR_MEMBERS:
    case GROUP_TECH_MEMBERS:
        return n < members_shown_count;
    case GROUP_WEARABLE:
    case GROUP_SHOP_WEARABLE:
        return n < wearable_count;
    case GROUP_TECHS:
        return n < techs_listed;
    case GROUP_BUY:
        return n < ware_count;
    case GROUP_SELL:
        return n < sell_count;
    case GROUP_BAG_TARGETS:
    case GROUP_TECH_TARGETS:
        return n < party_count;
    case GROUP_SHOP_MEMBERS:
        return n < shop_members_reached();
    case GROUP_SETTING_SIGNS:
        return place != PLACE_OWN_BUTTONS || controls_can_change();
    case GROUP_OWN_BUTTONS:
        return controls_can_change();
    case GROUP_FILES:
        return save_places_used[n];
    case GROUP_ACTIVE:
    case GROUP_ACTIVE_ALONE:
        return (order_places[n] & (ORDER_EMPTY | ORDER_FIXED)) == 0;
    case GROUP_WAITING:
        n = (unsigned)place + order_list_scroll;
        return n < MARCHERS && (order_places[n] & (ORDER_EMPTY | ORDER_FIXED)) == 0;
    default:
        return true;
    }
}

/* ---- what each step has for a finger ---- */

typedef enum Swipe { SWIPE_NONE, SWIPE_MEMBERS, SWIPE_KINDS } Swipe;

typedef struct StepTouch {
    bool here;                          /* a step that waits for the player; the others only lead to one */
    u8 groups[2];                       /* GroupName */
    u8 swipe;                           /* Swipe: what one to the left or right goes on to */
    bool takes_hold;                    /* two change places: here the first is chosen */
    bool puts;                          /* and here the second */
    u8 beside;                          /* the button that a touch beside all places is: MENU_CONFIRM, MENU_CANCEL */
    /* For what is no place of the hand. `follows` has the finger in each frame, and `tap` one that is lifted, or whose
       touch has been kept. True: it was theirs. */
    bool (*follows)(bool lifted);
    bool (*tap)(s16 column, s16 line);
    u64 spots;                          /* a bit for each TouchSpot */
} StepTouch;

static const StepTouch *step_touch(void);
static u64 spots_of(const StepTouch *step);

/* The groups of a step. The exchange of members outside the menus may show the active ones alone, in the middle. */
static GroupName group_of_step(const StepTouch *step, unsigned n)
{
    enum { ALONE_FROM = 40 };
    GroupName group = step->groups[n];
    bool alone = hand_places[0].x >= ALONE_FROM;

    if (group == GROUP_ACTIVE && alone) {
        return GROUP_ACTIVE_ALONE;
    }
    return group == GROUP_WAITING && alone ? GROUP_NONE : group;
}

typedef struct Area { s16 left, top, right, bottom; } Area;             /* the last two are outside */

static bool within(Area area, s16 column, s16 line)
{
    return column >= area.left && column < area.right && line >= area.top && line < area.bottom;
}

static Area area_of_place(GroupName group, u8 place)
{
    const PlaceGroup *is = &place_groups[group];
    const HandPlace *hand = &hand_places[place % MENU_HANDS];
    s16 left = (s16)(hand->x - is->before), top = (s16)(hand->y - is->above);

    return (Area){ left, top, (s16)(left + is->wide), (s16)(top + is->high) };
}

/* All of a group, with places that have nothing now. */
static Area area_of_group(GroupName group)
{
    const PlaceGroup *is = &place_groups[group];
    Area all = area_of_place(group, is->first);
    Area last = area_of_place(group, (u8)(is->first + is->count - 1));

    all.right = last.right > all.right ? last.right : all.right;
    all.bottom = last.bottom > all.bottom ? last.bottom : all.bottom;
    return all;
}

enum { REACH = 6 };                     /* so far beside a thing a finger still means it */

static int outside(s16 at, s16 first, s16 end)
{
    return at < first ? first - at : at >= end ? at - end + 1 : 0;
}

static int away_from(Area area, s16 column, s16 line)
{
    int across = outside(column, area.left, area.right), down = outside(line, area.top, area.bottom);

    return across > down ? across : down;
}

static GroupName group_at(const StepTouch *step, s16 column, s16 line)
{
    for (unsigned i = 0; i < COUNT(step->groups); i++) {
        GroupName group = group_of_step(step, i);

        if (group != GROUP_NONE && away_from(area_of_group(group), column, line) <= REACH) {
            return group;
        }
    }
    return GROUP_NONE;
}

enum { NO_HAND = 0xFF };

/* The place a finger means, and its group; NO_HAND: none. Where two words reach into each other the right one
   counts. */
static u8 place_at(const StepTouch *step, s16 column, s16 line, GroupName *of)
{
    int least = REACH;
    u8 nearest = NO_HAND;

    *of = GROUP_NONE;
    for (unsigned i = 0; i < COUNT(step->groups); i++) {
        GroupName group = group_of_step(step, i);
        const PlaceGroup *is = &place_groups[group];

        for (unsigned n = 0; group != GROUP_NONE && n < is->count; n++) {
            u8 place = (u8)(is->first + n);
            int away = away_from(area_of_place(group, place), column, line);

            if (away <= least && place_in_use(group, place)) {
                least = away;
                nearest = place;
                *of = group;
            }
        }
    }
    return nearest;
}

/* ---- the hand and the buttons ---- */

static bool acted;                      /* in this frame a finger has done something: the pad does not count */

static void lead(u8 place)
{
    if (menu_cursor != place) {
        menu_cursor = place;
        acted = true;
    }
}

static void press(u8 button)
{
    menu_buttons |= button;
    acted = true;
}

/* As if a direction were pressed that does not move the hand. */
static void push(MenuDirection direction, u8 edge)
{
    pressed_directions = (u8)(1u << direction | edge);
    direction_number = (u8)direction;
    acted = true;
}

/* ---- the finger ---- */

typedef enum DragWay { WAY_OPEN, WAY_ACROSS, WAY_DOWN } DragWay;

typedef struct MenuFinger {
    u8 number;                          /* TouchPoint's */
    bool on;                            /* on the picture */
    bool spent;                         /* it has done what it was for, or stopped a list */
    bool begun;                         /* the present step has seen it: the next four are known */
    u8 screen, step;                    /* that step */
    u8 group;                           /* what it came down on: GroupName */
    bool stood_there;                   /* the hand was at that place already, and the finger has not left it */
    s16 origin;                         /* a list's first row, or the pieces of a trade, then */
    bool drags;                         /* it takes a list along */
    bool looks;                         /* it stays on a list, and takes the hand along */
    bool carries;                       /* it has taken hold of something that changes places */
    u8 way;                             /* DragWay: how it changes the pieces of a trade */
    u8 frames;
    u8 scrolled;                        /* the frame in which it last made a list go on from its edge */
    s16 from_column, from_line;         /* where it came down */
    s16 column, line;
    s16 shift;                          /* what it is on has moved so many lines since */
} MenuFinger;

/* A list that has to go on until `top` is its first row in sight. */
typedef struct ListGoal {
    bool on;
    u8 group;
    s16 top;
    u8 home;                            /* the hand's place before, to which it comes back; or NO_HAND */
    s16 asked_at;                       /* its first row when it was asked to go on */
    u8 stands;                          /* so many frames it has not done so */
} ListGoal;

/* Something that takes more than a frame. */
typedef enum ErrandKind {
    ERRAND_NONE,
    ERRAND_TAKE,                        /* the hand to `value`, and there confirm */
    ERRAND_USE,                         /* the same in the bag, and confirm once more in the next step */
    ERRAND_TOUCH,                       /* a touch on something of another step: the way there, and if it `ends`, the
                                           touch itself */
    ERRAND_VALUE,                       /* one of eight, `value`, for the setting of `line_place`; if it `ends`, the
                                           hand goes back to the setting's sign */
    ERRAND_GAUGE,                       /* the same for the gauge's form */
    ERRAND_KIND,                        /* the kind of techniques; if it `ends`, back into their list */
    ERRAND_PIECES,                      /* of a trade */
    ERRAND_MEMBER,                      /* the shop's member who is dressed */
    ERRAND_NEW_GAME                     /* the hand to New Game, or to New Game + if `value` */
} ErrandKind;

typedef struct Errand {
    u8 kind;
    u8 screen, step;                    /* where it began */
    u8 left;                            /* frames until it is given up */
    u8 value, line_place;
    bool ends;
    bool leads_on;                      /* ERRAND_TAKE: a touch follows it, ERRAND_TOUCH */
    u8 pressed_in;                      /* ERRAND_TOUCH: where a button was pressed for it last, stage_of_step */
    s16 column, line;
} Errand;

static MenuFinger finger;
static ListGoal list;
static Errand errand;
static u8 last_look;                    /* menu_frame_count when the steps asked last */
static Buttons spots_before;            /* what the controls beside the picture held then */
static bool menu_open;
static u64 spots_shown;                 /* for MenuTouchGame */

void MenuTouchOpen(bool open)
{
    menu_open = open;
    spots_shown = 0;
    finger = (MenuFinger){ .number = touch_point().number };
    list = (ListGoal){ 0 };
    errand = (Errand){ 0 };
    last_look = menu_frame_count;
    spots_before = pad_touched(0);
}

static void begin_errand(ErrandKind kind, u8 value)
{
    enum { MOMENT = 60 };

    errand = (Errand){ .kind = (u8)kind, .screen = menu_screen, .step = step_meant(), .left = MOMENT, .value = value,
                       .pressed_in = 0xFF };
}

static void keep_touch(s16 column, s16 line, bool ends)
{
    begin_errand(ERRAND_TOUCH, 0);
    errand.ends = ends;
    errand.column = column;
    errand.line = line;
}

static int finger_across(void) { return finger.column - finger.from_column; }
static int finger_down(void) { return finger.line - finger.from_line; }

/* It has stayed where it came down. */
static bool finger_stays(void)
{
    enum { STILL = 7 };

    return abs(finger_across()) < STILL && abs(finger_down()) < STILL;
}

/* A quick stroke: 1 to the left or up, which brings what lies to the right or below, -1 the other way, 0 none. */
static int stroke(bool across)
{
    enum { FAR_ENOUGH = 40, FRAMES = 15 };
    int along = across ? finger_across() : finger_down(), beside = across ? finger_down() : finger_across();

    if (finger.frames > FRAMES || abs(along) < FAR_ENOUGH || abs(along) <= 2 * abs(beside)) {
        return 0;
    }
    return along < 0 ? 1 : -1;
}

/* What the finger is doing now; false when there is none that counts. One that has come and gone while the steps did
   not ask is a touch like any other, but for one that was over long ago. */
static bool follow_finger(bool *lifted)
{
    enum { LATE = 12 };
    TouchPoint now = touch_point();
    u8 waited = (u8)(menu_frame_count - last_look);
    unsigned frames;

    last_look = menu_frame_count;
    if (now.number != finger.number) {
        finger = (MenuFinger){ .number = now.number, .on = now.held || waited <= LATE, .spent = list.on,
                               .from_column = now.column, .from_line = (s16)(now.line - now.moved) };
        list.on = false;
        errand.kind = ERRAND_NONE;
        waited = 1;
    }
    if (now.given_up) {
        finger.on = false;
    }
    if (!finger.on) {
        return false;
    }
    finger.column = now.column;
    finger.line = (s16)(now.line + finger.shift);
    finger.on = now.held;
    frames = (unsigned)finger.frames + waited;
    finger.frames = frames < UINT8_MAX ? (u8)frames : UINT8_MAX;
    *lifted = !now.held;
    return !finger.spent;
}

/* What it came down on, as the present step has it. */
static void begin_in_step(const StepTouch *step)
{
    bool was_elsewhere = finger.begun;
    GroupName group;
    u8 place;

    if (finger.begun && in_step(finger.screen, finger.step)) {
        return;
    }
    finger.begun = true;
    finger.screen = menu_screen;
    finger.step = step_meant();
    finger.group = (u8)group_at(step, finger.from_column, finger.from_line);
    place = place_at(step, finger.from_column, finger.from_line, &group);
    finger.stood_there = !was_elsewhere && place != NO_HAND && place == menu_cursor;
    finger.drags = finger.looks = false;
    finger.origin = place_groups[finger.group].top != NULL ? *place_groups[finger.group].top : text_pieces;
}

/* ---- what is chosen at a place ---- */

/* It was taken hold of before: the thing of the bag, or the member, at this place. */
static bool is_taken_one(GroupName group, u8 place)
{
    int a_row = bag_places_a_row();

    if (group == GROUP_BAG) {
        return place + bag_scroll * a_row == second_hand_row + second_hand_scroll * a_row;
    }
    return order_places[place + (group == GROUP_WAITING ? order_list_scroll : 0)] == order_first;
}

/* The second of two that change places. On the first itself it is given up; but a thing of the bag that was held for a
   moment stays taken, and the next touch says where it goes. */
static void put(GroupName group, u8 place)
{
    if (!is_taken_one(group, place)) {
        begin_errand(ERRAND_TAKE, place);
    } else if (group != GROUP_BAG || !finger.carries) {
        press(MENU_CANCEL);
    }
}

static bool is_target(GroupName group)
{
    return group == GROUP_BAG_TARGETS || group == GROUP_TECH_TARGETS;
}

/* A touch is lifted from a place; `again`: the hand was there before it. */
static void choose(const StepTouch *step, GroupName group, u8 place, bool again)
{
    if (step->puts) {
        put(group, place);
    } else if (is_target(group) && healing.for_all) {
        press(MENU_CONFIRM);
    } else if (place_groups[group].shows_first && !again) {
        lead(place);
    } else if (group == GROUP_BAG) {
        begin_errand(game.bag_items[place + bag_scroll * bag_places_a_row()] != 0 ? ERRAND_USE : ERRAND_NONE, place);
    } else {
        begin_errand(ERRAND_TAKE, place);
    }
}

/* A touch at a place of the picture that the present step has, for one that was kept until it came. */
static void tap_at(const StepTouch *step, s16 column, s16 line)
{
    GroupName group;
    u8 place;

    if (step->tap != NULL && step->tap(column, line)) {
        return;
    }
    place = place_at(step, column, line, &group);
    if (place != NO_HAND) {
        choose(step, group, place, false);
    }
}

/* ---- the first screen ---- */

/* The pictures of the six choices stand side by side in a window of their own, over the panel that shows what is behind
   the one under the hand. */
static bool main_follows(bool lifted)
{
    static const Area signs = { 64, 96, 192, 144 };
    enum { FIRST_SIGN = 80, SIGN_WIDE = 16, OFF_THEM = 24 };
    int sign = (finger.column - FIRST_SIGN) / SIGN_WIDE, way = stroke(true);
    u8 choice = (u8)(sign < 0 || finger.column < FIRST_SIGN ? 0 : sign < MAIN_CHOICES ? sign : MAIN_CHOICES - 1);

    if (within(signs, finger.from_column, finger.from_line)) {
        if (outside(finger.line, signs.top, signs.bottom) > OFF_THEM) {
            return true;
        }
        if (lifted) {
            begin_errand(ERRAND_TAKE, choice);
        } else {
            lead(choice);
        }
    } else if (way != 0) {
        lead((u8)((main_choice + MAIN_CHOICES + way) % MAIN_CHOICES));
        finger.spent = true;
    } else if (lifted && finger_stays() && finger.column >= 0 && finger.column < SCREEN_WIDTH) {
        begin_errand(ERRAND_TAKE, main_choice);
    }
    return true;
}

/* ---- the techniques ---- */

/* The words for one, two and three who do it together. */
static bool on_kinds(s16 column, s16 line, u8 *kind)
{
    static const Area words = { 128, 16, 248, 48 };
    enum { FIRST_WORD = 144, WORD_WIDE = 32 };
    int word = (column - FIRST_WORD) / WORD_WIDE;

    *kind = (u8)(column < FIRST_WORD ? 0 : word < TECH_KINDS ? word : TECH_KINDS - 1);
    return within(words, column, line);
}

static void go_to_kind(u8 kind)
{
    bool from_list = in_step(SCREEN_TECHNIQUES, AT_TECHS_LIST);

    begin_errand(ERRAND_KIND, kind);
    errand.ends = from_list;
}

static bool techs_tap(s16 column, s16 line)
{
    u8 kind;

    if (!on_kinds(column, line, &kind)) {
        return false;
    }
    if (kind != tech_kind) {
        go_to_kind(kind);
    }
    return true;
}

static void pursue_kind(void)
{
    enum { ONE_ON = 1 };

    if (in_step(SCREEN_TECHNIQUES, AT_TECHS_LIST) && errand.value != tech_kind) {
        press(MENU_CANCEL);
    } else if (!in_step(SCREEN_TECHNIQUES, AT_TECHS_MEMBER)) {
        errand.kind = ERRAND_NONE;
    } else if (errand.value != tech_kind) {
        push((errand.value + TECH_KINDS - tech_kind) % TECH_KINDS == ONE_ON ? GOES_RIGHT : GOES_LEFT, 0);
    } else {
        if (errand.ends && techs_listed != 0) {
            press(MENU_CONFIRM);
        }
        errand.kind = ERRAND_NONE;
    }
}

/* ---- the settings ---- */

/* The settings with eight choices, and the gauge's form with three, have them side by side at the right. */
enum { VALUES_LEFT = 136, VALUES_RIGHT = 248, SIGNS_RIGHT = 112 };
static const Area gauge_forms = { VALUES_LEFT - 16, 72, VALUES_RIGHT, 96 };
static const Area own_buttons = { SIGNS_RIGHT, 96, VALUES_RIGHT, 176 };

/* The hand's place on the line of eight choices that is there; NO_HAND: none. */
static u8 values_at(s16 column, s16 line)
{
    static const struct { u8 place; Area area; } lines[] = {
        { PLACE_BATTLE_SPEED, { VALUES_LEFT, 16, VALUES_RIGHT, 36 } },
        { PLACE_MESSAGE_SPEED, { VALUES_LEFT, 36, VALUES_RIGHT, 52 } },
        { PLACE_WINDOW_COLOUR, { VALUES_LEFT, 52, VALUES_RIGHT, 72 } }
    };

    for (unsigned n = 0; n < COUNT(lines); n++) {
        if (within(lines[n].area, column, line)) {
            return lines[n].place;
        }
    }
    return NO_HAND;
}

enum { EIGHT_CHOICES = 8, GAUGE_FORMS = 3 };

static u8 choice_beside(s16 column, int first, int wide, int choices)
{
    int choice = (column - first) / wide;

    return (u8)(column < first ? 0 : choice < choices ? choice : choices - 1);
}

static u8 value_beside(s16 column)
{
    enum { FIRST_VALUE = 152, VALUE_WIDE = 8 };

    return choice_beside(column, FIRST_VALUE, VALUE_WIDE, EIGHT_CHOICES);
}

static u8 gauge_form_beside(s16 column)
{
    enum { FIRST_FORM = 144, FORM_WIDE = 24 };

    return choice_beside(column, FIRST_FORM, FORM_WIDE, GAUGE_FORMS);
}

/* The choice that belongs to a place in the picture, from a finger that came down on that line. */
static bool set_value(s16 on_column, s16 on_line, s16 column, bool lifted)
{
    u8 place = values_at(on_column, on_line);

    if (place != NO_HAND) {
        begin_errand(ERRAND_VALUE, value_beside(column));
        errand.line_place = place;
    } else if (within(gauge_forms, on_column, on_line)) {
        begin_errand(ERRAND_GAUGE, gauge_form_beside(column));
    } else {
        return false;
    }
    errand.ends = lifted;
    return true;
}

static bool settings_follow(bool lifted)
{
    return set_value(finger.from_column, finger.from_line, finger.column, lifted);
}

static bool settings_tap(s16 column, s16 line)
{
    return set_value(column, line, column, true);
}

static u8 setting_now(u8 place)
{
    return place == PLACE_BATTLE_SPEED ? game.settings.battle_speed
         : place == PLACE_MESSAGE_SPEED ? game.settings.message_speed : game.settings.window_design;
}

/* Round by the shorter way, a choice a frame; before it into the line's choices, and behind it out of them. */
static void pursue_value(void)
{
    enum { HALF_ROUND = EIGHT_CHOICES / 2 };
    bool speeds = errand.line_place != PLACE_WINDOW_COLOUR, inside = speeds ? speed_chosen : colour_chosen;
    u8 sign = speeds ? PLACE_SPEEDS : PLACE_WINDOW_COLOUR;
    unsigned on = (unsigned)(errand.value - setting_now(errand.line_place)) % EIGHT_CHOICES;

    if (!in_step(SCREEN_SETTINGS, SETTINGS_STEP_LINES)) {
        errand.kind = ERRAND_NONE;
    } else if (!inside && (speed_chosen || colour_chosen)) {
        press(MENU_CONFIRM);
    } else if (!inside && menu_cursor != sign) {
        lead(sign);
    } else if (!inside && on != 0) {
        press(MENU_CONFIRM);
    } else if (inside && speeds && menu_cursor != errand.line_place) {
        lead(errand.line_place);
    } else if (on != 0) {
        push(on <= HALF_ROUND ? GOES_RIGHT : GOES_LEFT, 0);
    } else if (errand.ends) {
        if (inside) {
            press(MENU_CONFIRM);
        }
        errand.kind = ERRAND_NONE;
    }
}

static void pursue_gauge(void)
{
    u8 place = (u8)(PLACE_FIRST_GAUGE + errand.value);

    if (in_step(SCREEN_SETTINGS, SETTINGS_STEP_LINES)) {
        if (!speed_chosen && !colour_chosen && menu_cursor != PLACE_GAUGE) {
            lead(PLACE_GAUGE);
        } else {
            press(MENU_CONFIRM);
        }
    } else if (!in_step(SCREEN_SETTINGS, SETTINGS_STEP_GAUGE)) {
        errand.kind = ERRAND_NONE;
    } else if (menu_cursor != place) {
        lead(place);
    } else {
        if (errand.ends) {
            press(MENU_CONFIRM);
        }
        errand.kind = ERRAND_NONE;
    }
}

/* While the hand is on the gauge's forms it goes with the finger, and leaves them when that is lifted. */
static bool gauge_follows(bool lifted)
{
    if (!within(gauge_forms, finger.from_column, finger.from_line)) {
        return false;
    }
    begin_errand(ERRAND_GAUGE, gauge_form_beside(finger.column));
    errand.ends = lifted;
    return true;
}

/* The player's own buttons: going to another line keeps what was changed, and the line under the hand takes the next
   button. */
static bool own_buttons_lead(s16 column, s16 line)
{
    GroupName group;
    u8 place = place_at(step_touch(), column, line, &group);

    if (place != NO_HAND && place != menu_cursor) {
        push(place > menu_cursor ? GOES_DOWN : GOES_UP, 0);
        lead(place);
    }
    return place != NO_HAND;
}

static bool own_buttons_follow(bool lifted)
{
    GroupName group;
    u8 place = place_at(step_touch(), finger.column, finger.line, &group);

    if (finger.group != GROUP_OWN_BUTTONS) {
        return false;
    }
    if (place != menu_cursor) {
        finger.stood_there = false;
        (void)own_buttons_lead(finger.column, finger.line);
    } else if (lifted && finger.stood_there) {
        push(GOES_RIGHT, 0);
    }
    return true;
}

/* ---- the shop ---- */

/* The pieces go with the finger: sideways one by one, up and down by tens. */
static bool pieces_follow(bool lifted)
{
    enum { PIECE_DOTS = 6, TEN = 10, TEN_LINES = 16, BEGINS = 7 };
    int pieces = finger.origin;

    (void)lifted;
    if (finger.way == WAY_OPEN && abs(finger_across()) >= BEGINS) {
        finger.way = WAY_ACROSS;
    } else if (finger.way == WAY_OPEN && abs(finger_down()) >= BEGINS) {
        finger.way = WAY_DOWN;
    }
    if (finger.way == WAY_OPEN) {
        return true;
    }
    pieces += finger.way == WAY_ACROSS ? finger_across() / PIECE_DOTS : -finger_down() / TEN_LINES * TEN;
    pieces = pieces > pieces_most ? pieces_most : pieces;
    begin_errand(ERRAND_PIECES, (u8)(pieces < 1 ? 1 : pieces));
    return true;
}

static void pursue_pieces(void)
{
    enum { TEN = 10 };
    int more = errand.value - text_pieces;

    if (more == 0 || !(in_step(SCREEN_SHOP, AT_SHOP_BUY_COUNT) || in_step(SCREEN_SHOP, AT_SHOP_SELL_COUNT))) {
        errand.kind = ERRAND_NONE;
    } else if (abs(more) >= TEN) {
        push(more > 0 ? GOES_UP : GOES_DOWN, 0);
    } else {
        push(more > 0 ? GOES_RIGHT : GOES_LEFT, 0);
    }
}

/* The members stand side by side at the shop's foot, whichever of its steps is on. */
static const Area shop_members_area = { 8, 152, 248, 216 };

/* The one who is there, from 0 on; NO_HAND: nobody whom the hand reaches. */
static u8 shop_member_at(s16 column, s16 line)
{
    enum { MEMBER_WIDE = 32 };
    int member = (column - shop_members_area.left) / MEMBER_WIDE;

    return within(shop_members_area, column, line) && member < shop_members_reached() ? (u8)member : NO_HAND;
}

/* While one of them is dressed, another. */
static bool worn_tap(s16 column, s16 line)
{
    u8 member = shop_member_at(column, line);

    if (member != NO_HAND && member != member_row) {
        begin_errand(ERRAND_MEMBER, member);
    }
    return member != NO_HAND;
}

static void pursue_member(void)
{
    int members = shop_members_reached(), on = errand.value - member_row, around = on < 0 ? on + members : on;

    if (on == 0 || !in_step(SCREEN_SHOP, AT_SHOP_WORN)) {
        errand.kind = ERRAND_NONE;
    } else {
        press(2 * around <= members ? MENU_PAGE_UP : MENU_PAGE_DOWN);
    }
}

/* ---- the choice of files ---- */

/* The window above the saved games: New Game, and beside it New Game + when a game has been finished. */
static const Area new_game_area = { 8, 8, 248, 40 };

static bool plus_is_on(void)
{
    enum { RIGHT_WORD_X = 0x78 };

    return hand_places[FILES_NEW_GAME].x == RIGHT_WORD_X;
}

/* New Game + is there with a finished game among those that are saved. */
static bool plus_at(s16 column)
{
    bool there = saved_new_game_plus && (save_places_used[0] || save_places_used[1] || save_places_used[2]);

    return there && column >= SCREEN_WIDTH / 2;
}

static bool files_tap(s16 column, s16 line)
{
    if (!within(new_game_area, column, line)) {
        return false;
    }
    begin_errand(new_game_allowed ? ERRAND_NEW_GAME : ERRAND_NONE, plus_at(column));
    return true;
}

static bool files_follow(bool lifted)
{
    if (!within(new_game_area, finger.from_column, finger.from_line)) {
        return false;
    }
    if (lifted && menu_cursor == FILES_NEW_GAME && plus_at(finger.column) == plus_is_on()
        && within(new_game_area, finger.column, finger.line)) {
        press(MENU_CONFIRM);
    } else if (lifted) {
        (void)files_tap(finger.column, finger.line);
    }
    return true;
}

static void pursue_new_game(void)
{
    bool plus = errand.value != 0;

    if (!in_step(SCREEN_FILES, AT_FILES_CHOOSE)) {
        errand.kind = ERRAND_NONE;
    } else if (menu_cursor != FILES_NEW_GAME) {
        lead(FILES_NEW_GAME);
    } else {
        if (plus != plus_is_on()) {
            push(plus ? GOES_RIGHT : GOES_LEFT, 0);
        }
        errand.kind = ERRAND_NONE;
    }
}

/* ---- a name ---- */

/* The letter that is there: its column and row. The hand stands before it. */
static bool letter_at(s16 column, s16 line, u8 *across, u8 *down)
{
    enum { BEHIND_HAND = 8, ABOVE_HAND = 4, ROUND_THEM = 4 };
    int right_of = column - (name_letter_x(0) + BEHIND_HAND), below = line - (name_letter_y(0) - ABOVE_HAND);

    if (right_of < -ROUND_THEM || right_of >= name_letter_columns() * NAME_LETTER_DOTS + ROUND_THEM
        || below < -ROUND_THEM || below >= NAME_LETTER_ROWS * NAME_LETTER_DOTS + ROUND_THEM) {
        return false;
    }
    *across = choice_beside((s16)right_of, 0, NAME_LETTER_DOTS, name_letter_columns());
    *down = choice_beside((s16)below, 0, NAME_LETTER_DOTS, NAME_LETTER_ROWS);
    return true;
}

static void go_to_letter(u8 across, u8 down)
{
    if (across != name_letter_column || down != name_letter_row) {
        name_letter_column = across;
        name_letter_row = down;
        MenuCursorSound();
        acted = true;
    }
}

/* The hand goes with the finger, and the letter it is lifted from is written. A touch on the name brings the system's keyboard, or puts it away. */
static bool letters_follow(bool lifted)
{
    static const Area name = { 80, 8, 240, 72 };
    u8 across, down;

    if (within(name, finger.from_column, finger.from_line)) {
        if (lifted && within(name, finger.column, finger.line) && typing_needs_keyboard()) {
            typing_switch_keyboard();
        }
    } else if (letter_at(finger.from_column, finger.from_line, &across, &down)
               && letter_at(finger.column, finger.line, &across, &down)) {
        go_to_letter(across, down);
        if (lifted) {
            press(MENU_CONFIRM);
        }
    }
    return true;
}

/* ---- what belongs to another step ---- */

/* How to get there from the present one: a button or a direction, before it the hand to a place. */
typedef struct Way {
    u8 place;                           /* or NO_HAND */
    u8 button;                          /* or 0, and then `direction` */
    MenuDirection direction;
    bool at_once;                       /* not only as the finger is lifted: a list is there to be dragged */
    bool is_all;                        /* what was touched only leads there, and does nothing else */
    s8 lines;                           /* so much further down is there what was touched here */
} Way;

static bool is_way(Way *way, Way there, bool so)
{
    if (so) {
        *way = there;
    }
    return so;
}

static bool gear_way(s16 column, s16 line, Way *way)
{
    static const Area member = { 16, 16, 112, 64 }, worn = { 112, 72, 248, 128 };
    static const Area before_it_opens = { 16, 104, 112, 200 };
    enum { LIST_GOES_UP = -32 };
    const Way back = { .place = NO_HAND, .button = MENU_CANCEL }, on = { .place = NO_HAND, .button = MENU_CONFIRM };
    const Way to_list = { .place = NO_HAND, .button = MENU_CONFIRM, .at_once = true, .lines = LIST_GOES_UP };
    const Way to_members = { .place = NO_HAND, .button = MENU_CANCEL, .is_all = true };

    switch (menu_step) {
    case AT_GEAR_MEMBER:
        return is_way(way, on, within(worn, column, line));
    case AT_GEAR_PLACE:
        return is_way(way, to_members, within(member, column, line))
            || is_way(way, to_list, wearable_count != 0 && within(before_it_opens, column, line));
    case AT_GEAR_ITEM:
        return is_way(way, back, within(worn, column, line) || within(member, column, line));
    default:
        return false;
    }
}

static bool items_way(s16 column, s16 line, Way *way)
{
    static const Area words = { 16, 16, 240, 48 }, things = { 16, 80, 240, 208 };
    enum { SORT_FROM = 120 };
    const Way back = { .place = NO_HAND, .button = MENU_CANCEL };
    const Way to_things = { .place = place_groups[GROUP_BAG_WORDS].first, .button = MENU_CONFIRM,
                            .at_once = true };

    switch (step_meant()) {
    case AT_ITEMS_WORDS:
        return is_way(way, to_things, within(things, column, line));
    case AT_ITEMS_FIRST:                /* the other word is for the list itself */
        return is_way(way, back, column >= SORT_FROM && within(words, column, line));
    case AT_ITEMS_SECOND:
        return is_way(way, back, within(words, column, line));
    default:
        return false;
    }
}

static bool techs_way(s16 column, s16 line, Way *way)
{
    static const Area members = { 16, 16, 120, 160 }, techs = { 128, 48, 248, 160 };
    const Way back = { .place = NO_HAND, .button = MENU_CANCEL, .is_all = true };
    const Way to_list = { .place = NO_HAND, .button = MENU_CONFIRM, .at_once = true };

    switch (menu_step) {
    case AT_TECHS_MEMBER:
        return is_way(way, to_list, techs_listed != 0 && within(techs, column, line));
    case AT_TECHS_LIST:
    case AT_TECHS_TARGET:
        return is_way(way, back, within(members, column, line));
    default:
        return false;
    }
}

/* The window with the signs and the one with the choices. */
static bool settings_way(s16 column, s16 line, Way *way)
{
    static const Area signs = { 8, 16, SIGNS_RIGHT, 176 }, windows = { 8, 16, VALUES_RIGHT, 176 };
    const Way out = { .place = NO_HAND, .button = MENU_CONFIRM };
    const Way turn_to_own = { .place = PLACE_OWN_BUTTONS, .button = MENU_CONFIRM };
    const Way to_own = { .place = PLACE_OWN_BUTTONS, .direction = GOES_RIGHT };
    const Way keep_and_leave = { .place = NO_HAND, .direction = GOES_LEFT };
    bool on_own = controls_can_change() && within(own_buttons, column, line);

    switch (menu_step) {
    case SETTINGS_STEP_LINES:
        return is_way(way, out, (speed_chosen || colour_chosen) && (on_own || within(signs, column, line)))
            || is_way(way, game.settings.own_buttons ? to_own : turn_to_own, on_own);
    case SETTINGS_STEP_BUTTONS:
        return is_way(way, keep_and_leave, !on_own && within(windows, column, line));
    case SETTINGS_STEP_GAUGE:
        return is_way(way, out, !within(gauge_forms, column, line) && within(windows, column, line));
    default:
        return false;
    }
}

static bool shop_way(s16 column, s16 line, Way *way)
{
    static const Area words = { 8, 40, 96, 64 }, worn = { 112, 40, 248, 104 }, wearable = { 8, 48, 112, 152 };
    const Way back = { .place = NO_HAND, .button = MENU_CANCEL };
    const Way back_is_all = { .place = NO_HAND, .button = MENU_CANCEL, .is_all = true };
    const Way to_members = { .place = NO_HAND, .direction = GOES_DOWN };
    const Way to_list = { .place = NO_HAND, .button = MENU_CONFIRM, .at_once = true };
    bool on_members = shop_member_at(column, line) != NO_HAND;

    switch (menu_step) {
    case AT_SHOP_COMMAND:
        return is_way(way, to_members, on_members);
    case AT_SHOP_BUY:
    case AT_SHOP_SELL:
        return is_way(way, back, on_members) || is_way(way, back_is_all, within(words, column, line));
    case AT_SHOP_MEMBER:
        return is_way(way, back, within(words, column, line));
    case AT_SHOP_WORN:
        return is_way(way, to_list, wearable_count != 0 && within(wearable, column, line));
    case AT_SHOP_PUT_ON:
        return is_way(way, back, on_members || within(worn, column, line));
    default:
        return false;
    }
}

/* While it is asked with which finished game a new one begins, that window leads back to it. */
static bool files_way(s16 column, s16 line, Way *way)
{
    const Way back = { .place = NO_HAND, .button = MENU_CANCEL };

    return is_way(way, back, menu_step == AT_FILES_FINISHED && within(new_game_area, column, line));
}

/* The way to what is touched, if the present step has none of it. */
static bool find_way(s16 column, s16 line, Way *way)
{
    switch (menu_screen) {
    case SCREEN_EQUIPMENT:
        return gear_way(column, line, way);
    case SCREEN_ITEMS:
        return items_way(column, line, way);
    case SCREEN_TECHNIQUES:
        return techs_way(column, line, way);
    case SCREEN_SETTINGS:
        return settings_way(column, line, way);
    case SCREEN_SHOP:
        return shop_way(column, line, way);
    case SCREEN_FILES:
        return files_way(column, line, way);
    default:
        return false;
    }
}

/* Whether the finger is on something that the present step cannot reach. */
static bool goes_elsewhere(const StepTouch *step, bool lifted)
{
    enum { STAYS = 12 };
    bool no_swipe = step->swipe == SWIPE_NONE || finger.frames >= STAYS
        || (!finger_stays() && abs(finger_down()) > abs(finger_across()));
    Way way, from;

    if (finger.drags || finger.looks || finger.carries || !find_way(finger.column, finger.line, &way)
        || !find_way(finger.from_column, finger.from_line, &from)) {
        return false;
    }
    if (lifted || (way.at_once && no_swipe && errand.kind != ERRAND_TOUCH)) {
        keep_touch(finger.column, finger.line, lifted);
    }
    return true;
}

/* A step of the settings is two: the hand goes among the signs, or it is on the choices of one. */
static u8 stage_of_step(void)
{
    enum { ON_CHOICES = 0x80 };
    bool on_choices = in_step(SCREEN_SETTINGS, SETTINGS_STEP_LINES) && (speed_chosen || colour_chosen);

    return step_meant() | (on_choices ? ON_CHOICES : 0);
}

static void pursue_touch(const StepTouch *step)
{
    Way way;
    s16 column = errand.column, line = errand.line;

    if (!find_way(column, line, &way)) {
        bool ends = errand.ends && !(errand.leads_on && in_step(errand.screen, errand.step));

        errand.kind = ERRAND_NONE;
        if (ends) {
            tap_at(step, column, line);
        }
        return;
    }
    if (way.place != NO_HAND && menu_cursor != way.place) {
        lead(way.place);
        return;
    }
    if (errand.pressed_in == stage_of_step()) {     /* it did not lead there */
        errand.kind = ERRAND_NONE;
        return;
    }
    errand.pressed_in = stage_of_step();
    errand.line = (s16)(errand.line + way.lines);
    if (finger.on) {
        finger.shift = way.lines;
        finger.from_line = (s16)(finger.from_line + way.lines);
    }
    if (way.button != 0) {
        press(way.button);
    } else {
        push(way.direction, 0);
    }
    if (way.is_all) {
        errand.kind = ERRAND_NONE;
    }
}

/* ---- taking what the hand has been led to ---- */

/* There is something behind it: a member with no techniques, or a place for which there is nothing to wear, is only
   shown. */
static bool can_be_opened(void)
{
    if (in_step(SCREEN_TECHNIQUES, AT_TECHS_MEMBER)) {
        return techs_listed != 0;
    }
    if (in_step(SCREEN_EQUIPMENT, AT_GEAR_PLACE) || in_step(SCREEN_SHOP, AT_SHOP_WORN)) {
        return wearable_count != 0;
    }
    return true;
}

/* The step sees the hand at its new place before confirm is pressed there. */
static void pursue_take(void)
{
    Errand done = errand;

    if (done.kind == ERRAND_USE && in_step(SCREEN_ITEMS, AT_ITEMS_SECOND)) {
        press(MENU_CONFIRM);
        errand.kind = ERRAND_NONE;
        return;
    }
    if (!in_step(done.screen, done.step)) {
        errand.kind = ERRAND_NONE;
        return;
    }
    if (menu_cursor != done.value) {
        lead(done.value);
        return;
    }
    if (can_be_opened()) {
        press(MENU_CONFIRM);
    }
    if (done.leads_on) {
        keep_touch(done.column, done.line, true);
        errand.leads_on = true;
    } else if (done.kind != ERRAND_USE) {
        errand.kind = ERRAND_NONE;
    }
}

static void pursue_errand(const StepTouch *step)
{
    if (errand.left == 0 || menu_screen != errand.screen) {
        errand.kind = ERRAND_NONE;
        return;
    }
    errand.left--;
    switch (errand.kind) {
    case ERRAND_TAKE:
    case ERRAND_USE:
        pursue_take();
        break;
    case ERRAND_TOUCH:
        pursue_touch(step);
        break;
    case ERRAND_VALUE:
        pursue_value();
        break;
    case ERRAND_GAUGE:
        pursue_gauge();
        break;
    case ERRAND_KIND:
        pursue_kind();
        break;
    case ERRAND_PIECES:
        pursue_pieces();
        break;
    case ERRAND_MEMBER:
        pursue_member();
        break;
    case ERRAND_NEW_GAME:
        pursue_new_game();
        break;
    default:
        break;
    }
}

/* ---- lists ---- */

/* The list goes on by a row, as when the hand is pushed against its edge. */
static void push_list(GroupName group, bool down, int far)
{
    enum { TOO_FAR_TO_GLIDE = 2 };
    const PlaceGroup *is = &place_groups[group];
    unsigned columns = columns_of(group), first = is->first, count = is->count;
    unsigned column = (unsigned)menu_cursor >= first ? (menu_cursor - first) % columns : 0;

    menu_cursor = (u8)(first + (down ? count - columns : 0) + column);
    push(down ? GOES_DOWN : GOES_UP, PRESSED_EDGE);
    if (far > TOO_FAR_TO_GLIDE) {
        repeat_afresh = true;           /* the rows follow each other without gliding, to keep up with the finger */
    }
}

/* It takes some frames for a row, and what a quick finger leaves it to do it does afterwards. Then the hand comes back
   to where it was in the window. */
static void go_on_with_list(const StepTouch *step)
{
    enum { STANDS_STILL = 4 };
    GroupName group = list.group;
    bool is_here = group == group_of_step(step, 0) || group == group_of_step(step, 1);
    int now;

    if (!is_here) {
        list.on = false;
        return;
    }
    now = *place_groups[group].top;
    if (now != list.asked_at) {
        list.stands = 0;
    } else if (now != list.top && ++list.stands > STANDS_STILL) {
        list.top = (s16)now;
    }
    list.asked_at = (s16)now;
    if (now != list.top) {
        push_list(group, list.top > now, abs(list.top - now));
    } else if (!finger.on || !finger.drags) {
        list.on = false;
        if (list.home != NO_HAND && place_in_use(group, list.home)) {
            lead(list.home);
        }
    }
}

static void send_list(GroupName group, int top, u8 home)
{
    int end = list_end(group);

    top = top < 0 ? 0 : top > end ? end : top;
    if (!list.on || list.group != group) {
        list = (ListGoal){ .on = true, .group = (u8)group, .home = home, .asked_at = -1 };
    }
    list.top = (s16)top;
}

/* A finger that has stayed takes the hand along. At the first row in sight and at the last one the list goes on. */
static bool goes_on_at_edge(GroupName group)
{
    enum { EDGE = 4, FRAMES_A_ROW = 6, FRAMES_A_WINDOW = 20, ROW_LINES = 12 };
    const PlaceGroup *is = &place_groups[group];
    Area all = area_of_group(group);
    int way = finger.line < all.top + EDGE ? -1 : finger.line >= all.bottom - EDGE ? 1 : 0;
    int top, wait = is->high > ROW_LINES ? FRAMES_A_WINDOW : FRAMES_A_ROW;

    if (way == 0 || is->top == NULL || finger.column < all.left || finger.column >= all.right) {
        return false;
    }
    top = *is->top + way;
    if (top < 0 || top > list_end(group)) {
        return false;
    }
    if ((u8)(menu_frame_count - finger.scrolled) >= wait) {
        finger.scrolled = menu_frame_count;
        send_list(group, top, NO_HAND);
    }
    return true;
}

/* The hand goes along with the finger. Where a swipe may come it waits to see that this is none. */
static void lead_hand(const StepTouch *step, bool lifted)
{
    enum { STAYS = 8 };
    GroupName group;
    u8 place = place_at(step, finger.column, finger.line, &group);

    if (!lifted && step->swipe != SWIPE_NONE && finger.frames < STAYS) {
        return;
    }
    if (place == NO_HAND) {
        finger.stood_there = false;
        if (lifted && finger.carries) {
            press(MENU_CANCEL);
        }
        return;
    }
    finger.stood_there = finger.stood_there && (place == menu_cursor);
    if (lifted) {
        choose(step, group, place, finger.stood_there);
    } else if (!is_target(group) || !healing.for_all) {
        lead(place);
    }
}

static int rows_dragged(int lines, int high)
{
    return lines < 0 ? -((-lines + high / 2) / high) : (lines + high / 2) / high;
}

/* The list goes a row for each row the finger goes, and behind a quick finger as many again as are in sight. */
static void drag_list(const StepTouch *step, GroupName group, bool lifted)
{
    enum { BEGINS = 7, QUICK = 4, FEW_FRAMES = 20, LOOKS_AFTER = 12 };
    const PlaceGroup *is = &place_groups[group];
    int up = -finger_down(), rows = is->count / columns_of(group), top;

    if (!finger.drags && !finger.looks) {
        finger.drags = list_end(group) != 0 && abs(up) >= BEGINS && abs(up) >= abs(finger_across());
        finger.looks = !finger.drags && finger.frames >= LOOKS_AFTER;
    }
    if (finger.drags) {
        top = finger.origin + rows_dragged(up, is->high);
        if (lifted && finger.frames <= FEW_FRAMES && abs(up) >= QUICK * finger.frames) {
            top += up > 0 ? rows : -rows;
        }
        send_list(group, top, menu_cursor);
    } else if (finger.looks && !lifted && goes_on_at_edge(group)) {
        finger.stood_there = false;
    } else if (finger.looks || lifted) {
        lead_hand(step, lifted);
    }
}

/* ---- two that change places ---- */

/* The finger takes hold of what it came down on once it leaves it, or, where a list goes along with it, when it has
   stayed for a moment. True while it has done so and the next step has yet to come. */
static bool takes_hold(const StepTouch *step, bool lifted)
{
    enum { LEAVES = 10, MOMENT = 24 };
    bool bag = finger.group == GROUP_BAG, scrolls = list_end(finger.group) != 0;
    bool leaves = !bag && (abs(finger_across()) >= LEAVES || (!scrolls && abs(finger_down()) >= LEAVES));
    GroupName group;
    u8 place;

    if (!step->takes_hold || finger.drags) {
        return false;
    }
    if (finger.carries) {
        if (lifted && errand.kind == ERRAND_TAKE) {
            errand.leads_on = true;
            errand.column = finger.column;
            errand.line = finger.line;
        }
        return true;
    }
    if (lifted || !(leaves || (finger.frames >= MOMENT && finger_stays()))) {
        return false;
    }
    place = place_at(step, finger.from_column, finger.from_line, &group);
    if (place == NO_HAND) {
        return false;
    }
    finger.carries = true;
    begin_errand(ERRAND_TAKE, place);
    return true;
}

/* It is on its way to the second one. */
static void carry(const StepTouch *step, bool lifted)
{
    GroupName group = group_at(step, finger.column, finger.line);

    if (lifted || group == GROUP_NONE || !goes_on_at_edge(group)) {
        lead_hand(step, lifted);
    }
}

/* ---- once a frame ---- */

static bool swipes(const StepTouch *step)
{
    int way = step->swipe != SWIPE_NONE && !finger.drags && !finger.looks ? stroke(true) : 0;

    if (way == 0) {
        return false;
    }
    if (step->swipe == SWIPE_MEMBERS) {
        press(way > 0 ? MENU_PAGE_UP : MENU_PAGE_DOWN);
    } else {
        go_to_kind((u8)((tech_kind + TECH_KINDS + way) % TECH_KINDS));
    }
    finger.spent = true;
    return true;
}

/* What the finger does in a step that waits for the player. */
static void act(const StepTouch *step, bool lifted)
{
    begin_in_step(step);
    if (step->follows != NULL && step->follows(lifted)) {
        return;
    }
    if (swipes(step)) {
        return;
    }
    if (lifted && finger_stays() && step->tap != NULL && step->tap(finger.column, finger.line)) {
        return;
    }
    if (goes_elsewhere(step, lifted) || takes_hold(step, lifted)) {
        return;
    }
    if (finger.carries && step->puts) {
        carry(step, lifted);
    } else if (finger.group == GROUP_NONE) {
        if (lifted && step->beside != 0 && finger_stays()) {
            press(step->beside);
        }
    } else if (place_groups[finger.group].top != NULL) {
        drag_list(step, finger.group, lifted);
    } else {
        lead_hand(step, lifted);
    }
}

/* Two controls beside the picture do in the menus what no button of the pad does there: Move takes hold of the thing
   under the hand, and Done keeps the player's own buttons and leaves them. */
static void look_at_spots(void)
{
    Buttons now = pad_touched(0), pressed = now & (Buttons)~spots_before;

    spots_before = now;
    if ((pressed & BUTTON_Y) != 0 && in_step(SCREEN_ITEMS, AT_ITEMS_FIRST)) {
        press(MENU_CONFIRM);
    } else if ((pressed & BUTTON_A) != 0 && in_step(SCREEN_SETTINGS, SETTINGS_STEP_BUTTONS)) {
        push(GOES_LEFT, 0);
    }
}

bool MenuTouchHand(void)
{
    const StepTouch *step = step_touch();
    bool lifted = false, touched = follow_finger(&lifted);

    acted = false;
    if (step->here) {                   /* they stay as they are while one step makes way for another */
        spots_shown = spots_of(step);
    }
    look_at_spots();
    if (!step->here || acted) {
        return acted;
    }
    if (touched) {
        act(step, lifted);
    }
    if (!acted && errand.kind != ERRAND_NONE) {
        pursue_errand(step);
    }
    if (!acted && list.on) {
        go_on_with_list(step);
    }
    return acted;
}

/* ---- the table ---- */

#define SPOTS_BACK (SPOT_BIT(SPOT_BACK))
#define SPOTS_DEEP (SPOT_BIT(SPOT_BACK) | SPOT_BIT(SPOT_LEAVE))
#define SPOTS_MEMBERS (SPOT_BIT(SPOT_BEFORE) | SPOT_BIT(SPOT_AFTER))
#define SPOTS_CHOICE (SPOT_BIT(SPOT_LESS) | SPOT_BIT(SPOT_MORE))
#define SPOTS_PAGES (SPOT_BIT(SPOT_PAGE_UP) | SPOT_BIT(SPOT_PAGE_DOWN))
#define SPOTS_PIECES (SPOTS_DEEP | SPOTS_CHOICE | SPOT_BIT(SPOT_LESS_TEN) | SPOT_BIT(SPOT_MORE_TEN) \
                      | SPOT_BIT(SPOT_DONE))

static const StepTouch step_touches[MENU_SCREENS][TOUCH_STEPS] = {
    [SCREEN_MAIN] = {
        [AT_MAIN_CHOOSE] = { .here = true, .follows = main_follows, .spots = SPOTS_BACK }
    },
    [SCREEN_EQUIPMENT] = {
        [AT_GEAR_MEMBER] = { .here = true, .groups = { GROUP_GEAR_MEMBERS }, .spots = SPOTS_DEEP },
        [AT_GEAR_PLACE] = { .here = true, .groups = { GROUP_WORN }, .swipe = SWIPE_MEMBERS,
                            .spots = SPOTS_DEEP | SPOTS_MEMBERS },
        [AT_GEAR_ITEM] = { .here = true, .groups = { GROUP_WEARABLE }, .spots = SPOTS_DEEP | SPOTS_PAGES }
    },
    [SCREEN_ITEMS] = {
        [AT_ITEMS_WORDS] = { .here = true, .groups = { GROUP_BAG_WORDS }, .spots = SPOTS_DEEP },
        [AT_ITEMS_FIRST] = { .here = true, .groups = { GROUP_BAG }, .takes_hold = true,
                             .spots = SPOTS_DEEP | SPOTS_PAGES | SPOT_BIT(SPOT_MOVE) },
        [AT_ITEMS_SECOND] = { .here = true, .groups = { GROUP_BAG }, .puts = true, .spots = SPOTS_DEEP | SPOTS_PAGES },
        [AT_ITEMS_FACTS] = { .here = true, .beside = MENU_CANCEL, .spots = SPOTS_DEEP },
        [AT_ITEMS_TARGETS] = { .here = true, .groups = { GROUP_BAG_TARGETS }, .beside = MENU_CANCEL,
                               .spots = SPOTS_DEEP }
    },
    [SCREEN_TECHNIQUES] = {
        [AT_TECHS_MEMBER] = { .here = true, .groups = { GROUP_TECH_MEMBERS }, .swipe = SWIPE_KINDS, .tap = techs_tap,
                              .spots = SPOTS_DEEP },
        [AT_TECHS_LIST] = { .here = true, .groups = { GROUP_TECHS }, .swipe = SWIPE_KINDS, .tap = techs_tap,
                            .spots = SPOTS_DEEP | SPOTS_PAGES },
        [AT_TECHS_TARGET] = { .here = true, .groups = { GROUP_TECH_TARGETS }, .spots = SPOTS_DEEP }
    },
    [SCREEN_SETTINGS] = {
        [SETTINGS_STEP_LINES] = { .here = true, .groups = { GROUP_SETTING_SIGNS }, .follows = settings_follow,
                                  .tap = settings_tap, .spots = SPOTS_DEEP },
        [SETTINGS_STEP_BUTTONS] = { .here = true, .groups = { GROUP_OWN_BUTTONS }, .follows = own_buttons_follow,
                                    .tap = own_buttons_lead,
                                    .spots = SPOTS_DEEP | SPOT_BIT(SPOT_DONE) | SPOT_BIT(SPOT_MORE)
                                           | SPOT_BIT(SPOT_RESET) },
        [SETTINGS_STEP_GAUGE] = { .here = true, .follows = gauge_follows, .spots = SPOTS_DEEP | SPOTS_CHOICE }
    },
    [SCREEN_ORDER] = {
        [AT_ORDER_TAKE] = { .here = true, .groups = { GROUP_ACTIVE, GROUP_WAITING }, .takes_hold = true,
                            .spots = SPOTS_DEEP },
        [AT_ORDER_PUT] = { .here = true, .groups = { GROUP_ACTIVE, GROUP_WAITING }, .puts = true, .spots = SPOTS_DEEP }
    },
    [SCREEN_EXCHANGE] = {
        [AT_ORDER_TAKE] = { .here = true, .groups = { GROUP_ACTIVE, GROUP_WAITING }, .takes_hold = true,
                            .spots = SPOTS_BACK },
        [AT_ORDER_PUT] = { .here = true, .groups = { GROUP_ACTIVE, GROUP_WAITING }, .puts = true, .spots = SPOTS_BACK }
    },
    [SCREEN_SAVING] = {
        [AT_SAVE_SLOT] = { .here = true, .groups = { GROUP_SLOTS }, .spots = SPOTS_DEEP },
        [AT_SAVE_QUESTION] = { .here = true, .groups = { GROUP_SAVE_ANSWERS }, .spots = SPOTS_DEEP },
        [AT_SAVE_NOTICE] = { .here = true, .beside = MENU_CONFIRM, .spots = SPOT_BIT(SPOT_NEXT) }
    },
    [SCREEN_SAVE_ALONE] = {
        [AT_SAVE_SLOT] = { .here = true, .groups = { GROUP_SLOTS }, .spots = SPOTS_BACK },
        [AT_SAVE_QUESTION] = { .here = true, .groups = { GROUP_SAVE_ANSWERS }, .spots = SPOTS_BACK },
        [AT_SAVE_NOTICE] = { .here = true, .beside = MENU_CONFIRM, .spots = SPOT_BIT(SPOT_NEXT) }
    },
    [SCREEN_FILES] = {
        [AT_FILES_CHOOSE] = { .here = true, .groups = { GROUP_FILES }, .follows = files_follow, .tap = files_tap },
        [AT_FILES_FINISHED] = { .here = true, .groups = { GROUP_FILES }, .spots = SPOTS_BACK },
        [AT_FILES_DELETE] = { .here = true, .groups = { GROUP_DELETE_ANSWERS }, .spots = SPOTS_BACK }
    },
    [SCREEN_SHOP] = {
        [AT_SHOP_COMMAND] = { .here = true, .groups = { GROUP_SHOP_WORDS }, .spots = SPOTS_BACK },
        [AT_SHOP_BUY] = { .here = true, .groups = { GROUP_BUY }, .spots = SPOTS_DEEP | SPOTS_PAGES },
        [AT_SHOP_SELL] = { .here = true, .groups = { GROUP_SELL }, .spots = SPOTS_DEEP | SPOTS_PAGES },
        [AT_SHOP_SELL_COUNT] = { .here = true, .follows = pieces_follow, .spots = SPOTS_PIECES },
        [AT_SHOP_BUY_COUNT] = { .here = true, .follows = pieces_follow, .spots = SPOTS_PIECES },
        [AT_SHOP_MEMBER] = { .here = true, .groups = { GROUP_SHOP_MEMBERS }, .spots = SPOTS_DEEP },
        [AT_SHOP_WORN] = { .here = true, .groups = { GROUP_SHOP_WORN }, .swipe = SWIPE_MEMBERS, .tap = worn_tap,
                           .spots = SPOTS_DEEP | SPOTS_MEMBERS },
        [AT_SHOP_PUT_ON] = { .here = true, .groups = { GROUP_SHOP_WEARABLE }, .spots = SPOTS_DEEP | SPOTS_PAGES }
    },
    [SCREEN_NAMING] = {
        [AT_NAMING_LETTERS] = { .here = true, .follows = letters_follow,
                                .spots = SPOT_BIT(SPOT_ERASE) | SPOT_BIT(SPOT_DONE) },
        [AT_NAMING_MODE] = { .here = true, .groups = { GROUP_MODES } },
        [AT_NAMING_NOTICE] = { .here = true, .beside = MENU_CONFIRM, .spots = SPOT_BIT(SPOT_NEXT) }
    }
};

static const StepTouch *step_touch(void)
{
    static const StepTouch none;
    u8 step = step_meant();

    return menu_screen < MENU_SCREENS && step < TOUCH_STEPS ? &step_touches[menu_screen][step] : &none;
}

/* ---- what the controls beside the picture are to show ---- */

/* Those of the step, but for what there is no use for now, and with what goes by more than the step. */
static u64 spots_of(const StepTouch *step)
{
    u64 spots = step->spots;
    u8 members = menu_screen == SCREEN_SHOP ? shop_members_reached() : members_shown_count;

    if ((spots & SPOTS_PAGES) != 0 && list_end(group_of_step(step, 0)) == 0) {
        spots &= ~SPOTS_PAGES;
    }
    if ((spots & SPOTS_MEMBERS) != 0 && members < 2) {
        spots &= ~SPOTS_MEMBERS;
    }
    if (in_step(SCREEN_SETTINGS, SETTINGS_STEP_LINES) && (speed_chosen || colour_chosen)) {
        spots |= SPOTS_CHOICE;
    }
    if (in_step(SCREEN_FILES, AT_FILES_CHOOSE) && menu_cursor < SAVED_PLACES && save_places_used[menu_cursor]) {
        spots |= SPOT_BIT(SPOT_DELETE);
    }
    if (in_step(SCREEN_NAMING, AT_NAMING_LETTERS)) {
        spots |= typing_needs_keyboard() ? SPOT_BIT(SPOT_TYPE) : 0;
    }
    return spots;
}

TouchGame MenuTouchGame(void)
{
    enum { WINDOWS_END = 216, ENOUGH = 32 };
    int end = picture_last_line() + 1;
    bool free = end - WINDOWS_END >= ENOUGH;

    if (!menu_open) {
        return (TouchGame){ .layout = TOUCH_WATCH, .may_pass = true };
    }
    return (TouchGame){
        .layout = TOUCH_MENU, .spots = spots_shown,
        .done_confirms = !in_step(SCREEN_NAMING, AT_NAMING_LETTERS),
        .free_from = (s16)(free ? WINDOWS_END : 0), .free_to = (s16)(free ? end : 0)
    };
}
