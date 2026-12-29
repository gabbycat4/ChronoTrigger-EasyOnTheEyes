/*
 * field_view.c: what the picture shows of a place round what the original's screen showed of it.
 *
 * The picture is filled with the place, as far as the place goes: its edges are the limits that the view is held in,
 * which scripts can change, and what may be seen past them by map_sides.c. Near an edge the picture stops there, while
 * the game's own screen goes on inside it to where the original stopped. A place smaller than the picture stands in its
 * middle, and past it is black. So nothing comes or goes at the edges but by scrolling, and nothing is seen that the
 * place does not have.
 *
 * What the original's screen shows is always there, whatever a script makes of the view.
 *
 * Across and down are alike, so it is worked out for one way at a time.
 */
#include "field/field_map.h"

typedef enum { ACROSS, DOWN } Way;

/* The columns or lines that the picture has, and how many of them the original's screen has, from 0 on. */
typedef struct Reach { int first, last, own; } Reach;

static Reach reach(Way way)
{
    if (way == ACROSS) {
        return (Reach){ picture_first_column(), picture_last_column(), SCREEN_WIDTH };
    }
    return (Reach){ picture_first_line(), picture_last_line(), SCREEN_LINES };
}

/* The dot of layer 1 in the screen's first column or on its first line. */
static int own_dot(Way way)
{
    return way == ACROSS ? field_screen.scroll_x[LAYER_1] : field_screen.scroll_y[LAYER_1] + 1;
}

ViewBounds FieldViewBounds(void)
{
    int left = 0, right = 0;
    ViewBounds bounds;

    MapSidesOpen(&left, &right);
    if (MapRoomStands() && left == 0 && right == 0) {   /* there is dark on either side, however far */
        bounds.left = own_dot(ACROSS) + picture_first_column();
        bounds.right = own_dot(ACROSS) + picture_last_column() + 1;
        bounds.top = field_map.limits.top * TILE_DOTS;
        bounds.bottom = (field_map.limits.bottom + 1) * TILE_DOTS;
        return bounds;
    }
    bounds.left = field_map.limits.left * TILE_DOTS - left;
    bounds.right = (field_map.limits.right + 1) * TILE_DOTS + right;
    bounds.top = field_map.limits.top * TILE_DOTS;
    bounds.bottom = (field_map.limits.bottom + 1) * TILE_DOTS;
    return bounds;
}

/* How far the screen stands from its place in the picture, so that the picture ends where the place does. */
static int find_slide(Way way, int first, int end)
{
    Reach seen = reach(way);
    int size = seen.last - seen.first + 1;
    int here = own_dot(way) + seen.first;
    int wanted, slide, most;

    if (size >= end - first) {
        wanted = first - (size - (end - first)) / 2;
    } else if (here < first) {
        wanted = first;
    } else {
        wanted = here > end - size ? end - size : here;
    }
    slide = here - wanted;
    if (slide < seen.first) {
        return seen.first;
    }
    most = seen.last + 1 - seen.own;
    if (way == DOWN) {
        most++;                 /* the last line of the original's screen, which was dark there, can be the first one past
                                   the place, where another room begins */
    }
    return slide > most ? most : slide;
}

/* The columns or lines of the picture that show the place. */
static void find_cut(Way way, int slide, int first, int end, s16 *cut_first, s16 *cut_last)
{
    Reach seen = reach(way);
    int corner = own_dot(way) - slide;          /* the dot in the picture's column or on its line 0 */
    int from = first - corner, to = end - 1 - corner;

    from = from > slide ? slide : from;
    to = to < slide + seen.own - 1 ? slide + seen.own - 1 : to;
    *cut_first = (s16)(from < seen.first ? seen.first : from);
    *cut_last = (s16)(to > seen.last ? seen.last : to);
}

void FieldViewFit(void)
{
    ViewBounds bounds;

    MapSidesFit();
    MapRoomsFit();
    bounds = FieldViewBounds();
    field_slide_x = (s16)find_slide(ACROSS, bounds.left, bounds.right);
    field_slide_y = (s16)find_slide(DOWN, bounds.top, bounds.bottom);
    find_cut(ACROSS, field_slide_x, bounds.left, bounds.right, &field_cut.left, &field_cut.right);
    find_cut(DOWN, field_slide_y, bounds.top, bounds.bottom, &field_cut.top, &field_cut.foot);
}

/* The dot of layer 1 in the picture's column or on its line 0. */
static int corner_of(Way way) { return own_dot(way) - (way == ACROSS ? field_slide_x : field_slide_y); }

int FieldEaseWithin(bool across, int ease)
{
    enum { DOT = 256 };
    Way way = across ? ACROSS : DOWN;
    ViewBounds bounds = FieldViewBounds();
    Reach seen = reach(way);
    int first = across ? bounds.left : bounds.top, end = across ? bounds.right : bounds.bottom;
    int corner = corner_of(way), least = first - seen.first, most = end - 1 - seen.last;

    least = ((least < corner ? least : corner) - corner) * DOT;
    most = ((most > corner ? most : corner) - corner) * DOT;
    return ease < least ? least : ease > most ? most : ease;
}

/* find_cut for the camera that is shown, less what it has found for the game's. */
static void ease_cut(Way way, int first, int end, int ease, const s16 *cut_first, const s16 *cut_last, s16 *more_first,
                     s16 *more_last)
{
    enum { DOT = 256 };
    Reach seen = reach(way);
    int slide = (way == ACROSS ? field_slide_x : field_slide_y) * DOT - ease, corner = corner_of(way) * DOT + ease;
    int from = first * DOT - corner, to = (end - 1) * DOT - corner;

    from = from > slide ? slide : from;
    to = to < slide + (seen.own - 1) * DOT ? slide + (seen.own - 1) * DOT : to;
    from = from < seen.first * DOT ? seen.first * DOT : from;
    to = to > seen.last * DOT ? seen.last * DOT : to;
    *more_first = (s16)(from - *cut_first * DOT);
    *more_last = (s16)(to - *cut_last * DOT);
}

void FieldCutEase(void)
{
    ViewBounds bounds = FieldViewBounds();

    ease_cut(ACROSS, bounds.left, bounds.right, field_ease.x, &field_cut.left, &field_cut.right, &field_ease.cut.left,
             &field_ease.cut.right);
    ease_cut(DOWN, bounds.top, bounds.bottom, field_ease.y, &field_cut.top, &field_cut.foot, &field_ease.cut.top,
             &field_ease.cut.foot);
}

/* A backdrop of half speed goes half as far as the picture does, as it does with the view. */
static int layer_slide(int layer, int slide)
{
    const MapLayer *of = &field_map.layers[layer];

    if (of->on_its_own) {
        return 0;
    }
    return of->half_speed ? slide / 2 : slide;
}

int FieldLayerSlideX(int layer) { return layer_slide(layer, field_slide_x); }
int FieldLayerSlideY(int layer) { return layer_slide(layer, field_slide_y); }

bool FieldInPlace(int x)
{
    int left, right, dot = own_dot(ACROSS) + x;

    MapSidesOpen(&left, &right);
    return (left == 0 || dot >= field_map.limits.left * TILE_DOTS)
           && (right == 0 || dot < (field_map.limits.right + 1) * TILE_DOTS);
}

bool FieldInPicture(int x, int y, int width, int height)
{
    if (!FieldInPlace(x + width / 2) || MapRoomHides(x + width / 2, y + height / 2)) {
        return false;
    }
    x += field_slide_x;
    y += field_slide_y;
    return x + width > field_cut.left && x <= field_cut.right && y + height > field_cut.top && y <= field_cut.foot;
}
