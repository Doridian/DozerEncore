/*
 * Where untyped bytes from the ROM arrive in game memory (docs/PORT.md,
 * "Byte order and the data's types"): the two decompressors' entry points, which
 * port/src stands in front of (their defining file has the originals as
 * __real_<name>), hand what they produced to the host's loaders
 * (host/native.c), which convert it by type.  Raw PI DMAs go there from
 * host_rom_read.
 *
 *   func_8025C230(&src, &dst, heap)   gzip's unzip (hd_code 17A70.c): the
 *                                     models, the levels, the images; the
 *                                     member's own name is in its header
 *   func_8028B4C4(rom, dst, &len, ...) DMA and gzip or Rare's LZSS (method
 *                                     2: the sound banks, static_data, the
 *                                     background images), by ROM address
 *
 * Then src/widen.c gives a display list the port's Gfx, where that is wider
 * than the N64's, and the length it takes is what the caller learns (the
 * advanced *dst, func_8028B4C4's *len).
 */
#include "common.h"
#include "functions.h"
#include "port.h"
#include "game/player.h"

/* (these are the functions themselves, and the files that define the
   originals have them as __real_<name>, by CMake's per-file definitions) */
#define __wrap_func_8025C230 func_8025C230
#define __wrap_func_8028B4C4 func_8028B4C4
#define __wrap___osContDataCrc __osContDataCrc

/* the wrapped functions' types, functions.h's */
__typeof__(func_8025C230) __real_func_8025C230, __wrap_func_8025C230;
__typeof__(func_8028B4C4) __real_func_8028B4C4, __wrap_func_8028B4C4;

/* widen.c */
u8 *port_rom_loaded(int klass, u8 *start, u8 *end);

void __wrap_func_8025C230(u8 **src, u8 **dst, struct huft *heap) {
    u8 *s = *src, *d = *dst;

    __real_func_8025C230(src, dst, heap);
    *dst = port_rom_loaded(host_loaded_gzip(s, d, (u32)(*dst - d)), d, *dst);
}

void __wrap_func_8028B4C4(u32 rom, u8 *dst, u32 *len, u8 bits, u8 bits2, u8 method) {
    __real_func_8028B4C4(rom, dst, len, bits, bits2, method);
    if (method == 2 && (bits != 0 || bits2 != 0))
        *len = (u32)(port_rom_loaded(host_loaded_lzss(rom, dst, *len), dst, dst + *len) - dst);
}

/*
 * The save.  The EEPROM file keeps the N64's bytes (host/video.c converts
 * each block as it goes in or out, host_eeprom_order), so a save is the
 * same file in either build; and the checksums the game keeps in it
 * (func_801F75A4: __osContDataCrc of every 32 bytes of the PlayerInfo, and
 * of a player's best times for a pak) are of those bytes.  In native-endian
 * memory the CRC is taken of the same 32 bytes in the N64's order, copied
 * without the game's bcopy, as the big-endian build makes no copy.
 */
/* (D_80364AF0, the PlayerInfos, and D_80364EF0, the best times: game/player.h) */
u8 __real___osContDataCrc(u8 *data);

u8 __wrap___osContDataCrc(u8 *data) {
    u8 be[32];
    uintptr_t a = (uintptr_t)data;

    __builtin_memcpy(be, data, 32);
    if (a - (uintptr_t)D_80364AF0 < sizeof(D_80364AF0))
        host_save_order(be, (u32)((a - (uintptr_t)D_80364AF0) % sizeof(PlayerInfo)), 32, 0);
    else if (a - (uintptr_t)D_80364EF0 < sizeof(D_80364EF0))
        host_save_order(be, 0x100, 32, 0);      /* u16s */
    return __real___osContDataCrc(be);
}
