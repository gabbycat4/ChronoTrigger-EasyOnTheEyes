/* place_setup.c: setting up a place: the field's state at the start, what the place's record says to load, the first
   picture of its map, and the fade in. */
#include <string.h>

#include "field/field.h"
#include "field/field_colours.h"
#include "field/field_events.h"
#include "field/field_frame.h"
#include "system/state.h"

const PlaceRecord *place_record;
STATE_LINK(place_record);

/*
 * @routine C0:092B FieldFindRecord
 * WHAT IT DOES: Finds the record of the place that game.arrival names.
 */
void FieldFindRecord(void)
{
    place_record = &place_records[game.arrival.place % PLACES];
}

/*
 * @routine C0:00F4 FieldLoadPlace
 * WHAT IT DOES: Loads everything a place needs: its record, music, tiles, colours, map and script.
 */
void FieldLoadPlace(void)
{
    FieldFindRecord();
    FieldStartMusic();
    FieldLoadTileGraphics();
    MapLoadLayer3Tiles();
    MapLoadColours();
    MapClearLayerState();
    MapLayersLoad();
    EventLoadScript();
    FieldLoadTileAnimations();
    FieldLoadPaletteAnimations();
}

static void reset_party(void)
{
    memset(field_party.members, NO_OBJECT, sizeof field_party.members);
    memset(field_party.characters, NO_OBJECT, sizeof field_party.characters);
    memcpy(field_party.known, game.march, sizeof field_party.known);
    field_party.talk = field_party.large_object = NO_OBJECT;
    field_party.placed = 0;
    field_party.gather_command = field_party.push_under_way = false;
    field_party.player_control = true;
    field_party.still_frames = 0;
    field_party.long_still = false;
}

static void reset_screen(void)
{
    field_screen.brightness = 0;
    field_screen.tint = (Tint){ 0 };
    field_screen.unmixed = REGION_NEVER;
    field_screen.shake_x = field_screen.shake_y = 0;
    field_map.shakes = false;
    field_map.scrolls = true;
    field_map.layer_3_given_up = false;
    field_view_align = 0;
    field_effect = (FieldEffect){ .number = EFFECT_NONE };
    credits = (Credits){ 0 };
    screen_colours[0] = 0;
    field_sprite_count = 0;
}

static void reset_dialogue(void)
{
    dialogue.step = DIALOGUE_NONE;
    dialogue.place = 0;
    dialogue.place_wanted = DIALOGUE_BY_GAME;
    dialogue.open_lines = 0;
    dialogue.list = NO_DIALOGUE_LIST;
    dialogue.own_text = false;
    dialogue.speaker = 0;
    dialogue.wait = 0;
    dialogue.choice = CHOICE_NONE;
    dialogue.hand_line = NO_HAND;
}

/*
 * @routine C0:0B86 FieldResetState
 * WHAT IT DOES: Puts the field's own state back to its starting values before a place is loaded: a dark screen, no
 *   window, no effect, no request, nobody there, the player in control, and the usual sounds for doors, chests and
 *   battles.
 * HOW: Where the party comes in is kept first: the end of a battle can send it back there.
 */
void FieldResetState(void)
{
    enum { DOOR_SOUND = 0x53, CHEST_SOUND = 0x65, BATTLE_SONG = 0x45 };

    game.entered = game.arrival;
    field_leaves = (FieldLeaves){ .way = WAY_NONE };
    field_requests = (FieldRequests){ 0 };
    menu_forbidden = pause_forbidden = false;
    brightness_fade.goes_on = tint_fade.goes_on = false;
    map_copy.parts = 0;
    script_action_pressed = script_pad_pressed = 0;
    walk_step.leader_height = 1;
    field_doors.door_sound = DOOR_SOUND;
    field_doors.chest_sound = CHEST_SOUND;
    battle_song = BATTLE_SONG;
    battle_request.setup = 0;
    palette_numbers_stay = false;
    field_random_index = game.time.frames;
    reset_party();
    reset_screen();
    reset_dialogue();
    FieldCameraForget();
}

/*
 * @routine C0:0A50 FieldDrawMap
 * WHAT IT DOES: Draws the whole map for the first time, all its layers, and sets the view and the layers
 *   that are shown. The mixing of colours stays as MapLayersLoad or a script since has set it.
 */
static void draw_map(void)
{
    MapTreasuresPlane();
    field_screen.main = field_map.main;
    field_screen.sub = field_map.sub;
    MapPlacePicture();
    MapDrawAll();
}

/*
 * @routine C0:286C FieldBuildPicture, C0:0B28 FieldStartPicture
 * WHAT IT DOES: Builds the complete picture of the field while it is still dark: opened doors, the map, the objects and
 *   their sprites, and what the dialogue window is made of.
 */
static void build_picture(void)
{
    FieldReopenDoors();
    draw_map();
    ObjectPalettesFree();
    ObjectListsClear();
    ObjectStatesClear();
    ObjectsShowAtStart();
    WindowLoadFrameTiles();
    MapLoadWindowColours();
    FieldMakeWindowFrame();
    WindowClearLetters();
    FieldMakeLetterMap();
    FieldLoadSmallSprites();
    WindowLoadPointerTiles();
    FieldTakeScreen();
}

/* One step brighter; the map scrolls as if the player had no control. */
static void brighten(void)
{
    bool control = field_party.player_control;

    field_screen.brightness++;
    field_party.player_control = false;
    MapWalkAndScroll();
    field_party.player_control = control;
}

/* The picture is built and gets a step brighter in each frame up to its full brightness, unless no_fade_in keeps it
   dark. The game's clock runs again then. */
static Flow show(bool objects_move)
{
    enum { BUILD, BRIGHTEN, THERE };
    enum { FULL_BRIGHTNESS = 15 };
    FlowStep *step = FLOW_ENTER_PLAIN();

    switch (step->at) {
    case BUILD:
        build_picture();
        step->at = no_fade_in ? THERE : BRIGHTEN;
        return FieldFrameEnds();
    case BRIGHTEN:
        brighten();
        if (objects_move) {
            FieldRunObjects();
        } else {
            FieldMoveColours();
        }
        if (field_leaves.way != WAY_NONE && field_leaves.way != WAY_MOVIE) {
            break;                      /* a script leaves the place already */
        }
        if (field_screen.brightness >= FULL_BRIGHTNESS) {
            step->at = THERE;
        }
        return FieldFrameEnds();
    default:
        break;
    }
    no_fade_in = false;
    play_time_stopped = false;
    return flow_done();
}

/*
 * @routine C0:2824 FieldShowAgain
 * WHAT IT DOES: Shows the map again after a menu: it fades in while the objects stand still.
 */
Flow FieldShowAgain(void)
{
    return show(false);
}

/*
 * @routine C0:2848 FieldShowPlace
 * WHAT IT DOES: Shows a place that was just entered: it fades in while the objects already act.
 */
Flow FieldShowPlace(void)
{
    return show(true);
}
