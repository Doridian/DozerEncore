#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include "game/types.h"

/*
 * The models of the model table (docs/ASSETS.md: model_table_ROM_START,
 * 512 offsets; the gzip pairs la*, ch*, co*, ...): func_802A2A98 (hd_code
 * 5CB60, handwritten) DMAs model i, inflates it and its display list onto
 * the heap (func_802C4108 twice), fixes it up (func_802A44E4) and returns it
 * in $s0.  The buildings load theirs this way (func_802A1D54; Building.model
 * points at it), as do the level's other models.
 *
 * This is the header as the code reads it: ROM data, relocated in place.
 * The AssetOffset fields are offsets from the model's start that the code
 * adds to its address; nothing in it is a stored pointer.  The loader also
 * writes into it (unk4, unk6, unkE, and the vertices), so each building's
 * copy is its own.  Fields not listed are never read by the
 * code that was analysed (tools/fieldscan.py).
 */
typedef struct Model {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u8 unk4;              /* set to 2 by func_802A2164; the buildings' strength (damage / it; 1 counts
                                        for the value only, 0xFF not at all) */
    /* 0x05 */ u8 unk5;              /* 0..6 in the ROM's models */
    /* 0x06 */ u8 unk6;              /* LevelBuilding.unk9 (func_802A1D54), summed into D_8036EB93 */
    /* 0x07 */ u8 unk7;
    /* 0x08 */ s32 unk8;             /* 10, 40000, 200000, ... in the ROM's models */
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u16 unkE;             /* LevelBuilding.behavior (func_802A1D54) */
    /* 0x10 */ AssetOffset unk10;    /* the display list's head, */
    /* 0x14 */ AssetOffset unk14;    /* the end of its textures (func_802A08E4), */
    /* 0x18 */ AssetOffset unk18;    /* and its end (the buildings' MS_DL_END) */
    /* 0x1C */ AssetOffset unk1C;    /* the end of vtx[] */
    /* 0x20 */ AssetOffset unk20;
    /* 0x24 */ AssetOffset unk24;    /* a table of 0x10-byte entries (func_802A26A8) */
    /* 0x28 */ AssetOffset unk28;
    /* 0x2C */ AssetOffset unk2C;
    /* 0x30 */ AssetOffset unk30;
    /* 0x34 */ AssetOffset unk34;
    /* 0x38 */ AssetOffset unk38;
    /* 0x3C */ AssetOffset unk3C;    /* u16 per group (the buildings' MS_FALLS) */
    /* 0x40 */ AssetOffset unk40;
    /* 0x44 */ AssetOffset unk44;
    /* 0x48 */ AssetOffset unk48;    /* bytes, read in pairs (func_802A21AC, func_802A26A8) */
    /* 0x4C */ AssetOffset unk4C;
    /* 0x50 */ Vtx vtx[1];           /* up to unk1C: func_802A26A8 moves them when unkE is 0, func_802A20F4
                                        colours them red */
} Model;
SIZE_CHECK(Model, 0x60);

/* the section of model m that its AssetOffset field `field` starts */
#define MODEL_PTR(m, field) ((u8 *)(m) + (m)->field)

/* Model.unk20, the buildings' shadow: a rectangle, whole units */
typedef struct ModelShadow {
    /* 0x0 */ s16 x0, z0, x1, z1;
} ModelShadow;

/* Model.unk2C's records, to unk30: each group's centre, whole units */
typedef struct GroupCentre {
    /* 0x0 */ s16 pos[3];
    /* 0x6 */ u8 pad6[2];
} GroupCentre;

/* Model.unk48's records, to unk4C: the collision triangles, 0x19 bytes
   each (read a byte at a time by func_802A21AC, so unaligned) */
typedef struct BuildingTri {
    /* 0x00 */ u8 v[18];            /* nine big-endian s16: the corners */
    /* 0x12 */ u8 heading[2];
    /* 0x14 */ u8 unk14;            /* CollisionTri.unk56 */
    /* 0x15 */ u8 group;            /* CollisionTri.group */
    /* 0x16 */ u8 pushes;           /* CollisionTri.pushes */
    /* 0x17 */ u8 group2;           /* CollisionTri.group2; not active */
    /* 0x18 */ u8 unk18;            /* CollisionTri.unk55 */
} BuildingTri;
SIZE_CHECK(BuildingTri, 0x19);

/*
 * Model.unk28's records, to unk2C: the model's animated textures
 * (func_802A2608 loads them; port/engine/77E20.c steps and draws them).
 * 0x10 + 4 (n - 1) bytes each.
 */
typedef struct AnimTex {
    /* 0x00 */ u32 texture;      /* the number of the texture the display list's G_SETTIMG has */
    /* 0x04 */ u8 n;             /* its frames */
    /* 0x05 */ u8 cur;           /* the one shown */
    /* 0x06 */ u8 kind;          /* 0 runs through them, 1 at random, else by the camera's heading */
    /* 0x07 */ u8 blends;        /* 0: one texture; else the next one and a blend (copy_dl) */
    /* 0x08 */ u32 blend;        /* 0..254 between the two (primitive colour) */
    /* 0x0C */ u16 lo;           /* kind 0: frames a step, 1: how often; else the headings' range */
    /* 0x0E */ u16 hi;           /* kind 0: the frames into this step */
    /* 0x10 */ u32 frames[1];    /* frame f >= 1's texture (its number) at frames[f - 1] */
} AnimTex;

/*
 * Model.unk38's records (the buildings' MS_GROUP_DLS, port/engine/
 * buildings.h): for each look of a group, the conditions on the groups'
 * damage that hide it (the first one is on its own group), then its
 * display lists for the two passes, as offsets from the model's start.  A
 * record is {u32 n; GroupCond cond[n]; GroupDls dls;}, up to Model.unk3C.
 */
typedef struct GroupCond {
    /* 0x0 */ u16 group;         /* 1-based */
    /* 0x2 */ u8 below;          /* hides it while the damage is under `limit`; 0: over it */
    /* 0x3 */ u8 limit;
} GroupCond;
typedef struct GroupDls {
    /* 0x0 */ AssetOffset dl0, dl0_end;
    /* 0x8 */ AssetOffset dl1, dl1_end;
} GroupDls;
#define GDL_N(r) (*(u32 *)(r))
#define GDL_COND(r) ((GroupCond *)((u8 *)(r) + 4))
#define GDL_GROUP(r) (GDL_COND(r)->group)
#define GDL_DLS(r, n) ((GroupDls *)((u8 *)(r) + 4 + (n) * 4))
#define GDL_NEXT(r) ((u8 *)GDL_DLS(r, GDL_N(r)) + sizeof(GroupDls))

#endif
