#ifndef GAME_VEHICLE_H
#define GAME_VEHICLE_H

#include "game/types.h"

/*
 * Vehicle (and other level object) types: the first byte of a level file's
 * vehicle record, and the switch in the object loader (func_802A396C, docs/
 * blast_corps_vehicles.txt).  The names are the model files' (the docs list
 * each type's ROM range), with the game's name where it differs.
 * D_80364456 is the one the player is in.
 */
enum VehicleType {
    VEHICLE_DRIVER = 0x00,      /* on foot */
    VEHICLE_SIDESWIPE = 0x01,
    VEHICLE_MAGOO = 0x02,       /* Thunderfist */
    VEHICLE_BUGGY = 0x03,       /* Skyfall */
    VEHICLE_BULLDOZER = 0x04,   /* Ramdozer */
    VEHICLE_TRUCK = 0x05,       /* Backlash */
    VEHICLE_CRANE = 0x06,
    VEHICLE_TRAIN = 0x07,
    VEHICLE_HOTROD = 0x08,      /* American Dream */
    VEHICLE_JETPACK = 0x09,     /* J-Bomb */
    VEHICLE_BIKE = 0x0A,        /* Ballista */
    VEHICLE_BARGE = 0x0B,       /* also 0x11 and 0x12 */
    VEHICLE_POLICE = 0x0D,
    VEHICLE_ATEAM = 0x0E,       /* A-Team Van */
    VEHICLE_STARSKI = 0x0F,     /* the other hotrod */
    VEHICLE_MINIMAGOO = 0x10,   /* Cyclone Suit */
    VEHICLE_BARGE_2 = 0x11,
    VEHICLE_BARGE_3 = 0x12,
    VEHICLE_COMMPOINT = 0x96,   /* the communication point satellite */
    VEHICLE_SCIENTIST = 0x98,
    VEHICLE_SHUTTLE = 0xFD,
    VEHICLE_CHOPPER = 0xFE,     /* the BCT chopper */
    VEHICLE_CMO = 0xFF          /* the missile carrier */
};

/*
 * The level's vehicles: D_80364460[12] (hd.c's .bss), D_803649D0 one past
 * the last one in use.  func_802A1388 (hd_code 5CB60, handwritten) fills
 * one from the vehicle's model file once func_802A396C has loaded it: every
 * pointer here is into that file or its display list file, both on the
 * heap.  (The RDRAM snapshots agree: 0x00-0x54 always hold RAM addresses.)
 */
typedef struct Vehicle {
    /* 0x00 */ void *unk0;  /* model + VehicleModel.unk14 */
    /* 0x04 */ void *unk4;  /* the model file (func_802A1388's $v0) */
    /* 0x08 */ void *unk8;  /* the display list file ($v1) */
    /* 0x0C */ void *unkC;  /* unkC..unk2C: model + VehicleModel.unk24..unk44 */
    /* 0x10 */ void *unk10;
    /* 0x14 */ void *unk14;
    /* 0x18 */ void *unk18;
    /* 0x1C */ void *unk1C;
    /* 0x20 */ void *unk20;
    /* 0x24 */ void *unk24;
    /* 0x28 */ void *unk28;
    /* 0x2C */ void *unk2C;
    /* 0x30 */ void *unk30; /* unk30..unk50: from unkC..unk2C (func_802A1388) */
    /* 0x34 */ void *unk34;
    /* 0x38 */ void *unk38; /* a display list */
    /* 0x3C */ void *unk3C;
    /* 0x40 */ void *unk40;
    /* 0x44 */ void *unk44;
    /* 0x48 */ void *unk48;
    /* 0x4C */ void *unk4C;
    /* 0x50 */ void *unk50;
    /* 0x54 */ Gfx *unk54;  /* model + VehicleModel.unk48 */
    /* 0x58 */ Gfx *unk58;  /* a heap block (hd.c's func_80278BF0) */
    /* 0x5C */ s32 type;          /* VehicleType; the one equal to D_80364456 is the player's */
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 x;             /* world position << 5, as D_803643E0..E8 */
    /* 0x68 */ s32 y;
    /* 0x6C */ s32 z;
    /* 0x70 */ s32 unk70;
} Vehicle;
SIZE_CHECK_C(Vehicle, 0x74);

extern Vehicle D_80364460[12];
extern Vehicle *D_803649D0;
extern u8 D_80364456; /* the player's VehicleType */

/*
 * A vehicle's model file (the gzip member named after the vehicle, docs/
 * ASSETS.md), as loaded on the heap: a table of offsets from the file's
 * start (AssetOffset), which the handwritten code adds to the file's address
 * (func_802A1388 for the Vehicle record).  The vehicle modules keep a
 * pointer to their file (D_803ED818 and the like, below).  Every word up to
 * 0x48 is used as an offset somewhere.  The front end's models (its
 * vehicles, hd_front_end 1B100's func_80202100, and DE70.c's three) are
 * these files too.
 */
typedef struct VehicleModel {
    /* 0x00 */ AssetOffset unk0[5];
    /* 0x14 */ AssetOffset unk14;      /* segment 6: the textures */
    /* 0x18 */ AssetOffset unk18;      /* VehicleModelBlock */
    /* 0x1C */ AssetOffset unk1C;      /* the display list, */
    /* 0x20 */ AssetOffset unk20;      /* and its end */
    /* 0x24 */ AssetOffset unk24[9];
    /* 0x48 */ AssetOffset unk48;
} VehicleModel;
SIZE_CHECK(VehicleModel, 0x4C);
/* the part of vehicle model m that its AssetOffset field `field` starts */
#define VMODEL_PTR(m, field) ((u8 *)(m) + (m)->field)

/*
 * VehicleModel.unk18's: the model's segment 7 block, which each frame
 * buffer has a copy of (the vehicle's parts' matrices and vertices): its
 * size, then how many bytes of words follow, which is where the vehicle's
 * own matrix is in it (every module reads it; port/engine 5CB60's
 * func_802A3198 copies the words and makes the rest identity matrices).
 */
typedef struct VehicleModelBlock {
    /* 0x0 */ s32 size;
    /* 0x4 */ s32 mtxOffset;
    /* 0x8 */ u32 words[1];            /* mtxOffset bytes of them */
} VehicleModelBlock;

/*
 * The vehicles' simulation.  Each kind of vehicle is one handwritten object
 * in hd_code (the modules below: the level loader func_802A350C and hd.c's
 * switches on D_80364456 call into them by type), and each keeps its state
 * in its own .bss: a block per vehicle of
 *
 *   0x000  Anim parts[32]                 (hd_code 56040)
 *   0x300  VehicleState state             (hd_code 62740, through $gp)
 *   0x3A8  the vehicle's own variables: x, y, z (s32, << 5) first, then
 *          pointers to its model file and the rest (0x3AC in three)
 *
 * The parts and the state are structures (the code reaches them through a
 * base register); what follows is separate variables, each addressed by its
 * own symbol, so it is declared as such.  func_802A75DC copies the current
 * vehicle's parts, state and position to D_803EB7A0 and func_802A768C back.
 *
 *   module  bss block    type(s)                 state        x, y, z
 *   69BB0   0x803ED460   DRIVER                  D_803ED760   D_803ED808
 *   6B4A0   0x803ED840   SIDESWIPE               D_803EDB40   D_803EDBE8
 *   6C5E0   0x803EDC10   MAGOO                   D_803EDF10   D_803EDFB8
 *   6E200   0x803EDFE0   BUGGY                   D_803EE2E0   D_803EE38C
 *           0x803EE3C0   BULLDOZER               D_803EE6C0   D_803EE768
 *   71140   0x803EE790   TRUCK                   D_803EEA90   D_803EEB38
 *   72B80   0x803EEB70   HOTROD                  D_803EEE70   D_803EEF18
 *           0x803EEF40   (func_802B8480, from func_802A3134)  D_803EF240  D_803EF2EC
 *   75490   0x803EF330   CMO (func_802B9C50)     D_803EF630   D_803EF6DC
 *           0x803EF720   CRANE                   D_803EFA20   D_803EFACC
 *   772A0   0x803EFAF0   TRAIN                   D_803EFDF0   D_803EFE98
 *   80280   0x803F7850   JETPACK                 D_803F7B50   D_803F7BF8
 *   83910   0x803F7C50   BARGE (three: parts[3][32], state[3], positions[3])
 *                                                D_803F8550   D_803F8748
 *   853D0   0x803F87A0   BIKE                    D_803F8AA0   D_803F8B48
 *   86F60   0x803F8B80   POLICE                  D_803F8E80   D_803F8F28
 *   88160   0x803F8F50   ATEAM                   D_803F9250   D_803F92F8
 *   8AEE0   0x803FC200   STARSKI                 D_803FC500   D_803FC5A8
 *           0x803FC5D0   MINIMAGOO               D_803FC8D0   D_803FC978
 *   8DDB0   0x803FC9A0   CHOPPER (func_802D2570, from func_802A30DC)
 *                                                D_803FCCA0   D_803FCD48
 *
 * The blocks are the handwritten objects' .bss (asm/bss), so the C only
 * declares them.
 */

/*
 * The state of one animation (hd_code 56040, port/engine/56040.c: the
 * helpers set it, func_8029F1BC steps it).  32 per vehicle block, the
 * vehicle's parts, and a few more: hd_front_end's models at D_80211AC0 and
 * D_80218430, hd_code's texture animations at D_803B35F8.
 */
typedef struct Anim {
    /* 0x00 */ union {
        u8 *keys;                   /* a part's key frames (56040's, Anim.data) */
        struct TexAnim *tex;        /* a texture animation's (D_803B35F8's) */
    } data;
    /* 0x04 */ f32 t;               /* the fraction from key `key` to the next */
    /* 0x08 */ f32 tension;         /* the spline's (func_8029F110) */
    /* 0x0C */ s16 loops;           /* the times it went past an end */
    /* 0x0E */ s16 limit;           /* the loops it stops at; -1 never */
    /* 0x10 */ s8 running;
    /* 0x11 */ s8 back;             /* running backwards */
    /* 0x12 */ s8 mode;             /* at an end: ANIM_WRAP or ANIM_BOUNCE */
    /* 0x13 */ s8 key;
    /* 0x14 */ u8 speed;            /* the rate's multiplier */
    /* 0x15 */ u8 interp;           /* ANIM_KEYS or ANIM_SPLINE */
} Anim;
SIZE_CHECK_C(Anim, 0x18);

#define ANIM_WRAP 0                     /* Anim.mode: start again */
#define ANIM_BOUNCE 1                   /* ... turn round */
#define ANIM_KEYS 0                     /* Anim.interp: straight between two keys */
#define ANIM_SPLINE 1                   /* ... a cardinal spline through four */

/*
 * A vehicle's physical state: hd_code 62740's functions take it in $gp, and
 * every vehicle module passes its own (the table above).  0xA6 bytes of it
 * are copied (func_802A75DC).  Nothing here is a pointer.  The widths are
 * those of the loads and stores.
 */
typedef struct VehicleState {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s32 unk4[9];       /* func_802A83B8 and its neighbours take &unk4 in $s7 and use all nine */
    /* 0x28 */ s32 unk28[9];      /* nine more, used alike (by absolute address only) */
    /* 0x4C */ u16 unk4C;
    /* 0x4E */ u16 unk4E;
    /* 0x50 */ u8 unk50;
    /* 0x52 */ s16 unk52[6];      /* two groups of six (func_802A90E4 takes either in $v1) */
    /* 0x5E */ s16 unk5E[6];
    /* 0x6A */ s16 unk6A;
    /* 0x6C */ s16 unk6C;
    /* 0x6E */ s16 unk6E;
    /* 0x70 */ s16 unk70;
    /* 0x72 */ s16 unk72;
    /* 0x74 */ s16 unk74;
    /* 0x76 */ s16 unk76;         /* passed by address as a group of its own (func_802A785C's $t6) */
    /* 0x78 */ s16 unk78[15];     /* func_802A785C and its callees take &unk78 in $s1 */
    /* 0x96 */ u8 unk96[4];       /* func_802A7D68 takes &unk96 in $s0 */
    /* 0x9A */ s8 unk9A;
    /* 0x9B */ u8 unk9B;
    /* 0x9C */ u8 unk9C;
    /* 0x9D */ u8 unk9D;
    /* 0x9E */ u8 unk9E;
    /* 0x9F */ u8 unk9F;
    /* 0xA0 */ u8 unkA0;
    /* 0xA1 */ u8 unkA1;
    /* 0xA2 */ u8 unkA2;
    /* 0xA3 */ u8 unkA3;
    /* 0xA4 */ s8 unkA4;
    /* 0xA5 */ s8 unkA5;
    /* 0xA6 */ s16 unkA6;         /* 72B80 and 75490 only */
} VehicleState;
SIZE_CHECK(VehicleState, 0xA8);

/* The vehicles' parts (the table above; the barges' are [3][32]). */
extern Anim D_803ED460[32]; /* DRIVER */
extern Anim D_803ED840[32]; /* SIDESWIPE */
extern Anim D_803EDC10[32]; /* MAGOO */
extern Anim D_803EDFE0[32]; /* BUGGY */
extern Anim D_803EE3C0[32]; /* BULLDOZER */
extern Anim D_803EE790[32]; /* TRUCK */
extern Anim D_803EEB70[32]; /* HOTROD */
extern Anim D_803EEF40[32]; /* 72B80's second */
extern Anim D_803EF330[32]; /* CMO */
extern Anim D_803EF720[32]; /* CRANE */
extern Anim D_803EFAF0[32]; /* TRAIN */
extern Anim D_803F7850[32]; /* JETPACK */
extern Anim D_803F7C50[3 * 32]; /* BARGE */
extern Anim D_803F87A0[32]; /* BIKE */
extern Anim D_803F8B80[32]; /* POLICE */
extern Anim D_803F8F50[32]; /* ATEAM */
extern Anim D_803FC200[32]; /* STARSKI */
extern Anim D_803FC5D0[32]; /* MINIMAGOO */
extern Anim D_803FC9A0[32]; /* CHOPPER */

/* The vehicles' states (the table above). */
extern VehicleState D_803ED760; /* DRIVER */
extern VehicleState D_803EDB40; /* SIDESWIPE */
extern VehicleState D_803EDF10; /* MAGOO */
extern VehicleState D_803EE2E0; /* BUGGY */
extern VehicleState D_803EE6C0; /* BULLDOZER */
extern VehicleState D_803EEA90; /* TRUCK */
extern VehicleState D_803EEE70; /* HOTROD */
extern VehicleState D_803EF240; /* 72B80's second */
extern VehicleState D_803EF630; /* CMO */
extern VehicleState D_803EFA20; /* CRANE */
extern VehicleState D_803EFDF0; /* TRAIN */
extern VehicleState D_803F7B50; /* JETPACK */
extern VehicleState D_803F8550[3]; /* BARGE */
extern VehicleState D_803F8AA0; /* BIKE */
extern VehicleState D_803F8E80; /* POLICE */
extern VehicleState D_803F9250; /* ATEAM */
extern VehicleState D_803FC500; /* STARSKI */
extern VehicleState D_803FC8D0; /* MINIMAGOO */
extern VehicleState D_803FCCA0; /* CHOPPER */

/* hd_code 62740's own variables that the C reads. */
extern s16 D_803ED390[3];
extern s8 D_803ED3F5;
extern s16 D_803ED400;
extern s16 D_803ED408;        /* 0x7FF - x / 16 (hd_code 46F60.c) */
extern u8 D_803ED40A;
extern u8 D_803ED40C;         /* set by 48D00.c and 4B5E0.c when a collision test sets D_803F932E */
extern u8 D_803ED40D;

/* The driver (69BB0). */
extern s32 D_803ED808;        /* x, y, z: the player's start (hd.c copies them to D_803643E0..E8) */
extern s32 D_803ED80C;
extern s32 D_803ED810;
extern VehicleModel *D_803ED818;       /* its model file */
extern u8 D_803ED826;

/* The Sideswipe (6B4A0). */
extern s16 D_803EDC00;        /* hydraulics: an ammo box of type 1 adds 10 (func_8028C874) */

/* The Skyfall (6E200's first). */
extern u8 D_803EE3B1;

/* 72B80's second vehicle. */
extern s32 D_803EF2EC;        /* x, y, z: set from LevelInfo.unk26..2A (1D990.c) */
extern s32 D_803EF2F0;
extern s32 D_803EF2F4;
extern s32 D_803EF308;
extern s32 D_803EF30C;
extern s32 D_803EF310;
extern s32 D_803EF314;
extern s32 D_803EF318;
extern s16 D_803EF326;        /* a heading, 0..0xFFF (hd.c turns it into degrees for guRotate) */
extern s16 D_803EF328;
extern s16 D_803EF32A;
extern u8 D_803EF32C;
extern u8 D_803EF32D;
extern u8 D_803EF32E;

/* The missile carrier (75490's first). */
extern s32 D_803EF6DC;        /* x, y, z: blocks it pushes move with it (4B5E0.c) */
extern s32 D_803EF6E0;
extern s32 D_803EF6E4;
extern s32 D_803EF6F0;
extern s32 D_803EF6F8;
extern u8 D_803EF6FF;

/* The train (772A0). */
extern s32 D_803EFEB0;
extern s32 D_803EFEB4;
extern s32 D_803EFEB8;
extern s32 D_803EFEBC;
extern s8 D_803EFEC8;
extern u8 D_803EFECB;

/* The J-Bomb (80280). */
extern s32 D_803F7C10;        /* set from LevelInfo.unk1C << 5 (1D990.c) */
extern s32 D_803F7C14;        /* from LevelInfo.unk1E << 5 */
extern s16 D_803F7C34;
extern u8 D_803F7C3F;

/* The Ballista (853D0). */
extern s16 D_803F8B72;        /* missiles: an ammo box of type 0 adds 10 (func_8028C874) */

/* The BCT chopper (8DDB0). */
extern s32 D_803FCD48;        /* x, y, z */
extern s32 D_803FCD4C;
extern s32 D_803FCD50;
extern s32 D_803FCD60;
extern s16 D_803FCD68;
extern s16 D_803FCD6A;
extern s16 D_803FCD6C;
extern s16 D_803FCD6E;
extern u8 D_803FCD70;
extern u8 D_803FCD75;

/* What the vehicle modules share (the handwritten code's .bss: 77E20, 7F8B0). */
extern Anim *D_803F77D0;   /* the player vehicle's parts */
extern struct SndState *D_803F7844; /* its engine (rolling) sound: a sound handle (func_80260650) */

/* D_803B7FC8: the parts' matrices to copy from one frame's buffer to the
   other's (func_8029DDC8 does it when the frame comes round) */
typedef struct MtxCopy {
    /* 0x00 */ u32 *from;            /* 0: free */
    /* 0x04 */ u32 *to;
    /* 0x08 */ u32 frame;           /* the D_8035805C to copy at */
} MtxCopy;
SIZE_CHECK_C(MtxCopy, 0xC);
#define MTX_COPIES 0x78
extern MtxCopy D_803B7FC8[MTX_COPIES];
/* [0] the last one in use; [1] a word nothing uses (the original's
   func_8029DD54 walked one record past the end, onto these two) */
extern MtxCopy *D_803B8568[2];

/* The vehicles' points (hd_code 62740's func_802ABBEC: a model's part
   list through its matrices), each vehicle's in a run: the n-th (from 1)
   is func_802ABC88(id, n).  The list ends at one whose x is LIST_END. */
typedef struct VehiclePoint {
    s32 x, y, z;
    u8 id;                      /* the vehicle's */
} VehiclePoint;
SIZE_CHECK_C(VehiclePoint, 0x10);
#define N_VEHICLE_POINTS 26
extern VehiclePoint D_803EBC10[N_VEHICLE_POINTS];

/* What stands on what (hd_code 62740): a vehicle's type and what each of
   its three wheels is on (0: the ground).  A free one is all 0xFF; the
   list ends at the first free one. */
typedef struct WheelLink {
    u8 type;
    u8 on[3];
} WheelLink;
SIZE_CHECK_C(WheelLink, 4);
#define WHEEL_LINK_FREE(p) ((p)->type == 0xFF && (p)->on[0] == 0xFF && (p)->on[1] == 0xFF && (p)->on[2] == 0xFF)
#define N_WHEEL_LINKS 12
extern WheelLink D_803ED3B8[N_WHEEL_LINKS];

/* where the player gets out of a vehicle (69BB0's func_802AE888, D_80305CB1):
   on `level` in `vehicle`, on its `side` (0, 1: along z; 2, 3: along x) at
   `mul` times the distance, where `test` (func_802AEB9C, 0 always) says;
   to a level of -1 */
typedef struct ExitSpot {
    s8 level;
    u8 vehicle;
    u8 side;
    u8 mul;
    u8 test;
} ExitSpot;
SIZE_CHECK_C(ExitSpot, 5);

/* the carrier's top speed (75490's func_802BA638, D_80305D62): on `level`,
   `speed` once it is past z (>> 5); to a z below 0 */
typedef struct CarrierSpeed {
    s16 z;
    u8 level;
    u8 speed;
} CarrierSpeed;
SIZE_CHECK_C(CarrierSpeed, 4);

/* how far the carrier goes on `level` (>> 5) before D_803EF710 and before
   D_803EF711 (75490's func_802BA074, D_80305D74); to a level below 0 */
typedef struct CarrierRange {
    s16 level;
    u16 to710, to711;
} CarrierRange;
SIZE_CHECK_C(CarrierRange, 6);

/* the turn rate a level starts with (62740's func_802A8314, D_80305C58):
   `rate` on `level` for its first `frames`; to a rate of 0 */
typedef struct RateOverride {
    s32 level, rate, frames;
} RateOverride;
SIZE_CHECK_C(RateOverride, 0xC);

/* D_803EB7A0: a vehicle's parts, state and position, saved (hd_code
   62740's func_802A75DC): its 32 parts, the state's first 0xA6 bytes (a
   prefix of VehicleState, copied as bytes), then x, y and z (the N64's
   handwritten code stores them unaligned at 0x3A6, right after the state;
   nothing else reads them) */
#define SAVED_STATE_SIZE 0xA6
typedef struct VehicleSave {
    /* 0x000 */ Anim parts[32];
    /* 0x300 */ u8 state[SAVED_STATE_SIZE];
    /* 0x3A8 */ s32 pos[3];
} VehicleSave;
SIZE_CHECK_C(VehicleSave, 0x3B4);
extern VehicleSave D_803EB7A0;

#endif
