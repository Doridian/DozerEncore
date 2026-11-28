/*
 * The game's types and the variables the host reads or writes, from the
 * game's own headers (blastcorps/include/game, the SDK's in port/include/sdk):
 * the host is built with the game's compiler and ABI, so a structure here is
 * the game's, pointers as wide as its.  The names are us.v11's; docs/PORT.md
 * has what they are.
 *
 * The SDK's directories come after the host's own (-idirafter), so that
 * <stdio.h> and the rest are libc's.  libultra's PR/os.h declares bcopy,
 * bcmp and bzero, which libc declares otherwise: they have the names the
 * game's C gives them (port_game.h) while its headers are read, as does
 * sprintf, which a fortified libc (macOS's) makes a macro; libc's errno
 * macro would rename libultra's fields of that name.
 */
#ifndef HOST_GAME_H
#define HOST_GAME_H

#define bcopy n64_bcopy
#define bcmp n64_bcmp
#define bzero n64_bzero
#pragma push_macro("sprintf")
#undef sprintf
#define sprintf n64_sprintf
#pragma push_macro("errno")
#undef errno
#include "common.h"
#include "game/handwritten.h"
#include "game/globals.h"
#undef bcopy
#undef bcmp
#undef bzero
#pragma pop_macro("errno")
#undef sprintf
#pragma pop_macro("sprintf")

#endif
