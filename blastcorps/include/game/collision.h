/*
 * The collision data the handwritten engine shares (hd_code 5CB60 builds it, 56040,
 * 89250, 8A080 and 77E20 read it):
 *
 *   - CollisionTri: a 0x60-byte triangle with its plane.  The level's
 *     (func_802A3D54/func_802A3DF8: the grid cells, D_803BDCA8 and
 *     D_803BDE40; func_802A3E9C: the walls, D_803BD308..D_803BD30C), the
 *     objects' (D_803B9890..D_803BD300, from their models: 56040's
 *     func_8029D24C, and the level's own: func_802A3F80), and the
 *     buildings' pieces (77E20).
 *   - Solid: a kind's bounding sphere (D_803A7300, 12 of them).
 *   - KindPart: the spheres that make up a kind (D_803A6B30, 100).
 *
 * port/engine/collision.h has the engine's functions on it.
 *
 * Positions are the game's (<< 5) >> 2 unless said otherwise.
 */
#ifndef GAME_COLLISION_H
#define GAME_COLLISION_H

#include "game/types.h"

typedef struct CollisionTri {
    /* 0x00 */ s64 nx, ny, nz;      /* the edges' cross product */
    /* 0x18 */ s64 d;               /* -(n . v[0]): n.p + d = 0 on the plane */
    /* 0x20 */ f32 nlen;            /* |n| */
    /* 0x24 */ f32 nlen2;           /* |n|^2 */
    /* 0x28 */ s32 v[3][3];         /* the corners */
    /* 0x4C */ u16 heading;         /* 12-bit: the way its face points in the
                                       ground plane (func_8029D56C; the level's
                                       from the file) */
    /* 0x4E */ u8 axis;             /* the normal's largest component: 0 z,
                                       1 y, 2 x (the one func_8029C0DC drops) */
    /* 0x4F */ u8 owner;            /* the kind (vehicle type) it belongs to,
                                       0 for the level's own */
    /* 0x50 */ u8 id;               /* its number within its owner (1 on),
                                       which D_803BC1D0's lists name */
    /* 0x51 */ u8 active;           /* tested at all */
    /* 0x52 */ u16 group;           /* a building's damage group (1 on) */
    /* 0x54 */ u8 side;             /* a wall's: the side of its plane the
                                       vehicle was on (1, 2; 0 not yet) */
    /* 0x55 */ u8 unk55;            /* 1: pushes the camera both ways */
    /* 0x56 */ u8 unk56;            /* faces away (func_8029D56C turned its
                                       heading round) */
    /* 0x57 */ u8 group2;           /* a group whose destruction brings it back */
    /* 0x58 */ u8 pushes;           /* it turns the camera (func_802BF264) */
    /* 0x59 */ u8 unk59;            /* a sound for D_803BE738 on a hit */
} CollisionTri;
SIZE_CHECK(CollisionTri, 0x60);

/* A ground triangle as the level file and the models have it: the
   level's grid of them (LevelHeader.terrain, D_803BDB10's cells), the
   water's (LevelHeader.collisionFixes, D_803BDAF4 to D_803BDAF8) and a
   building model's (Model.unk24 to unk28, the buildings' MS_TRIS) */
typedef struct GroundTri {
    /* 0x00 */ s16 v[3][3];         /* the corners, whole units (>> 5) */
    /* 0x12 */ u8 tag;              /* the grid's: its material (1 dirt, 2 road,
                                       3 grass, 5 pond, 0x67 gravel); a
                                       model's: its damage group */
    /* 0x13 */ u8 flag;             /* the grid's: solid (a search stops at
                                       it); a model's: gone (not ground) */
} GroundTri;
SIZE_CHECK(GroundTri, 0x14);

/* a moving object's ground triangle (62740's func_802AABE4 places them,
   D_803EBDB0 to D_803EBBEC) */
typedef struct ObjectTri {
    /* 0x00 */ s32 v[3][3];         /* the corners in the world */
    /* 0x24 */ s16 own[3][3];       /* and as the object's model has them */
    /* 0x36 */ u16 id;              /* the object's */
} ObjectTri;
SIZE_CHECK(ObjectTri, 0x38);
#define N_OBJECT_TRIS 100

/* a moving section's ground triangle, where its parts have put it this
   frame (77E20's func_802C2054, from the level's SectionTriFile; D_803F7828
   to D_803F782C) */
typedef struct SectionTri {
    /* 0x00 */ s32 v[3][3];         /* the corners (<< 5) */
    /* 0x24 */ u8 material;
    /* 0x25 */ u8 pad25[3];
} SectionTri;
SIZE_CHECK(SectionTri, 0x28);

/* a kind's bounding sphere: 0x14-byte records, to an `end` of -1 */
typedef struct Solid {
    /* 0x00 */ s32 x, y, z, r;
    /* 0x10 */ u8 kind;
    /* 0x11 */ s8 end;              /* -1 after the last; 1 live (placed this
                                       frame), 0 not */
} Solid;
SIZE_CHECK(Solid, 0x14);

/* the spheres a kind is made of: 0x14-byte records, to an `end` of -1 */
typedef struct KindPart {
    /* 0x00 */ s32 x, y, z, r;
    /* 0x10 */ u16 power;           /* the damage it does (func_802BEBB0) */
    /* 0x12 */ u8 kind;
    /* 0x13 */ s8 end;              /* -1 after the last; 1 placed, 0 not */
} KindPart;
SIZE_CHECK(KindPart, 0x14);

extern Solid D_803A7300[];
extern KindPart D_803A6B30[];

/* The level's and the objects' triangles */
extern CollisionTri D_803B9890[];               /* the objects', to D_803BD300 */
extern CollisionTri *D_803BD300;
extern CollisionTri *D_803BD308, *D_803BD30C;              /* the walls' */

/* D_803BC1D0..D_803BD304: the objects' switches (func_802A3F80, from
   LevelHeader.unk68): while the point is in a switch's area (kind 0: n
   2D triangles, (x, z) x 3 each, then a word of two halves, a height
   range) or its owner's parts are as listed (else: n (part, key) byte
   pairs), the listed triangles are off (func_8029D040): the level's (owner
   0) and the owner's own, by their ids */
typedef struct TriSwitch {
    /* 0x00 */ s32 area[0x31];
    /* 0xC4 */ u8 owner;
    /* 0xC5 */ u8 kind;
    /* 0xC6 */ u8 n;
    /* 0xC7 */ u8 nlevel;
    /* 0xC8 */ u8 level[8];
    /* 0xD0 */ u8 nown;
    /* 0xD1 */ u8 own[11];
} TriSwitch;
SIZE_CHECK(TriSwitch, 0xDC);
extern TriSwitch D_803BC1D0[];
extern TriSwitch *D_803BD304;           /* one past the last */

/* D_803BD310: the walls (func_802A3E9C): the kinds they stop, then their
   triangles (D_803BD308's); the word after them holds their count (its
   high byte) and whether the wall has sides (the next), which
   native-endian memory keeps as a word (native_sites.txt's x3).  On the
   N64 a wall has room for 0x3C triangles, and level 34's one wall has 96:
   the 61st is stored over the count and the flag (a count of 0x80 and a
   flag the wall doesn't have), and the rest over the next wall.  Here a
   wall has room for as many as its count can say (asm2c.py's GROWN). */
#define NWALLS 8
#define WALL_KINDS 7
#define WALL_TRIS_MAX 0xFF
typedef struct Wall {
    /* 0x00 */ u8 nkinds;
    /* 0x01 */ u8 kinds[WALL_KINDS];
    /* 0x08 */ CollisionTri *tris[WALL_TRIS_MAX];
    /* 0x404 */ u32 info;
} Wall;
SIZE_CHECK_C(Wall, 0x408);
extern Wall D_803BD310[NWALLS];
#define WALL_COUNT(w) ((w)->info >> 24)
#define WALL_SIDED(w) (((w)->info >> 16) & 0xFF)

/* 8A080's objects to collide with, and the holes' triangles */
#define N_COLLISION_OBJECTS 25  /* D_803FB8B8's entries */
#define KEY_FREE (-1)           /* an entry no object has */
#define N_HOLE_TRIS 100         /* D_803F9330's triangles */

typedef struct CollisionObject {
    /* 0x00 */ s32 key;         /* KEY_FREE: free */
    /* 0x04 */ s32 x, y, z;
    /* 0x10 */ s32 r;           /* its sphere's radius */
} CollisionObject;
SIZE_CHECK(CollisionObject, 0x14);

extern CollisionObject D_803FB8B8[N_COLLISION_OBJECTS];
extern CollisionTri D_803F9330[N_HOLE_TRIS];

#endif
