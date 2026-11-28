/*
 * hd_code 60D50 (us.v11 0x802A5510-0x802A5720): the level's height boxes
 * (LevelHeader.bounds40, bounds44: 10-byte records of x1, z1, x2, z2 and a
 * height, in world units) and the per-level heights, as native C
 * (engine.h).
 */
#include "engine.h"
#include "game/level.h"
#include "game/game.h"
#include "game/vehicle.h"

/* the boxes: game/objects.h's LevelBox */

#define HEIGHT_NONE 3000        /* a box's height that means no ground */


/* the highest of the boxes [b, end) over (x, z) (world units), or -1
   (func_802A5510's code: func_802A5604 is the same) */
static s32 highest_box(LevelBox *b, LevelBox *end, s32 x, s32 z) {
    s32 best = -1;

    for (; b != end; b++) {
        if (b->x1 <= x && (b->z1 <= z) &&
            (b->x2 >= x) && (b->z2 >= z)) {
            if (b->y >= best) {
                best = b->y;
            }
        }
    }
    return best;
}

/* func_802A5510 (00000.c's): the highest box over the player */
void func_802A5510(LevelHeader *h) {
    LevelBox *b = (LevelBox *)((u8 *)h + h->bounds40);
    LevelBox *end = (LevelBox *)((u8 *)h + h->bounds44);
    s32 x = (u32)D_803643E0 >> 5, z = (u32)D_803643E8 >> 5;
    s32 best;

    best = highest_box(b, end, x, z);
    if (best == HEIGHT_NONE) {
        D_80364411 = 1;
    } else {
        D_8036444E = (best << 5) + D_80364450;
        D_80364411 = 0;
    }
}

/* func_802A5604 (72B80's): the same for the position D_803EF2EC..F4 (x and z), from
   bounds44's boxes, into D_803EF304 */
void func_802A5604(LevelHeader *h) {
    LevelBox *b = (LevelBox *)((u8 *)h + h->bounds44);
    LevelBox *end = (LevelBox *)((u8 *)h + h->unk48);
    s32 x = (u32)D_803EF2EC >> 5, z = (u32)D_803EF2F4 >> 5;

    D_803EF304 = highest_box(b, end, x, z) << 5;
}

/* func_802A56C4 (00000.c's): this level's three values; returns the third */
s32 func_802A56C4(void) {
    s16 *v = D_80305B90[D_803BE73A];

    D_8036444C = v[0];
    D_80364450 = v[1];
    return v[2];
}
