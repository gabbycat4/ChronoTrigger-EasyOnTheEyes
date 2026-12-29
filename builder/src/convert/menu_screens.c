/* menu_screens.c: what the menus' screens are laid out by (src/data/menu_screens_tables.h): the lists of window commands with
 * all that they lead to, which are values from line to line, the places of the hand, the mixing of the layers and the shading,
 * and the menus' own texts (menu_screens.py).
 *
 * The lists lie in the bank of the menus' data. A command is its number and a record whose length a table has. The places of
 * tiles and of tables in the work RAM become columns, rows and kinds here. */
#include "menu_screens.h"

enum { BANK = 0xFF0000 };

/* The lists, in the order of enum MenuList. */
enum { FACTS = 0x10000 };         /* FACTS + n: the place is the table's of what the shop says of a kind of gear */
static const int lists_at[][2] = {
    { 0xBD2E, 0xBB52 }, { 0xBD51, 0xBB75 },                         /* MAIN_CHOICES, MAIN_CHOSEN */
    { 0xBD74, 0xBB98 }, { 0xBDCD, 0xBBF1 }, { 0xBDEF, 0xBC13 },     /* EQUIP_PANEL, EQUIP_SCREEN, EQUIP_BACK */
    { 0xBE0E, 0xBC32 }, { 0xBE15, 0xBC39 }, { 0xBE1C, 0xBC40 },     /* MEMBER_WINDOW, EMPTY_WINDOW, EQUIP_VALUES */
    { 0xBE26, 0xBC4A }, { 0xBE5B, 0xBC7F }, { 0xBE6D, 0xBC91 },     /* EQUIP_ONE_MEMBER, EQUIP_MEMBERS, EQUIP_PLACES */
    { 0xBEA4, 0xBCC8 }, { 0xBEBD, 0xBCE1 }, { 0xBEE2, 0xBD06 },     /* EQUIP_LIST_GLIDES, EQUIP_PLACES_AGAIN, EQUIP_COMPARED */
    { 0xBEEC, 0xBD10 },                                             /* EQUIP_LIST */
    { 0xBF05, 0xBD29 }, { 0xBF48, 0xBD6C }, { 0xBF7B, 0xBD9F },     /* ORDER, ACTIVE_ALONE, ORDER_CHOOSE */
    { 0xBFA0, 0xBDC4 }, { 0xBFDA, 0xBDFE }, { 0xC01F, 0xBE43 },     /* TECH_SCREEN, TECH_CHOOSE, TECH_MEMBER_PANEL */
    { 0xC026, 0xBE4A }, { 0xC030, 0xBE54 }, { 0xC037, 0xBE5B },     /* TECH_MARKED, TECH_EMPTY_PANEL, TECH_CLOSED */
    { 0xC042, 0xBE66 }, { 0xC056, 0xBE7A },                         /* TECH_CHOOSE_LAYERS, TECH_TARGET */
    { 0xC05D, 0xBE81 }, { 0xC0A6, 0xBECA }, { 0xC0D5, 0xBEF9 },     /* ITEM_PANEL, ITEM_SCREEN, ITEM_FACTS */
    { 0xC0E4, 0xBF23 },                                             /* ITEM_MEMBERS */
    { 0xC0ED, 0xBF2C }, { 0xC138, 0xBF77 }, { 0xC15E, 0xBF9D },     /* SLOTS, SAVE_CHOOSE, SLOT_NUMBERS */
    { 0xC168, 0xBFA7 }, { 0xC16F, 0xBFAE }, { 0xC191, 0xBFD0 },     /* SLOT_MEMBER, SAVE_QUESTION, QUESTION_DONE */
    { 0xC322, 0xC161 }, { 0xC36B, 0xC1AA }, { 0xC391, 0xC1DA },     /* FILES, FILES_FINISHED, FILE_DELETE */
    { 0xC19C, 0xBFDB }, { 0xC1B9, 0xBFF8 }, { 0xC1F6, 0xC035 },     /* SETTINGS_TEXTS, SETTINGS_WINDOWS, SETTINGS_CHOOSE */
    { 0xC213, 0xC052 }, { 0xC2B0, 0xC0EF }, { 0xC2C1, 0xC100 },     /* SHOP, SHOP_COMMANDS, SHOP_BUY */
    { 0xC2CB, 0xC10A }, { 0xC2D5, 0xC114 }, { 0xC2DE, 0xC11D },     /* SHOP_SELL, SHOP_MEMBERS, SHOP_COUNT */
    { 0xC309, 0xC148 }, { 0xC318, 0xC157 },                         /* SHOP_EQUIPMENT, SHOP_COMPARED */
    { FACTS + 0, FACTS + 0 }, { FACTS + 1, FACTS + 1 },             /* SHOP_FACTS_WEAPON, SHOP_FACTS_ARMOUR */
    { FACTS + 2, FACTS + 2 }, { FACTS + 3, FACTS + 3 },             /* SHOP_FACTS_HELMET, SHOP_FACTS_ACCESSORY */
    { FACTS + 4, FACTS + 4 },                                       /* SHOP_FACTS_OTHER */
    { 0xC3BC, 0xC205 }, { 0xC41F, 0xC268 }, { 0xC429, 0xC272 },     /* NAME, NAME_ENTERED, MODE */
};

/* enum MenuCommandKind */
enum {
    FILL, COPY, WINDOW, FRAME, INSIDE, SWAP, TEXT, PLACE, LINES, KEPT, KEPT_BEFORE, KEPT_EDGES, HANDS, MIX, SHADING,
};

/* How the values of a run lie: how many, and the bytes of each. None: they lie elsewhere. */
typedef struct Form { int values, bytes; } Form;
static const Form elsewhere = { 0, 0 }, one_word = { 1, 2 }, four_bytes = { 4, 1 };

/* enum MenuLineKind, by how the channel works and which register it feeds, with how the values lie in a run */
static const struct LineKind { u8 how, reg, kind; Form form; } line_kinds[] = {
    { 0x02, 0x0D, 1, { 1, 2 } }, { 0x02, 0x0E, 2, { 1, 2 } }, { 0x02, 0x0F, 3, { 1, 2 } }, { 0x02, 0x10, 4, { 1, 2 } },
    { 0x42, 0x11, 5, { 0, 0 } }, { 0x02, 0x12, 6, { 1, 2 } }, { 0x03, 0x0D, 7, { 2, 2 } }, { 0x00, 0x05, 8, { 1, 1 } },
    { 0x00, 0x2C, 9, { 1, 1 } }, { 0x04, 0x26, 10, { 4, 1 } }, { 0x00, 0x29, 11, { 1, 1 } }, { 0x40, 0x31, 12, { 0, 0 } },
    { 0x01, 0x31, 13, { 2, 1 } },
};
enum { LINE_MODE = 8, LINE_MATHS_LIGHT = 13 };
enum { RUNS_MOST = 24, SHADES_MOST = 12, MIX_BYTES = 18, HAND_BYTES = 6 };
enum { RUN_LIST_BYTES = 2 + RUNS_MOST * 10, SHADING_BYTES = 1 + SHADES_MOST * 2 };
enum { ZEROS_BEHIND = 8 };                      /* behind every table that is read */

typedef struct Command {
    int kind, look, design, how, column, row, width, height, from_column, from_row, tile, number;
} Command;

typedef struct Lists {
    const Rom *rom;
    struct { Command *p; int n, room; } commands;
    Blocks runs, mixes, shades;                 /* as the records of their sections; one that is there is not made again */
    Bytes hands;
} Lists;

/* The channel that feeds a register from line to line, as the last command 12 set it up. */
typedef struct Channel { bool there; int number, kind; Form form; } Channel;

/* A table of runs: so many lines, and their value. With bit 7 each line has a value of its own; where the values lie
 * elsewhere that is one of the values of menu_line_table a line. */
static int run_list(Lists *l, const u8 *raw, size_t bytes, Form form, int kind)
{
    Bytes rows = { 0 }, record = { 0 };
    int runs = 0, i;
    size_t at = 0;

    while (at < bytes && raw[at]) {
        int lines = raw[at++], values[4] = { 0 };

        put_u8(&rows, form.values ? lines : lines & 0x7F);
        put_u8(&rows, form.values ? 0 : lines >> 7);
        if (form.values && lines & 0x80) {
            fail("a value for each line");
        }
        if (at + (size_t)(form.values * form.bytes) > bytes) {
            fail("a table of the menus has no end");
        }
        for (i = 0; i < form.values; i++) {
            values[i] = form.bytes == 2 ? (int)le16(raw + at) : raw[at];
            at += (size_t)form.bytes;
        }
        if (!form.values) {
            at += 2;
        }
        if (form.values && kind == LINE_MODE) {
            values[0] &= 7;
        }
        if (form.values && kind == LINE_MATHS_LIGHT) {
            if ((values[1] & 0xE0) != 0xE0) {
                fail("light of one colour");
            }
            values[1] &= 0x1F;
        }
        for (i = 0; i < 4; i++) {
            put_u16(&rows, values[i]);
        }
        runs++;
    }
    if (runs > RUNS_MOST) {
        fail("too many runs");
    }
    put_u8(&record, runs);
    put_zeros(&record, 1);
    put_bytes(&record, rows.p, rows.n);
    put_zeros(&record, RUN_LIST_BYTES - record.n);
    return block_number(&l->runs, record.p, record.n);
}

/* The highest place that one of the tables leads to. The last may be cut short. */
static int leads_to(const u8 *raw, int bytes, int number)
{
    int most = 0, i;

    for (i = number * HAND_BYTES + 2; i < MIN(number * HAND_BYTES + HAND_BYTES, bytes); i++) {
        most = MAX(most, raw[i] & 0x7F);
    }
    return most;
}

/* Six bytes a place: across, down, and where up, down, left and right lead. Those behind the last that anything leads to are
 * not places: the tables were copied longer than they are. */
static void hand_places(Lists *l, const u8 *raw, int bytes, Command *row)
{
    int count = (bytes + HAND_BYTES - 1) / HAND_BYTES, last = 0, n;

    for (n = 0; n < count && n <= last; n++) {
        last = MAX(last, leads_to(raw, bytes, n));
    }
    /* places that nothing leads to, but that the screen begins on */
    while (last + 1 < count && leads_to(raw, bytes, last + 1) < count && raw[(last + 1) * HAND_BYTES + 1] >= 0x17) {
        last++;
    }
    row->number = (int)(l->hands.n / HAND_BYTES);
    row->width = MIN(last + 1, count);
    if (row->width * HAND_BYTES > bytes) {
        fail("a place of the hand is cut short");
    }
    put_bytes(&l->hands, raw, (size_t)(row->width * HAND_BYTES));
}

/* The picture unit's registers from $2123 to $2132. */
static int mix(Lists *l, const u8 *raw, size_t bytes)
{
    u8 record[MIX_BYTES] = { 0 };
    int n;

    if (bytes < 16 || raw[15] != 0xE0 || raw[13] & 0xCD) {
        fail("another mix");
    }
    for (n = 0; n < 6; n++) {                   /* a layer's use of the two windows */
        int bits = raw[n >> 1] >> (n % 2 * 4) & 15, how = n < 4 ? raw[7] >> (n * 2) & 3 : raw[8] >> ((n - 4) * 2) & 3;

        record[n] = (u8)((bits >> 1 & 1) | (bits & 1) << 1 | (bits >> 3 & 1) << 2 | (bits >> 2 & 1) << 3 | how << 4);
    }
    memcpy(record + 6, raw + 3, 4);
    memcpy(record + 10, raw + 9, 4);
    record[14] = raw[13] >> 4 & 3;
    record[15] = raw[13] >> 1 & 1;
    record[16] = raw[14];
    return block_number(&l->mixes, record, sizeof record);
}

static int shading(Lists *l, const u8 *raw, size_t bytes)
{
    u8 record[SHADING_BYTES] = { 0 };
    size_t at;

    for (at = 0; at < bytes && !(raw[at] & 0x80); at += 2) {
        if (record[0] == SHADES_MOST || at + 2 > bytes) {
            fail("too many steps of shading");
        }
        memcpy(record + 1 + at, raw + at, 2);
        record[0]++;
    }
    return block_number(&l->shades, record, sizeof record);
}

/* Commands 10 and 14: a table copied to where the last command said. */
static void bytes_command(Lists *l, int to, const Channel *channel, u32 place)
{
    const Rom *rom = l->rom;
    int count = rom_u8(rom, BANK | place);
    size_t bytes = (size_t)count + ZEROS_BEHIND;
    u8 *raw = NEW(u8, bytes);
    Command row = { 0 };

    memcpy(raw, rom_bytes(rom, (BANK | place) + 1, (size_t)count), (size_t)count);
    if (channel->there) {
        row.kind = LINES;
        row.column = channel->number;
        row.row = channel->kind;
        row.number = run_list(l, raw, bytes, channel->form, channel->kind);
    } else if (to == 0x9380) {
        row.kind = HANDS;
        hand_places(l, raw, count, &row);
    } else if (to == 0x9680) {
        row.kind = MIX;
        row.number = mix(l, raw, bytes);
    } else if (to == 0x9D99) {
        row.kind = SHADING;
        row.number = shading(l, raw, bytes);
    } else if (to == 0x969A || to == 0x9710) {
        /* The second is also where the marks of the saved games lie, which are of another kind. */
        bool marks = place == (u32)VER(rom, 0xBB68, 0xB98C) || place == (u32)VER(rom, 0xBB76, 0xB99A);

        row.kind = to == 0x969A ? KEPT : KEPT_BEFORE;
        row.number = run_list(l, raw, bytes, marks ? elsewhere : one_word, 0);
    } else if (to == 0x9750) {
        row.kind = KEPT_EDGES;
        row.number = run_list(l, raw, bytes, four_bytes, 0);
    } else if (to == 0x4E00) {
        return;                 /* a stray: a table that was meant for a channel, over tiles that are never seen */
    } else {
        fail("a table to %04X", (unsigned)to);
    }
    *ADD(&l->commands) = row;
}

static Channel channel_of(const u8 *d)
{
    int i;

    for (i = 0; i < COUNT(line_kinds); i++) {
        if (line_kinds[i].how == d[2] && line_kinds[i].reg == d[3]) {
            return (Channel){ true, d[0] >> 4 & 7, line_kinds[i].kind, line_kinds[i].form };
        }
    }
    fail("a channel of the kind %02X to %02X", (unsigned)d[2], (unsigned)d[3]);
}

/* One list, whose commands go behind those that are there. */
static void add_list(Lists *l, u32 place)
{
    const Rom *rom = l->rom;
    const u32 lengths = BANK | (u32)VER(rom, 0xBD18, 0xBB3C);   /* by the command's number: the bytes of its record, less one */
    u32 at = BANK | place;
    int to = -1, command;
    Channel channel = { 0 };

    while (!((command = rom_u8(rom, at)) & 0x80)) {
        size_t size = (size_t)rom_u8(rom, lengths + (u32)command) + 1;
        u8 d[256] = { 0 };
        int word;
        Command row = { .kind = -1 };

        memcpy(d, rom_bytes(rom, at + 1, size), size);
        at += (u32)size + 1;
        word = (int)le16(d);
        switch (command) {
        case 0:
            row.kind = FILL;
            row.number = word / 2;
            row.tile = (int)le16(d + 2) & 0x3FF;
            row.look = d[3] & 0xFC;
            break;
        case 2:
        case 16:
            row = (Command){ .kind = command == 2 ? COPY : SWAP, .from_column = d[0], .from_row = d[1], .column = d[2],
                             .row = d[3], .width = d[4], .height = d[5] };
            break;
        case 4:
        case 18:
        case 20:
            row = (Command){ .kind = command == 4 ? WINDOW : command == 18 ? FRAME : INSIDE, .design = d[0], .look = d[1],
                             .column = d[2], .row = d[3], .width = d[4], .height = d[5] };
            break;
        case 6:
            row = (Command){ .kind = TEXT, .number = word, .column = d[2], .row = d[3], .how = d[4] };
            break;
        case 8:
            to = word;
            channel.there = false;
            if (0x2E00 <= word && word < 0x5E00) {
                row.kind = PLACE;
                row.number = (word - 0x2E00) / 2;
            }
            break;
        case 12:
            channel = channel_of(d);
            break;
        case 10:
        case 14:
            bytes_command(l, to, &channel, (u32)word);
            channel.there = false;
            break;
        default:
            fail("command %d", command);
        }
        if (row.kind >= 0) {
            *ADD(&l->commands) = row;
        }
        if (command == 12 && rom_u8(rom, at) != 10 && rom_u8(rom, at) != 14) {
            static const u8 nothing[ZEROS_BEHIND];
            /* The screen fills the table in itself: the channel alone is set up. */
            Command alone = { .kind = LINES, .column = channel.number, .row = channel.kind,
                              .number = run_list(l, nothing, sizeof nothing, one_word, 0) };

            *ADD(&l->commands) = alone;
            channel.there = false;
        }
    }
}

/* ---- the texts ---- */

enum { TEXTS = 64 };
enum { END, NEW_LINE, GO_TO, NUMBER, INSERT, NAME, PALETTE, SIGN, BLANKS, MODE, LOOK, HEX, BELOW };

/* enum MenuValue, by where the original has the value. */
static const u16 values_at[] = {
    0x9AE0, 0x9AA2, 0x9A93, 0x9ACF, 0x9A97, 0x9A99, 0x9ACD, 0x9ACE,
    0x9AC6, 0x9AC7, 0x9AC8, 0x9AC9, 0x9ACA, 0x9ACB, 0x9ACC, 0x9AA3, 0x9ABB, 0x9ABD,
    0x9B1C, 0x9B1D, 0x9B1E, 0x9B1F, 0x9B20, 0x9B21, 0x9B22, 0x9B23, 0x9B24, 0x9B25,
    0x9D96, 0x2C53, 0x98C4, 0x98C0, 0x9890, 0x0D4D, 0x04CB, 0x1044, 0x0F00,
};
enum { WEARERS_AT = 0x9890, WEARERS_FIRST = 64, WEARERS = 7, WEARER_LETTERS = 6 };

static int value_at(u32 place)
{
    int i;

    for (i = 0; i < COUNT(values_at); i++) {
        if (values_at[i] == place) {
            return i;
        }
    }
    fail("a text of the menus shows what is at %04X", (unsigned)place);
}

/* The looks: text_looks[0] to [10], then the one of few hit points, that of the way to the next technique, and the plain
 * one. */
static int look_at(u32 place)
{
    if (place >= 0x0D4D && place < 0x0D4D + 11) {
        return (int)place - 0x0D4D;
    }
    switch (place) {
    case 0x0D5D:
        return 11;
    case 0x0D5E:
        return 12;
    case 0x0051:
        return 13;
    }
    fail("a text of the menus has a look at %04X", (unsigned)place);
}

void menu_screens_text(const Rom *rom, u32 bank, u32 at, Bytes *out, bool inside)
{
    for (;;) {
        static const u8 nothing[4];
        int code = rom_u8(rom, bank << 16 | at);
        const u8 *d = at < 0xFFFB ? rom_bytes(rom, (bank << 16 | at) + 1, 4) : nothing;
        u32 word = le16(d);

        at++;
        if (code >= 16) {
            put_u8(out, code);
            continue;
        }
        switch (code) {
        case END:
            if (!inside) {
                put_u8(out, END);
            }
            return;
        case NEW_LINE:
            put_u8(out, NEW_LINE);
            break;
        case GO_TO:
            put_u8(out, GO_TO);
            put_u8(out, (int)(word / 2 % 32));
            put_u8(out, (int)(word / 64));
            at += 2;
            break;
        case NUMBER:
            put_u8(out, NUMBER);
            put_u8(out, value_at(word));
            put_u8(out, d[2]);
            at += 4;
            break;
        case INSERT:
            if (d[2] == 0x7E) {
                put_u8(out, INSERT);
            } else {
                menu_screens_text(rom, d[2], word, out, true);
            }
            at += 3;
            break;
        case NAME:                              /* one of the seven, of six letters, or another */
            put_u8(out, NAME);
            if (word >= WEARERS_AT && word < WEARERS_AT + WEARERS * WEARER_LETTERS) {
                put_u8(out, WEARERS_FIRST + (int)(word - WEARERS_AT) / WEARER_LETTERS);
            } else {
                put_u8(out, value_at(word));
            }
            at += 2;
            break;
        case PALETTE:
            put_u8(out, PALETTE);
            put_u8(out, look_at(word));
            at += 2;
            break;
        case SIGN:
            put_u8(out, SIGN);
            at += 2;
            break;
        case BLANKS:
        case MODE:
        case LOOK:
            put_u8(out, code);
            put_u8(out, d[0]);
            at++;
            break;
        case BELOW:
            put_u8(out, BELOW);
            put_u8(out, d[0]);
            put_u8(out, value_at(le16(d + 1)));
            at += 3;
            break;
        default:
            fail("text code %d", code);
        }
    }
}

static void menu_texts(const Rom *rom, Pack *pack)
{
    Blocks texts = { 0 };
    int i;

    for (i = 0; i < TEXTS; i++) {
        Bytes one = { 0 };

        menu_screens_text(rom, BANK >> 16, (u32)rom_u16(rom, BANK | (u32)(VER(rom, 0xC457, 0xC2A0) + 2 * i)), &one, false);
        block_add(&texts, one.p, one.n);
    }
    pack_blocks(pack, "menu_texts", &texts);
}

/* ---- */

/* Blocks that are all of a length, as the elements of one section. */
static void pack_records(Pack *pack, const char *name, const Blocks *records, size_t element)
{
    Bytes all = { 0 };
    int i;

    for (i = 0; i < records->n; i++) {
        put_bytes(&all, records->p[i].data, records->p[i].n);
    }
    pack_bytes(pack, name, &all, element);
}

void build_menu_screens(const Rom *rom, Pack *pack)
{
    Lists lists = { .rom = rom };
    Bytes starts = { 0 }, commands = { 0 };
    int i;

    for (i = 0; i < COUNT(lists_at); i++) {
        int place = lists_at[i][rom->jp];

        put_u16(&starts, lists.commands.n);
        if (place >= FACTS) {
            place = rom_u16(rom, (u32)(VER(rom, 0xC2DFC5, 0xC2E070) + 2 * (place - FACTS)));
        }
        add_list(&lists, (u32)place);
    }
    put_u16(&starts, lists.commands.n);
    pack_bytes(pack, "menu_list_starts", &starts, 2);
    for (i = 0; i < lists.commands.n; i++) {
        const Command *c = &lists.commands.p[i];

        put_u8(&commands, c->kind);
        put_u8(&commands, c->look);
        put_u8(&commands, c->design);
        put_u8(&commands, c->how);
        put_u8(&commands, c->column);
        put_u8(&commands, c->row);
        put_u8(&commands, c->width);
        put_u8(&commands, c->height);
        put_u8(&commands, c->from_column);
        put_u8(&commands, c->from_row);
        put_u16(&commands, c->tile);
        put_u16(&commands, c->number);
    }
    pack_bytes(pack, "menu_commands", &commands, 14);
    pack_records(pack, "menu_run_lists", &lists.runs, RUN_LIST_BYTES);
    pack_bytes(pack, "menu_hand_places", &lists.hands, HAND_BYTES);
    pack_records(pack, "menu_mixes", &lists.mixes, MIX_BYTES);
    pack_records(pack, "menu_shadings", &lists.shades, SHADING_BYTES);
    menu_texts(rom, pack);
}
