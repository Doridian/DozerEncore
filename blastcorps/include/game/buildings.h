/*
 * The handwritten buildings' engine's state (hd_code 77E20, the buildings
 * and their destruction; 89250, the collision tests against them; 8A2E0,
 * the communication point): its records and variables, which
 * port/engine/77E20.c and the others are the code of (port/engine/
 * buildings.h has their functions and the model file's views).
 */
#ifndef GAME_BUILDINGS_H
#define GAME_BUILDINGS_H

#include "game/types.h"
#include "game/objects.h"

/* The effect records (debris, sparks): a model's (Model.unk30 to unk34,
   fired by hits, and unk34 to unk38, by a falling group landing),
   D_803F3968[30] and D_803F3FF8 (the one being made).  func_802C04F0
   copies a model's into D_803F3968 whole. */
typedef struct Effect {
    /* 0x00 */ s32 x, y, z;          /* where (16.16; whole units in the file, until func_802A26A8) */
    /* 0x0C */ s32 speed;            /* func_802A6274's second argument */
    /* 0x10 */ s32 vel[3];           /* its velocity (func_802A6274's t6, t7, s0) */
    /* 0x1C */ s32 unk1C[3];         /* (s1-s3) */
    /* 0x28 */ s32 unk28;            /* (s4) moved with the building's y; FX_UNK28_INIT made */
    /* 0x2C */ u16 delay;            /* frames before it starts */
    /* 0x2E */ u16 radius;           /* the damage's radius (func_802C18D4), 0 none */
    /* 0x30 */ u8 amount;            /* the damage, / 16 */
    /* 0x31 */ u8 kind;              /* what it is (D_80306270's sprites, its sound) */
    /* 0x32 */ u8 group;             /* the group (1-based) that fires it */
    /* 0x33 */ u8 limit;             /* the group's damage it fires at; 0xFF on any strong hit */
    /* 0x34 */ u8 done;              /* fired (a model's record), free (D_803F3968's) */
    /* 0x35 */ u8 unk35;             /* func_802A6274's s5 */
    /* 0x36 */ u8 pad36[2];
} Effect;
SIZE_CHECK(Effect, 0x38);
#define NFX 30                  /* D_803F3968's records */
#define FX_KIND_SPARK 0x15      /* a communication point's sparks: always started big */
/* the hit a record marked 0xFF needs (D_803F77FE), and a debris roll */
#define FX_STRONG_HIT 20
/* the frames each debris piece but the first waits (func_802BF978) */
#define FX_DEBRIS_DELAY 10
/* where a debris record starts its unk28: -1000.0 */
#define FX_UNK28_INIT 0xFC180000

/* The debris's chance tables (D_80306344, 77E20's .data): records picked by
   a roll of 0..100, the first whose chance is over it (77E20's
   chance_pick), each table ending in a chance of 100: a hit's (D_80306344),
   a destroyed group's (D_80306350) and a landed group's (D_803063D4); then
   how many pieces a roll makes, (chance, count) pairs (D_803063E0). */
typedef struct Chance {
    /* 0x0 */ u16 chance;
    /* 0x2 */ u16 kind;              /* the effect's (Effect.kind) */
    /* 0x4 */ u32 lo, hi;            /* its speed's range (func_802BFB50) */
} Chance;
SIZE_CHECK(Chance, 0xC);
typedef struct ChanceTables {
    /* 0x00 */ Chance hit;
    /* 0x0C */ Chance destroyed[11];
    /* 0x90 */ Chance landed;
    /* 0x9C */ u8 debris[8][2];
} ChanceTables;
SIZE_CHECK(ChanceTables, 0xAC);

/* ---- 77E20's .bss ------------------------------------------------------- */

/* the queued damage (D_803F7690[40]) */
typedef struct DelayedHit {
    /* 0x0 */ Building *b;
    /* 0x4 */ u16 amount;
    /* 0x6 */ u8 group;          /* 1-based */
    /* 0x7 */ u8 frames;         /* until it is done; 0 free */
} DelayedHit;
SIZE_CHECK_C(DelayedHit, 8);
#define NDELAYED 40
/* how long a queued hit waits: func_8026A8E0(1, DELAY_MAX) frames */
#define DELAY_MAX 20

/* a level's rule that a second hit in a row is full power (77E20's
   func_802C0284, D_80305E10): on `level`, for the building types whose bits
   `types` has (1 << type); to types of 0 */
typedef struct HitRule {
    u32 level;
    u32 types;
} HitRule;
SIZE_CHECK_C(HitRule, 8);

/* this frame's (building, group) pairs hit (D_803F3910) */
typedef struct HitPair {
    /* 0x0 */ Building *b;
    /* 0x4 */ s32 group;         /* 1-based */
} HitPair;
SIZE_CHECK_C(HitPair, 8);

/* The list has room for ten pairs on the N64, and its adds
   (func_802BEA30) don't stop there: the TAS hits seventeen groups in one
   frame (level 33), and the N64's eleventh pair lands on the list's end
   and fall_mtx, the later ones on the first effect record (D_803F3968[0]),
   which then starts a piece of debris where its position is a building's
   address.  Here the list has room for HIT_PAIRS_MAX, its own variable
   (asm2c.py's GROWN), and an add past that is dropped (the group can then
   be hit again in the frame). */
#define HIT_PAIRS_MAX 128
extern HitPair D_803F3910[HIT_PAIRS_MAX];
extern HitPair *D_803F3960;             /* one past the last */
extern Mtx *D_803F3964;                 /* the next of this frame's matrices for falling groups */
extern Effect D_803F3968[NFX];          /* the effect records */
#define HIT_PAIRS D_803F3910
#define HIT_END D_803F3960
#define FALL_MTX D_803F3964
#define FX_RECORDS D_803F3968

/* a smoke cloud (D_803F0900[4]): a group's look copied, fading */
typedef struct Smoke {
    /* 0x000 */ Gfx dl[0x96];
    /* 0x4B0 */ s16 alpha;       /* 0: not drawn */
    /* 0x4B2 */ u8 wait;         /* frames before it can be used again */
} Smoke;
SIZE_CHECK_C(Smoke, 0x4B8);
#define NSMOKE 4
#define SMOKE_DL_MAX 0x94       /* the commands it copies, at most (- 1) */
#define SMOKE_ALPHA 0xFF        /* where it starts */
#define SMOKE_FADE 20           /* its alpha's fall a frame */
#define SMOKE_WAIT 3            /* the frames it rests when gone */

/* the dust (D_803EFED0, one): a group's look, rising from the ground */
typedef struct Dust {
    /* 0x000 */ Gfx dl[0x12C];
    /* 0x960 */ s32 mtx[2][16];  /* by frame (D_8035805C) */
    /* 0x9E0 */ s16 corners[4][8];       /* Vtx */
    /* 0xA20 */ s32 top;         /* how far it rises (<< 5) */
    /* 0xA24 */ s32 y;           /* how far it has */
    /* 0xA28 */ u16 speed;
    /* 0xA2A */ u8 active;
    /* 0xA2B */ u8 wait;
} Dust;
SIZE_CHECK_C(Dust, 0xA30);
#define NDUST 1
#define DUST_DL_MAX 0x121       /* the commands it copies, at most (- 1) */
#define DUST_ACCEL 16           /* its speed's rise a frame */
#define DUST_SHAKE 32           /* it is shaken by up to this either way, each frame */
#define DUST_WAIT 3
#define DUST_MARGIN 100         /* its corners: the shadow's rectangle this much bigger */

/* a falling group's shadow (D_803F1BE0[2]) */
typedef struct FallShadow {
    /* 0x000 */ Gfx dl0[0x46];   /* the two passes' lists */
    /* 0x230 */ Gfx dl1[0x46];
    /* 0x460 */ u8 *textures;    /* its model's (segment 9) */
    /* 0x464 */ s16 x, y, z;
    /* 0x46A */ u16 heading;
    /* 0x46C */ u16 size;
    /* 0x46E */ u16 growth;      /* the size's rise this frame */
    /* 0x470 */ u8 active;
    /* 0x471 */ u8 held;         /* the frames at its full size */
    /* 0x472 */ u8 wait;
} FallShadow;
SIZE_CHECK_C(FallShadow, 0x478);
#define NSHADOW 2
#define SHADOW_DL_MAX 0x43      /* the commands each list copies, at most (- 1) */
#define SHADOW_ACCEL 15         /* the growth's rise a frame */
#define SHADOW_SIZE_MAX 0x385   /* it stops growing at */
#define SHADOW_HOLD 6           /* and then lasts these frames */
#define SHADOW_WAIT 3

/* A falling group comes down FALL_ACCEL * t^2 (16.16, t its frames) and
   lands at its fall height (MS_FALLS, << 16) */
#define FALL_ACCEL 30000
/* the pushing that brings a building down (func_802BEFF4): this many
   frames in a row, steering one way */
#define PUSH_FRAMES 20

/* the screen's shake (hd_code 00000.c: D_802E8BE4 frames, by D_802E8BE8
   either way, the size falling by a sixth each frame) */
extern u8 D_802E8BE4;
extern s32 D_802E8BE8;
#define SHAKE_HIT_FRAMES 10     /* a hit: as big as its damage, up to SHAKE_HIT_MAX */
#define SHAKE_HIT_MAX 500
#define SHAKE_DOWN_FRAMES 15    /* a group destroyed by a vehicle */
#define SHAKE_DOWN 400
#define SHAKE_LANDED 300        /* a falling group landing (SHAKE_HIT_FRAMES) */
#define SHAKE_PLAYER_HIT 200    /* the game's C's hits (89250) */

/* ---- the collision tests' state -------------------------------------------- */

/* The collision tests' state (89250): the player's position, the
   camera's limits (12-bit headings) and what narrows them. */
extern s32 D_803A73F0, D_803A73F4, D_803A73F8;
extern u16 D_803A7410, D_803A7412;
extern u8 D_803A742F;                           /* limits off */
extern u8 D_803A7424, D_803A7425, D_803A7427, D_803A742A;
extern s8 *D_803A7408;                          /* the kinds that turn the camera, to -1 */

/* D_803059F0: per level (ALL_LEVELS: any) and building model, the vehicle
   types (a bit each) that collide with it (56040's tests) and that can't
   harm it (77E20's func_802BE944); to a mask of 0 */
typedef struct BuildingRule {
    /* 0x0 */ s32 level;
    /* 0x4 */ s32 kind;           /* Building.unk30, the model number */
    /* 0x8 */ u32 types;          /* a bit per vehicle type */
} BuildingRule;
SIZE_CHECK(BuildingRule, 0xC);
extern BuildingRule D_803059F0[];
#define ALL_LEVELS 0xFFFF
/* a communication point (0x14 bytes, D_803FBBB0[D_803FC1F0]) */
typedef struct CommPoint {
    /* 0x00 */ s32 x, y, z;      /* << 5 */
    /* 0x0C */ s32 r;
    /* 0x10 */ u16 lit;          /* the player has been near (the dish turns) */
    /* 0x12 */ u16 spin;         /* LevelCommPoint.spin */
} CommPoint;
SIZE_CHECK(CommPoint, 0x14);

extern CommPoint D_803FBBB0[];

extern Dust D_803EFED0[NDUST];
extern Smoke D_803F0900[NSMOKE];
extern FallShadow D_803F1BE0[NSHADOW];
extern Effect D_803F3FF8;      /* a debris record being made (77E20) */
extern DelayedHit D_803F7690[NDELAYED];

#endif
