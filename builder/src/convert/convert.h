/* convert.h: the converter, as others see it: the player's cartridge to game.dat.
 *
 * It is native/ct/tools/convert.py in C and gives the same bytes. The same cartridges give the same data on every
 * system. It is not made for two threads at once. */
#ifndef CONVERT_H
#define CONVERT_H

#include <stddef.h>
#include <stdint.h>

#define CONVERT_ROM_BYTES 0x400000

/* `progress`, or NULL: told how much is done, 0 to 1. It returns 0 for the conversion to stop. */
typedef int (*convert_progress)(void *ctx, double fraction);

/* game.dat of the American cartridge, CONVERT_ROM_BYTES without a copier's header: free() it. NULL, with the reason in
 * `why`, if it could not be made. */
uint8_t *convert_cartridge(const uint8_t *american, size_t *bytes, convert_progress progress, void *ctx, char *why,
                           size_t why_bytes);

#endif
