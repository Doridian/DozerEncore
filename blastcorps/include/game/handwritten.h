/*
 * The variables of Rare's handwritten objects (hd_code's asm .data, .rodata
 * and .bss), by object, as their users' C reads them: the engine's
 * (port/engine), which is those objects' code as C, and the game's.  Their
 * definitions are port/tools/asm2c.py's (asm_data.h) and the asm's.
 *
 * Only what no other game header declares is here; a variable that belongs
 * with a structure is declared with it (game/buildings.h, game/texture.h...).
 * The names stay the address names (CLAUDE.md, "Functions and symbols"); the
 * comment says what is known of what it holds.
 */
#ifndef GAME_HANDWRITTEN_H
#define GAME_HANDWRITTEN_H

#include "game/types.h"
#include "game/audio.h"
#include "game/buildings.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/frame.h"
#include "game/frontend.h"
#include "game/game.h"
#include "game/level.h"
#include "game/memmap.h"
#include "game/model.h"
#include "game/objects.h"
#include "game/player.h"
#include "game/sched.h"
#include "game/texture.h"
#include "game/vehicle.h"
#include "game/yoshi.h"

/* hd_code 56040.bss */
extern s32 D_803A73FC; /* the last plane hit's point */
extern s32 D_803A7400; /* the last plane hit's point */
extern s32 D_803A7404; /* the last plane hit's point */
extern s32 D_803A740C; /* the frame the level (re)started */
extern s16 D_803A7418[2]; /* the cells to test, to -1 */
extern s16 D_803A7422;
extern u8 D_803A7426; /* the collision walk hit something (77E20, 56040) */
extern u8 D_803A7428;
extern u8 D_803A7429;
extern u8 D_803A742B;
extern u8 D_803A742C;
extern u8 D_803A742D; /* the gears' count, and whether it was stepped */
extern u8 D_803A742E; /* the gears' count, and whether it was stepped */
extern u8 D_803A7430;
extern Anim D_803B35F8[];
extern s32 D_803B3730[16]; /* the matrix (16.16) */
extern u8 *D_803B3770; /* the other frame's matrices' base */
extern f32 D_803B3778[16]; /* the spline's basis, by columns of 4 */
extern f32 D_803B37B8; /* t^2 and t^3 */
extern f32 D_803B37BC; /* t^2 and t^3 */
extern u8 D_803B37C0[0x1800]; /* a blend's data, built and its copies */
extern u8 D_803B4FC0[0x1800]; /* a blend's data, built and its copies */
extern u8 D_803B67C0[0x1800]; /* a blend's data, built and its copies */
extern u8 D_803B7FC0; /* the spline's four keys */
extern u8 D_803B7FC1; /* the spline's four keys */
extern u8 D_803B7FC2; /* the spline's four keys */
extern u8 D_803B7FC3; /* the spline's four keys */

/* hd_code 56040.rodata */
extern f32 D_8030D870; /* a full turn, in the keys' angles / 16 */

/* hd_code 5CB60.bss */
extern u8 D_803BE73A; /* the vehicle the player starts in */

/* hd_code 5FD50.bss */
extern u32 D_803BEB80[0x1000]; /* the task's output */
extern u32 D_803C2B80; /* ... its size */
extern QuadNode *D_803C2B88; /* the node stack's top */
extern QuadNode D_803C2B90[100]; /* the node stack */
extern s16 D_803C2EB0[0xFC]; /* the keys drawn (terrain_dl) */
extern s16 D_803C30A8[100]; /* the visible cells, ascending, -1 at the end */
extern s16 *D_803C3170; /* the end of ... */
extern s16 D_803C3178[100]; /* ... the cells found visible in this walk */
extern uintptr_t D_803C3240; /* the animation's texture (0: the list's own), as a G_SETTIMG has it */
extern uintptr_t D_803C3244; /* ... the one it blends into */
extern u16 D_803C3248; /* game frames before the walk's next step */
extern u8 D_803C324A; /* the animation blends */
extern u8 D_803C324B; /* ... by this much */

/* hd_code 60D50.data */
extern s16 D_80305B90[][3]; /* by D_803BE73A */

/* hd_code 60F60.bss */
extern u8 D_803C3250[0x1000]; /* the stream's copy */
extern TexDecode *D_803C4B54; /* the next to do */
extern TexDecode D_803C4B58; /* the decode of a texture loaded now */
extern s32 D_803C4F30[16]; /* a matrix to build in */
extern Mtx D_803C4F70[EFFECT_SLOTS]; /* the sprites' matrices, a slot's each: one frame's */
extern Mtx D_803C5370[EFFECT_SLOTS]; /* ... the other's */
extern Gfx D_803C5770[]; /* 0x180 commands each */
extern Gfx D_803C6370[]; /* 0x180 commands each */
extern Gfx D_803C6F70[]; /* 0x180 commands each */
extern Gfx D_803C7B70[]; /* 0x180 commands each */
#define EFFECT_VTX 0x100
extern Vtx D_803C8770[EFFECT_VTX]; /* the sprites' quads, 4 a cell: one frame's */
extern Vtx D_803C9770[EFFECT_VTX]; /* ... the other's */
#define EFFECT_CELLS 16
#define EFFECT_CELL_SIZE 0x1000
extern u8 D_803CA770[EFFECT_CELLS][EFFECT_CELL_SIZE]; /* the sprites' texture cells (texels): one frame's */
extern u8 D_803DA770[EFFECT_CELLS][EFFECT_CELL_SIZE]; /* ... the other's */
extern Gfx *D_803EB780; /* the effects' two display lists */
extern Gfx *D_803EB784; /* the effects' two display lists */

/* hd_code 60F60.data */
extern void *D_80305C10[]; /* the animations kept in the heap's pieces, NULL at the end */
extern char D_80305C34[];
extern char D_80305C48[];

/* hd_code 62740.bss */
extern s32 D_803EBB58[16]; /* its scratch matrix */
extern s32 D_803EBB98[16]; /* the product's scratch matrix */
extern GroundTri D_803EBBD8; /* a grid triangle's room, for a swap (func_802A9CAC) */
extern f32 D_803EBBF0; /* gravity */
extern f32 D_803EBBF4;
extern s32 D_803EBBF8;
extern s32 D_803EBBFC; /* the ceiling's height above it (func_802AC0BC) */
extern GroundTri *D_803EBC00; /* the grid cell looked in last ... */
extern GroundTri *D_803EBC04; /* ... its end */
extern GroundTri *D_803EBC08; /* the triangle found there */
extern ObjectTri D_803EBDB0[N_OBJECT_TRIS]; /* the moving objects' ground triangles, to D_803EBBEC */
extern s32 D_803ED398[4]; /* its height */
extern s32 D_803ED3A8[4]; /* the ground's height under it */
extern s16 D_803ED3E8; /* an angle func_802A94A4 turns by */
extern u8 D_803ED3EA[4]; /* the moving object it stands on (0: none) */
extern u8 D_803ED3EE[4]; /* in the air (1) this frame */
extern u8 D_803ED3F2[3]; /* the material under it */
extern u8 D_803ED3F6;
extern u8 D_803ED3F7;
extern u8 D_803ED3F8; /* frames since the turning sound */
extern f32 D_803ED3FC; /* its pitch, and the speed's part in it */
extern s16 D_803ED402; /* the wheels' spans: along, across */
extern s16 D_803ED404; /* the wheels' spans: along, across */
extern s16 D_803ED406; /* the heading, for the shadow */
extern u8 D_803ED40B; /* the vehicle's wheels make a sound landing */
extern u8 D_803ED40E;
extern u8 D_803ED40F;
extern u8 D_803ED410; /* the vehicle is one point (all its wheel offsets 0) */

/* hd_code 62740.data */
extern f64 D_80305C50;
extern RateOverride D_80305C58[];

/* hd_code 62740.rodata */
extern f32 D_8030D890; /* its pitch, and the speed's part in it */

/* hd_code 679E0.bss */
extern s32 D_803ED420[16];

/* hd_code 69944.data */
extern f32 D_80305C70; /* 2 pi */
extern f32 D_80305C74; /* pi */
extern f32 D_80305C78; /* pi / 2 */
extern f32 D_80305C7C; /* cos's coefficients */
extern f32 D_80305C80; /* sin's */
extern f32 D_80305C84; /* cos's coefficients */
extern f32 D_80305C88; /* sin's */
extern f32 D_80305C8C; /* cos's coefficients */
extern f32 D_80305C90; /* sin's */
extern f32 D_80305C94[2]; /* cos's coefficients (x^8's, then 1/65536, the original's sin's) */
extern f32 D_80305C9C; /* 65536 */
extern f32 D_80305CA0; /* 2 pi / 4096 */

/* hd_code 69BB0.bss */
extern s32 D_803ED814; /* the coordinate it walks out to */
extern s32 D_803ED81C; /* the ground's height under it */
extern s16 D_803ED820; /* part 1's frame, last time */
extern u16 D_803ED822; /* the heading it turns to against a wall (D_803A7425) */
extern s8 D_803ED824; /* turning to D_803ED822 */
extern u8 D_803ED825; /* it can get out */
extern u8 D_803ED827; /* getting out (func_802AE888) */
extern u8 D_803ED828; /* the side it gets out on: 0 +z, 1 -z, 2 +x, 3 -x */
extern u8 *D_803ED82C; /* two 0xC80-byte buffers, one per frame */
extern u8 *D_803ED830;

/* hd_code 69BB0.data */
extern s8 D_80305CB0[]; /* its parts' collision (56040's func_8029A800), to -1 */
extern ExitSpot D_80305CB1[]; /* where to get out of a vehicle, to a level of -1 */

/* hd_code 6B4A0.bss */
extern s32 D_803EDBE8; /* x, y, z */
extern s32 D_803EDBEC; /* x, y, z */
extern s32 D_803EDBF0; /* x, y, z */
extern struct VehicleModel *D_803EDBF4; /* its model file */
extern u8 *D_803EDBF8; /* two 0x800-byte buffers, one per frame */
extern u8 *D_803EDBFC;
extern u16 D_803EDC02; /* the heading it turns to against a wall (D_803A7425) */
extern s8 D_803EDC04; /* turning to it */
extern u8 D_803EDC05; /* the rams' extension, 0..100 */
extern u8 D_803EDC06; /* frames until the rams can fire again */

/* hd_code 6B4A0.data */
extern s8 D_80305CE0[]; /* its parts' collision (56040's func_8029A800), to -1 */

/* hd_code 6C5E0.bss */
extern s32 D_803EDFB8; /* x, y, z */
extern s32 D_803EDFBC; /* x, y, z */
extern s32 D_803EDFC0; /* x, y, z */
extern struct VehicleModel *D_803EDFC4; /* its model file */
extern u8 *D_803EDFC8; /* two 0x1400-byte buffers, one per frame */
extern u8 *D_803EDFCC;
extern SndState *D_803EDFD0; /* its sound while it is in */
extern u16 D_803EDFD4; /* the heading it turns to against a wall (D_803A7425) */
extern s16 D_803EDFD6; /* the step sounds' last frame */
extern s8 D_803EDFD8; /* turning to it */
extern u8 D_803EDFD9;
extern u8 D_803EDFDA; /* facing the way the wall allows (within MAGOO_FACING) */

/* hd_code 6C5E0.data */
extern s8 D_80305CF0[]; /* its parts' collision (56040's func_8029A800), to -1 */

/* hd_code 6E200.bss */
extern SndState *D_803EE388; /* its boost's sound, while it plays */
extern s32 D_803EE38C; /* x, y, z */
extern s32 D_803EE390; /* x, y, z */
extern s32 D_803EE394; /* x, y, z */
extern struct VehicleModel *D_803EE398; /* its model file */
extern u8 *D_803EE39C; /* two 0x800-byte buffers, one per frame */
extern u8 *D_803EE3A0;
extern f32 D_803EE3A4; /* part 3's lift, 0..1 */
extern u16 D_803EE3A8; /* its turn rate (func_802A7FD8) */
extern u16 D_803EE3AA; /* the heading it turns to against a wall (D_803A7425) */
extern s16 D_803EE3AC; /* the dust's size after a boost */
extern u8 D_803EE3AE; /* frames until the next sparks */
extern u8 D_803EE3AF; /* part 2's lever, 0..100 */
extern s8 D_803EE3B0; /* turning to D_803EE3AA */
extern u8 D_803EE3B2; /* frames without the throttle or the boost after a hit */
extern u8 D_803EE3B3; /* boosting */
extern s32 D_803EE768; /* x, y, z */
extern s32 D_803EE76C; /* x, y, z */
extern s32 D_803EE770; /* x, y, z */
extern struct VehicleModel *D_803EE774; /* its model file */
extern u8 *D_803EE778; /* two 0x800-byte buffers, one per frame */
extern u8 *D_803EE77C;
extern f32 D_803EE780; /* part 2's (the blade's) lift, 0..1 */
extern u16 D_803EE784; /* its turn rate (func_802A7FD8) */
extern u16 D_803EE786; /* the heading it turns to against a wall (D_803A7425) */
extern u8 D_803EE788; /* frames until the next sparks */
extern s8 D_803EE789; /* turning to D_803EE786 */
extern u8 D_803EE78A; /* frames without the throttle after a hit */

/* hd_code 6E200.data */
extern s8 D_80305D00[]; /* Skyfall's parts' collision (56040's func_8029A800), to -1 */
extern s8 D_80305D10[]; /* Ramdozer's parts' collision (56040's func_8029A800), to -1 */

/* hd_code 71140.bss */
extern s32 D_803EEB38; /* x, y, z */
extern s32 D_803EEB3C; /* x, y, z */
extern s32 D_803EEB40; /* x, y, z */
extern struct VehicleModel *D_803EEB44; /* its model file */
extern u8 *D_803EEB48; /* two 0x800-byte buffers, one per frame */
extern u8 *D_803EEB4C;
extern f32 D_803EEB50; /* the suspension, 0..1 (0.5 level) */
extern f32 D_803EEB54; /* the bed's tilt, 0..1 (0.5 level) */
extern u16 D_803EEB58; /* its turn rate (slower with L or R) */
extern u16 D_803EEB5A; /* the heading it turns to against a wall (D_803A7425) */
extern s16 D_803EEB5C; /* the heading the wheels turn from */
extern u8 D_803EEB5E; /* frames until the next sparks */
extern u8 D_803EEB5F; /* the cab's lean, 0..100 */
extern s8 D_803EEB60; /* turning to it */
extern s8 D_803EEB61; /* a sound to play this frame, or -1 */

/* hd_code 71140.data */
extern s8 D_80305D20[]; /* its parts' collision (56040's func_8029A800), to -1 */

/* hd_code 72B80.bss */
extern s32 D_803EEF18; /* x, y, z */
extern s32 D_803EEF1C; /* x, y, z */
extern s32 D_803EEF20; /* x, y, z */
extern struct VehicleModel *D_803EEF24; /* its model file */
extern u8 *D_803EEF28; /* two 0x100-byte buffers, one per frame */
extern u8 *D_803EEF2C;
extern u16 D_803EEF30; /* the heading it turns to against a wall (D_803A7425) */
extern u8 D_803EEF32; /* frames until the next sparks */
extern s8 D_803EEF33; /* turning to it */
extern u8 D_803EEF34; /* frames without the throttle after a hit */
extern SndState *D_803EF2E8; /* its rotor's sound, while the player is near */
extern struct VehicleModel *D_803EF2F8; /* its model file */
extern u8 *D_803EF2FC; /* two 0x800-byte buffers, one per frame */
extern u8 *D_803EF300;
extern s32 D_803EF304; /* the height it flies at */
extern s32 D_803EF31C; /* the ground's height under it */
extern s32 D_803EF320; /* the distance to go, last frame */
extern s16 D_803EF324; /* its turn a frame (4 hovering) */

/* hd_code 72B80.data */
extern s8 D_80305D30[]; /* the hotrod's parts' collision (56040's func_8029A800), to -1 */
extern char D_80305D40[]; /* "moving to zoom2\n" */

/* hd_code 75490.bss */
extern SndState *D_803EF6D8; /* its engine's sound, while the player is near */
extern s32 D_803EF6E8; /* how far it goes before D_803EF710, D_803EF711 */
extern s32 D_803EF6EC; /* how far it goes before D_803EF710, D_803EF711 */
extern s32 D_803EF6F4; /* where it started: x, z */
extern s16 D_803EF6FC; /* its top speed */
extern u8 D_803EF6FE; /* frames before the countdown's effect */
extern u8 D_803EF700; /* the effect's frames */
extern u8 D_803EF701; /* the effect has started */
extern u8 *D_803EF704; /* two 0xC00-byte buffers, one per frame */
extern u8 *D_803EF708;
extern struct VehicleModel *D_803EF70C; /* its model file */
extern u8 D_803EF710; /* it is far enough on to hit the parts' collision */
extern u8 D_803EF711; /* ... and the buildings' */
extern s32 D_803EFAC8; /* x, y, z */
extern s32 D_803EFACC; /* x, y, z */
extern s32 D_803EFAD0; /* x, y, z */
extern struct VehicleModel *D_803EFAD4; /* its model file */
extern SndState *D_803EFAD8; /* its three sounds: the arm's, the turn's, the grab's */
extern SndState *D_803EFADC;
extern SndState *D_803EFAE0;
extern u8 *D_803EFAE4; /* two 0x800-byte buffers, one per frame */
extern u8 *D_803EFAE8;

/* hd_code 75490.data */
extern s8 D_80305D60[]; /* the carrier's parts' collision (56040's func_8029A800), to -1 */
extern CarrierSpeed D_80305D62[];
extern CarrierRange D_80305D74[];
extern s8 D_80305DF0[]; /* the crane's parts' collision, to -1 */

/* hd_code 772A0.bss */
extern s32 D_803EFE98; /* x, y, z */
extern s32 D_803EFE9C; /* x, y, z */
extern s32 D_803EFEA0; /* x, y, z */
extern struct VehicleModel *D_803EFEA4; /* its model file */
extern u8 *D_803EFEA8; /* two 0x800-byte buffers, one per frame */
extern u8 *D_803EFEAC;
extern s32 D_803EFEC0; /* frames since it was last at each end */
extern s32 D_803EFEC4; /* frames since it was last at each end */
extern u8 D_803EFEC9; /* the wheels' sparks: frames to wait */
extern u8 D_803EFECA;

/* hd_code 772A0.data */
extern s8 D_80305E00[]; /* its parts' collision (56040's func_8029A800), to -1 */

/* hd_code 77E20.bss */
extern Mtx D_803F24D0[40]; /* the falling groups' matrices (FALL_MTX), one set per frame */
extern Mtx D_803F2ED0[40];
extern s32 D_803F38D0[16]; /* a matrix being made */
extern Mtx *D_803F7658; /* the falling groups' shadows' matrices */
extern Mtx *D_803F765C; /* the next free matrix */
extern s32 D_803F7660;
extern s32 D_803F7664; /* where a moving building is now */
extern s32 D_803F7668; /* where a moving building is now */
extern s32 D_803F766C; /* where a moving building is now */
extern s32 D_803F7670;
extern s32 D_803F7674;
extern s32 D_803F7678;
extern s16 D_803F767C;
extern s16 D_803F767E;
extern s16 D_803F7680;
extern s32 D_803F7684;
extern s32 D_803F7688;
extern u8 *D_803F77D4; /* the part numbers hit this frame (D_803F77D8...) */
extern u8 D_803F77D8[];
extern u8 *D_803F77E4; /* and last frame's (D_803F77E8...) */
extern u8 D_803F77E8[];
extern s32 D_803F77F4; /* the frames of the last push, of the last hit */
extern s32 D_803F77F8; /* the frames of the last push, of the last hit */
extern s16 D_803F77FC; /* the push's direction (its sign) */
extern u16 D_803F77FE; /* the damage of the last hit */
extern u8 D_803F7800;
extern u8 D_803F7801;
extern u8 D_803F7802;
extern u8 D_803F7803;
extern u8 D_803F7804; /* it crashes through what it hits (77E20) */
extern u8 D_803F7805;
extern u8 D_803F7807;
extern u8 D_803F7808;
extern u8 D_803F7809;
extern s8 D_803F780A;
extern u8 D_803F780B;
extern u8 D_803F780C;
extern u8 D_803F780D;
extern u8 D_803F780E;
extern u8 D_803F780F;
extern u8 D_803F7810;
extern u8 D_803F7811;
extern u8 D_803F7812; /* set on getting out (not by us.v10) */

/* hd_code 77E20.data */
extern HitRule D_80305E10[];
extern s16 D_80305E38[];
extern u8 D_80305E50[];
extern u8 *D_80306270[];
extern u8 D_8030631F[];
extern s8 D_8030633C[]; /* the building kinds whose effects sound (func_802BFBF4), to -1 */
extern ChanceTables D_80306344;

/* hd_code 7F8B0.bss */
extern u8 *D_803F7830; /* the gzip call's source and destination */
extern u8 *D_803F7834;
extern s16 D_803F7840; /* (Ramdozer's speed at its frame's start; 0 here) */
extern SndState *D_803F7848; /* the second one, while D_80370C1A/B */
extern u8 D_803F784C[4]; /* [0] whether that one is wanted */

/* hd_code 80280.bss */
extern s32 D_803F7BF8; /* x, y, z */
extern s32 D_803F7BFC; /* x, y, z */
extern s32 D_803F7C00; /* x, y, z */
extern struct VehicleModel *D_803F7C04; /* its model file */
extern u8 *D_803F7C08; /* two 0x1000-byte buffers, one per frame */
extern u8 *D_803F7C0C;
extern SndState *D_803F7C18; /* its jets' sound, while they play */
extern SndState *D_803F7C1C; /* its flight's */
extern s32 D_803F7C20; /* frames since it was last dropping (mode 3) */
extern s32 D_803F7C24; /* frames since it was last slamming (mode 4) */
extern f32 D_803F7C28; /* parts 3's and 4's tilt, 0..1 */
extern f32 D_803F7C2C; /* parts 3's and 4's tilt, 0..1 */
extern u16 D_803F7C30; /* the heading it turns to against a wall (D_803A7425) */
extern s16 D_803F7C32; /* part 6's frame, last time */
extern s8 D_803F7C36; /* turning to D_803F7C30 */
extern u8 D_803F7C37; /* no throttle while set */
extern u8 D_803F7C38; /* frames without the throttle */
extern u8 D_803F7C39; /* hit something this frame */
extern u8 D_803F7C3A; /* frames until the jets' next sparks */
extern s8 D_803F7C3B; /* the jets' flames' size, 0..50 */
extern u8 D_803F7C3C; /* the steering rate in the air */
extern u8 D_803F7C3D; /* frames the jets go on firing */
extern u8 D_803F7C3E; /* the jets fire this frame */
extern u8 D_803F7C40; /* the slam's count */
extern u8 D_803F7C41; /* frames in the air, counting down */
extern u8 D_803F7C42; /* last frame's B and on-the-ground (VS_AIRBORNE[0]) */
extern u8 D_803F7C43; /* last frame's B and on-the-ground (VS_AIRBORNE[0]) */
extern u8 D_803F7C44; /* L's presses counted, and the frames left for the next */
extern u8 D_803F7C45; /* L's presses counted, and the frames left for the next */
extern u8 D_803F7C46; /* R's */
extern u8 D_803F7C47; /* R's */
extern u8 D_803F7C48; /* its brake (func_802C7F28) */
extern u8 D_803F7C49; /* the J-Bomb flies: it passes ground far above */
extern u8 D_803F7C4A; /* the slam's push still to come */
extern u8 D_803F7C4B; /* frames standing still before it lands */

/* hd_code 80280.data */
extern u8 D_803063F0[]; /* the share of the groups a medal wants, by medal */
extern s8 D_80306400[]; /* its parts' collision (56040's func_8029A800), to -1 */

/* hd_code 83910.bss */
extern s32 D_803F8748[9]; /* x, y, z of each */
extern struct VehicleModel *D_803F876C[3]; /* their model files */
extern u8 *D_803F8778[6]; /* their buffer pairs (0x800 bytes each) */
extern u8 D_803F8790[3]; /* bumped (turned back once until clear) */

/* hd_code 83910.data */
extern s8 D_80306410[]; /* their parts' collision (56040's func_8029A800), to -1 */

/* hd_code 853D0.bss */
extern s32 D_803F8B48; /* x, y, z */
extern s32 D_803F8B4C; /* x, y, z */
extern s32 D_803F8B50; /* x, y, z */
extern struct VehicleModel *D_803F8B54; /* its model file */
extern u8 *D_803F8B58; /* two 0x700-byte buffers, one per frame */
extern u8 *D_803F8B5C;
extern f32 D_803F8B60; /* the lean, 0..1 (0.5 upright) */
extern s32 D_803F8B64; /* the wheelie: its speed, its frames, where it started */
extern s32 D_803F8B68; /* the wheelie: its speed, its frames, where it started */
extern s32 D_803F8B6C; /* the wheelie: its speed, its frames, where it started */
extern u16 D_803F8B70; /* the wheelie's boosts so far */
extern u16 D_803F8B74; /* the heading it turns to against a wall (D_803A7425) */
extern u8 D_803F8B76; /* frames until the next sparks */
extern u8 D_803F8B77;
extern s8 D_803F8B78; /* turning to it */
extern s8 D_803F8B79; /* a sound to play this frame, or -1 */
extern u8 D_803F8B7A; /* frames without the throttle after a hit */
extern u8 D_803F8B7B; /* bounced (once, until it is clear) */
extern s8 D_803F8B7C; /* in a wheelie */
extern u8 D_803F8B7D; /* frames until the next missile */
extern u8 D_803F8B7E; /* the launcher that fires next */

/* hd_code 853D0.data */
extern s8 D_80306420[]; /* its parts' collision (56040's func_8029A800), to -1 */

/* hd_code 86F60.bss */
extern s32 D_803F8F28; /* x, y, z */
extern s32 D_803F8F2C; /* x, y, z */
extern s32 D_803F8F30; /* x, y, z */
extern struct VehicleModel *D_803F8F34; /* its model file */
extern u8 *D_803F8F38; /* two 0x100-byte buffers, one per frame */
extern u8 *D_803F8F3C;
extern u16 D_803F8F40; /* the heading it turns to against a wall (D_803A7425) */
extern u8 D_803F8F42; /* frames until the next sparks */
extern s8 D_803F8F43; /* turning to it */
extern u8 D_803F8F44; /* frames without the throttle after a hit */
extern u8 D_803F8F45; /* the siren's lights: a step, 2..13 */

/* hd_code 86F60.data */
extern s8 D_80306430[]; /* its parts' collision (56040's func_8029A800), to -1 */

/* hd_code 88160.bss */
extern s32 D_803F92F8; /* x, y, z */
extern s32 D_803F92FC; /* x, y, z */
extern s32 D_803F9300; /* x, y, z */
extern struct VehicleModel *D_803F9304; /* its model file */
extern u8 *D_803F9308; /* two 0x100-byte buffers, one per frame */
extern u8 *D_803F930C;
extern u16 D_803F9310; /* the heading it turns to against a wall (D_803A7425) */
extern u8 D_803F9312; /* frames until the next sparks */
extern s8 D_803F9313; /* turning to it */
extern u8 D_803F9314; /* frames without the throttle after a hit */

/* hd_code 88160.data */
extern s8 D_80306440[]; /* its parts' collision (56040's func_8029A800), to -1 */

/* hd_code 89250.bss */
extern s32 D_803F9320; /* a pushed object's position */
extern s32 D_803F9324; /* a pushed object's position */
extern s16 D_803F9328; /* and its speed */
extern u16 D_803F932A; /* the damage a hit does */
extern u8 D_803F932C; /* the object under the last ground test */
extern u8 D_803F932D; /* a hit on a crate, on the player's own kind */
extern u8 D_803F932E; /* a hit on a crate, on the player's own kind */

/* hd_code 89250.data */
extern s8 D_80306450[]; /* its parts' collision kinds (56040's func_8029A800), to -1 */

/* hd_code 8A2E0.bss */
extern Vtx D_803FBAB0[2][8]; /* each one's box, its eight corners */
extern struct VehicleModel *D_803FBBD8; /* their model */
extern Anim D_803FBBE0[32]; /* the dish's parts, turning and still */
extern Anim D_803FBEE0[32]; /* the dish's parts, turning and still */
extern u8 *D_803FC1E0; /* the turning parts' two buffers */
extern u8 *D_803FC1E4; /* the turning parts' two buffers */
extern u8 *D_803FC1E8; /* the still ones' */
extern u8 *D_803FC1EC; /* the still ones' */
extern u8 D_803FC1F0; /* how many */

/* hd_code 8AEE0.bss */
extern s32 D_803FC5A8; /* x, y, z */
extern s32 D_803FC5AC; /* x, y, z */
extern s32 D_803FC5B0; /* x, y, z */
extern struct VehicleModel *D_803FC5B4; /* its model file */
extern u8 *D_803FC5B8; /* two 0x100-byte buffers, one per frame */
extern u8 *D_803FC5BC;
extern u16 D_803FC5C0; /* the heading it turns to against a wall (D_803A7425) */
extern u8 D_803FC5C2; /* frames until the next sparks */
extern s8 D_803FC5C3; /* turning to it */
extern u8 D_803FC5C4; /* frames without the throttle after a hit */
extern s32 D_803FC978; /* x, y, z */
extern s32 D_803FC97C; /* x, y, z */
extern s32 D_803FC980; /* x, y, z */
extern struct VehicleModel *D_803FC984; /* its model file */
extern u8 *D_803FC988; /* two 0x1400-byte buffers, one per frame */
extern u8 *D_803FC98C;
extern SndState *D_803FC990; /* its sound while it is in */
extern u16 D_803FC994; /* the heading it turns to against a wall (D_803A7425) */
extern s16 D_803FC996; /* the step sounds' last frame */
extern s8 D_803FC998; /* turning to it */
extern u8 D_803FC999;
extern u8 D_803FC99A; /* facing the way the wall allows (within SUIT_FACING) */

/* hd_code 8AEE0.data */
extern s8 D_80306460[]; /* their parts' collision (56040's func_8029A800), to -1 */
extern s8 D_80306470[]; /* their parts' collision (56040's func_8029A800), to -1 */

/* hd_code 8DDB0.bss */
extern struct VehicleModel *D_803FCD54; /* its model file */
extern u8 *D_803FCD58; /* two 0x800-byte buffers, one per frame */
extern u8 *D_803FCD5C;
extern SndState *D_803FCD64; /* its engine's sound */
extern u8 D_803FCD72; /* the three waypoints' sounds, played */
extern u8 D_803FCD73; /* the three waypoints' sounds, played */
extern u8 D_803FCD74; /* the three waypoints' sounds, played */
extern u8 D_803FCD76; /* frames until the next exhaust, the next smoke */
extern u8 D_803FCD77; /* exhaust on */
extern u8 D_803FCD78; /* smoke on */
extern u8 D_803FCD79; /* frames until the next exhaust, the next smoke */
extern u8 D_803FCD7A; /* the screen shaking */

/* hd_code A44D0.data */
extern u16 D_802E8C90[];
extern u16 D_802E8C94[];

/* hd_code AFF00.data */
extern Gfx D_802F46C0[12][2]; /* a smoke cloud's commands: {as the model has it, as the cloud does} */
extern Gfx D_802F4780[6]; /* the dust's set-up */

/* hd_code BAF70.data: the carrier's explosion's dome (39050.c), from the ROM */
extern u8 D_802FF738[0x800]; /* its texture */
extern Vtx D_802FFF38[179]; /* its vertices, segment 6 */
extern Gfx D_80300A68[187]; /* its display list, to its G_ENDDL */


/* hd_code 7D9D0 (data in hd_code's .text, between the handwritten routines):
   the texture animations the vehicles' parts run (56040), the table of
   them, then the effects' sprites (60F60), and the table of those kept in
   the effects' heap */
extern TexAnim D_802C2190; /* the bulldozer's tracks */
extern TexAnim D_802C21A4; /* ... the other track */
extern TexAnim D_802C21B8; /* the bulldozer's part 3 */
extern TexAnim D_802C2208; /* a front wheel (the truck's, the front end's) */
extern TexAnim D_802C226C; /* ... the other */
extern TexAnim D_802C22D0; /* the suit's light */
extern TexAnim D_802C2308; /* its head (6C5E0) */
extern TexAnim D_802C2314; /* the flame (6E200) */
extern TexAnim D_802C2324; /* the siren's lights (86F60) */
extern TexAnim D_802C2348; /* ... the other */
extern TexAnim D_802C236C; /* the carrier's lights */
extern TexAnim D_802C2390; /* the rams (6B4A0) */
extern TexAnim *D_802C23B4[]; /* the texture animations, to (TexAnim *)-1 */
extern EffectAnim D_802C23F0;
extern EffectAnim D_802C24E8;
extern EffectAnim D_802C26D8;
extern EffectAnim D_802C2744;
extern EffectAnim D_802C28E4; /* a landing's */
extern EffectAnim D_802C2954; /* the sparks */
extern EffectAnim D_802C2984; /* the dust, a hit's */
extern EffectAnim D_802C29D0;
extern EffectAnim D_802C2A5C;
extern EffectAnim D_802C2A80;
extern EffectAnim D_802C2C70;
extern EffectAnim D_802C2E60;
extern EffectAnim D_802C3050;
extern EffectAnim D_802C3240;
extern EffectAnim D_802C3430;
extern EffectAnim D_802C3620;
extern EffectAnim D_802C37C0; /* the boost's */
extern EffectAnim D_802C37E4;
extern EffectAnim D_802C3804; /* the jets' */
extern EffectAnim D_802C382C;
extern EffectAnim D_802C3848;
extern EffectAnim D_802C386C;
extern EffectAnim D_802C3888;
extern EffectAnim D_802C399C;
extern EffectAnim D_802C3B44; /* the countdown's */
extern EffectAnim D_802C3C14;
extern EffectAnim D_802C3DD4;
extern EffectAnim D_802C3EB4;
extern EffectAnim *D_802C3FFC[]; /* the effects' sprites by kind (77E20, 679E0), to NULL */

/* hd_code 800DC (data in .text): 43A60.c's records and their lists ({n, s16[n]}) */
extern UnkStruct_8036EC30 D_802C48A0;
extern UnkStruct_8036EC30 D_802C4900;
extern UnkStruct_8036EC30 D_802C4948;
extern UnkStruct_8036EC30 D_802C4990;
extern UnkStruct_8036EC30 D_802C49D8;
extern s16 D_802C48C4[];
extern s16 D_802C48D0[];
extern s16 D_802C48D8[];
extern s16 D_802C4924[];
extern s16 D_802C4934[];
extern s16 D_802C4938[];
extern s16 D_802C496C[];
extern s16 D_802C497C[];
extern s16 D_802C4980[];
extern s16 D_802C49B4[];
extern s16 D_802C49C4[];
extern s16 D_802C49C8[];
extern s16 D_802C49FC[];
extern s16 D_802C4A08[];
extern s16 D_802C4A0C[];
extern UnkStruct_8036EC30 *D_802C4A20[]; /* to -1 */

#endif
