/*
 * The game C's globals (hd_code and hd_front_end, src/) that the engine
 * (port/engine) and the port read, by the file that defines them, declared
 * as it defines them.  The game's C files keep their own declarations: an
 * extern seen before a definition can change where IDO puts a .bss
 * variable (CLAUDE.md, "Data and symbols at link time").
 */
#ifndef GAME_GLOBALS_H
#define GAME_GLOBALS_H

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

/* hd_code/00000.c */
extern u8 D_802E8BD4;
extern OSMesgQueue D_803150A0;
extern OSMesgQueue D_80315180;
extern OSMesgQueue D_803153D8;
extern u8 D_803156F4;
extern s32 D_80358064; /* the game's frame in this mode */
extern u64 D_80364AA0;
extern s32 D_80358068; /* the frame count */
extern u16 D_8035807C;
extern s32 D_80358080; /* DMAs in flight */
extern s32 D_80358084; /* raw ones among them */
extern u8 D_803643D6;
extern u8 D_803643D7;
extern u8 D_803643D8;
extern u8 D_803643DB;
extern u8 D_803643DC;
extern u8 D_80364411; /* the player is over no ground (HEIGHT_NONE) */
extern u8 D_80364412;
extern f32 D_80364414; /* the camera's heading, degrees */
extern s16 D_8036444C; /* the camera's distance and height for the vehicle the player is in */
extern s16 D_8036444E; /* the box's height << 5, plus D_80364450 */
extern s16 D_80364450; /* the camera's distance and height for the vehicle the player is in */
extern u64 D_803649D8; /* this frame's random (osGetTime) */
extern s16 D_803649E0; /* the spin a falling group starts with */
extern s16 D_803649E2; /* the spin a falling group starts with */
extern s16 D_803649E4; /* the spin a falling group starts with */
extern s32 D_803649E8;
extern u8 D_803649ED;
extern s8 D_803649EE;
extern s32 D_80364A40;
extern s32 D_80364A58;
extern u8 D_80364A69;
extern u8 D_80364A6B;
extern u8 D_80364A6D;
extern u8 D_80364A6E; /* the level's ambient light */
extern s16 D_80364A72;
extern s32 D_80364AB0; /* set: restart the engine's pitch */
extern u8 D_80364AC1;
extern u8 D_80365060[5];

/* hd_code/14B30.c */
extern s32 D_802E8C74;
extern s32 D_802E8C78;

/* hd_code/168B0.c */
extern f32 D_802E8C84[2]; /* a glyph's advance: char text's, u16 text's */
extern u16 D_802E8C8C[2];
extern u16 D_803653B0[0x54]; /* the HUD font's glyph cache: each slot's texture (0 free) */

/* hd_code/17210.c */
extern u8 D_8036698C;

/* hd_code/1D990.c */
extern u8 D_80367B54;
extern u16 D_80367B58[4];
extern char D_80367B60[0x50];
extern char D_80367BB0[0xc];
extern s32 D_80367BBC;
extern s32 D_80367BC0;
extern u32 D_80367BC4;
extern u16 D_80367BC8;
extern u8 D_80367BD4;
extern u8 D_80367BD5;
extern s16 D_80367BD6;
extern s16 D_80367BD8;
extern u16 D_80367BF4;
extern u8 D_80367BF8;
extern u8 D_80367BF9;
extern u8 D_80367BFA;
extern u8 D_80367BFB;
extern u16 D_80367BFC;
extern LevelInfo *D_80367C04;
extern u8 D_80367C10; /* the level is one of 1D990.c's five (D_802E8F30): slower steering, gears doubled */
extern char D_80367C18[0x28];
extern char D_80367C40[0x28];
extern u16 D_80367C68[0x28];
extern u8 D_80367C70_jp[0x28];
extern u16 D_80367CB8[0x28];
extern char D_80367D10[0x18];
extern char D_80367D28[0x28];

/* hd_code/20460.c */
extern s32 D_80368030;
extern s32 D_80368040; /* the level's groups to destroy */
extern s32 D_80368044;
extern s32 D_80368048;

/* hd_code/22EE0.c */
extern u64 D_8036AFB0[0x900/sizeof(u64)];

/* hd_code/23C20.c */
extern u8 D_8036B964;
extern u8 D_8036B971;

/* hd_code/26570.c */
extern u16 D_802F4880[0x28];
extern Gfx D_802F98B0[0x10];
extern s32 D_802F9930;
extern char D_8036B980[0x28];
extern u8 D_8036BA48[0x50];
extern u8 D_8036BA98[0x64];
extern u32 D_8036BAFC;
extern u16 D_8036BB04;
extern f32 D_8036BB08;
extern s16 D_8036BB0C;
extern s8 D_8036BB0E;
extern u16 D_8036BB14;
extern u16 D_8036BB16;
extern s16 D_8036BB1A;
extern s16 D_8036BB1E;
extern s16 D_8036BB20;
extern f32 D_8036BB28;
extern f32 D_8036BB2C;
extern s32 D_8036BB30;
extern f32 D_8036BB34;
extern f32 D_8036BB38;
extern u16 D_8036BB3C;
extern u16 D_8036BB3E;
extern u32 D_8036BB40;
extern s32 D_8036BB44;

/* hd_code/2B3F0.c */
extern s32 D_802FA268;

/* hd_code/30C70.c */
extern s32 D_8036C7C8;

/* hd_code/32E00.c */
extern s16 D_8036CB2A;
extern s16 D_8036CB2C;
extern u8 D_8036CB2E;
extern u8 D_8036CB2F;

/* hd_code/39050.c */
extern u8 D_8036DCD4;
extern u8 D_8036DCD7;
extern s16 D_8036E4C8;

/* hd_code/409D0.c */
extern u8 D_8036EB92;
extern u8 D_8036EB93;

/* hd_code/30430.c */
extern u64 D_8036C778;
extern u8 D_8036C784;

/* hd_code/41930.c */
extern u8 D_802FDA60[0x10];
extern char D_8036EBA0[0x60];

/* hd_code/45BB0.c */
extern OSMesgQueue D_80370BF8; /* the SI's events */
extern s8 D_80370C11;
extern s8 D_80370C12;
extern s8 D_80370C13;
extern s8 D_80370C14;
extern u8 D_80370C1A;
extern u8 D_80370C1B;
extern s8 D_80370C2C;
extern s8 D_80370C2D;
extern s8 D_80370C34; /* 45BB0.c: the J-Bomb's own steering */
extern s8 D_80370C35; /* 45BB0.c: the stick plays the buttons (A and B don't roll) */
extern u8 D_80370C3C;

/* hd_code/46C20.c */
extern u32 *D_802FDB30; /* the compressed front end's ROM range */
extern u32 *D_802FDB34; /* the compressed front end's ROM range */
extern OSIoMesg D_80370C58;

/* hd_code/46F60.c */
extern u16 D_80370C70;
extern s16 D_80370C72;

/* hd_code/4B5E0.c */
extern Block D_8039C550[BLOCK_MAX];
extern s32 D_8039C710;
extern UnkStruct_8039C800 D_8039C800[HOLE_MAX];
extern u8 D_8039C940;

/* hd_code/50670.c */
extern u8 D_8039CA61; /* the level's extras: a carrier model's, its number; another */
extern u8 D_8039CA7E; /* the level's extras: a carrier model's, its number; another */

/* hd_code/52D70.c */
extern s16 D_8039CAB0; /* ... the other's offset */
extern s16 D_8039CAB2; /* ... the other's offset */
extern s16 D_8039CAB4; /* ... the other's offset */
extern u8 D_8039CAB6;
extern u8 D_8039CAB7; /* the level's extras: a carrier model's, its number; another */

/* hd_code/53820.c */
extern u8 D_8039CAF0[0x50][0x200]; /* the HUD font's glyph cache: 32x32 I4 textures */

/* hd_front_end/11530.c */
extern u16 D_8020E350[0x26];
extern u8 D_8021A8F0;
extern u8 D_8021A905; /* the level selected */
extern s8 D_8021A907; /* ... and the stick's next */
extern u8 D_8021A908;
extern f32 D_8021A90C, D_8021A910, D_8021A914; /* the camera's point on the globe */
extern f32 D_8021A91C, D_8021A920; /* its longitude and latitude */
extern u16 D_8021A924;
extern s16 D_8021AB2C;
extern PlayerInfo *D_8021AB30;

/* hd_front_end/1C40.c */
extern u16 D_802082D0_jp[10];
extern u16 D_802082E4_jp[10];
extern u16 D_802082F8_jp[10];
extern u16 D_8020830C_jp[10];
extern u16 D_80208320_jp[6];
extern u16 D_8020832C_jp[2];
extern u16 D_80208330_jp[8];
extern u16 D_80208340_jp[4];
extern u16 D_80208348_jp[8];
extern u8 D_802082FC[0x18]; /* the name entry's wheel: its characters (func_801EAA7C's) */
extern u8 D_80208314[0x3c];
extern u32 D_80208350[2]; /* how many are in the first */
extern f32 D_80215440, D_80215444, D_80215448, D_8021544C; /* the character in flight: its size */
extern f32 D_80215944, D_80215948, D_8021594C, D_80215950; /* ... where it is, where it goes */
extern s16 D_802154B2, D_802154B4; /* the wheel's angle, where it eases to */
extern u8 D_802154BC; /* the name's length */
extern s16 D_802154BE; /* the character in flight */
extern u8 D_80215924; /* the name's limit */
extern s32 D_80215458;
extern char D_80215470[0xa];
extern s16 D_802154D2;
extern s16 D_802154D4;
extern s32 D_802154DC;
extern f32 D_802154E0;
extern s32 D_802154EC;
extern s32 D_80215508[6];
extern u8 D_802155A0[0x300];
extern u8 D_80215902[3];
extern s16 D_80215910[2];
extern u8 D_80215914;
extern u8 D_8021592E;
extern u16 D_80215930[6];

/* hd_front_end/6790.c */
extern s8 D_802084C0;
extern s32 D_80215960;
extern s32 D_80215964;
extern f32 D_80215968;
extern f32 D_8021596C;
extern s32 D_80215970;
extern s16 D_80215974;
extern s16 D_80215976;
extern s32 D_80215978;
extern s16 D_802159B0;

/* hd_front_end/C450.c */
extern s32 D_80217B6C; /* the world map's view: 3 is the globe */
extern Mtx D_80217B70[7][4];

/* hd_front_end/E7B0.c */
extern u16 D_8020BFEC_jp[4];
extern u16 D_8020BFF4_jp[4];
extern u16 D_8020BFFC_jp[2];
extern char D_80218740[0x10][0x50];
extern u8 D_802189C0[0x10][0x11];
extern u8 D_80218AD0[0x10][5];
extern OSPfsState D_80218B20[0x10];
extern s32 D_80218D28;
extern OSThread D_80218D30;
extern s32 D_80218EF0;
extern OSMesgQueue D_80219EF8;
extern u16 D_80219F00_jp[0x20]; /* func_801F7410's result: a Pak file's name as u16 text */
extern OSMesg D_80219F10[8];
extern OSMesgQueue D_80219F30;
extern OSMesg D_80219F48[2];
extern OSMesgQueue D_80219F50;
extern OSMesg D_80219F68[8];
extern char D_80219F90[0x40];
extern char D_80219FB0[0x40];

#endif
