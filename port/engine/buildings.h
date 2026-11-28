/*
 * What hd_code 77E20 (the buildings and their destruction), 89250 (the
 * collision tests against them) and 8A2E0 (the communication point) share,
 * as the native code sees it (engine.h).
 *
 * A level's buildings are objects.h's Building records (D_803F4030 up to
 * D_803F7654).  Each has a model file (Building.model) and two heap blocks:
 * unk4..unk8 is a list of 0x60-byte pieces, the planes it collides with,
 * which the destruction switches off group by group.  The model file holds
 * offsets (from its start) to its sections (B_DL... below); a section ends where
 * the next one starts.  A building's damage is a byte per group, 0..100
 * (Building.damage, group g at damage[g - 1]); 100 is destroyed.
 *
 * Groups are numbered from 1 where the model's records and the pieces name
 * them, and from 0 where they index the building's arrays (B_DAMAGE and the
 * falling state below); each function says which it takes.
 */
#ifndef ENGINE_BUILDINGS_H
#define ENGINE_BUILDINGS_H

#include "shared.h"
#include "game/objects.h"
#include "game/model.h"
#include "collision.h"
#include "texture.h"
#include "game/buildings.h"

/* ---- the model file ------------------------------------------------------ */

#define B_MODEL(b) ((b)->model)

/* The model's header as the buildings read it (game/model.h's Model;
   port/host/native.c's conv_model has every record's layout).  The names
   are what the code does with them. */
#define M_NHEIGHTS(m) ((m)->unk0)       /* the fall heights (B_FALLS) func_802C1A28 scans */
#define M_STRENGTH(m) ((m)->unk4)       /* damage is divided by it; 1 counts for the value only, 0xFF not at all */
#define M_DEBRIS(m) ((m)->unk5)         /* nonzero: its own debris, thrown at this speed (func_802BF978) */
#define M_UNK6(m) ((m)->unk6)           /* func_80264CB4's last argument; 80280 sums it */
#define M_SHADOWS(m) ((m)->unk7)        /* nonzero: falling groups cast shadows, and make no smoke */
#define M_VALUE(m) ((u32)(m)->unk8)     /* what destroying it adds to the damage (D_803649F0) */
#define M_MAIN(m) ((m)->unkD)           /* the main group: a hit there is the target's, no damage */
#define M_MOVES(m) ((m)->unkE)          /* LevelBuilding.behavior: nonzero, a moving building */
#define M_TEXTURES(m) ((u8 *)(m)->vtx)  /* segment 9 while it is drawn */
/* the display list at offset `off` (a GroupDls's) of a model file */
#define M_DL(m, off) ((Gfx *)((u8 *)(m) + (off)))

/* building b's model's sections; each ends where the next one starts */
#define B_SECTION(b, field) MODEL_PTR((b)->model, field)
#define B_DL(b) ((Gfx *)B_SECTION(b, unk10))            /* the display list's head (to B_DL_END), both passes */
#define B_DL_END(b) ((Gfx *)B_SECTION(b, unk18))
#define B_CORNERS(b) ((s16(*)[3])B_SECTION(b, unk1C))   /* four corners: the radar's outline */
#define B_SHADOW(b) ((ModelShadow *)B_SECTION(b, unk20))
#define B_TRIS(b) ((GroundTri *)B_SECTION(b, unk24))    /* tag: the group (1-based), flag: gone */
#define B_ANIMS(b) ((AnimTex *)B_SECTION(b, unk28))     /* the animated textures */
#define B_CENTRES(b) ((GroupCentre *)B_SECTION(b, unk2C))
#define B_FX_HIT(b) ((Effect *)B_SECTION(b, unk30))     /* effect records fired by hits */
#define B_FX_LAND(b) ((Effect *)B_SECTION(b, unk34))    /* and by a falling group landing */
#define B_GROUP_DLS(b) B_SECTION(b, unk38)              /* the groups' looks (GroupDls) */
#define B_FALLS(b) ((s16 *)B_SECTION(b, unk3C))         /* each group's fall height */
#define B_HEIGHTS(b) ((s16 *)B_SECTION(b, unk40))       /* each group's height */
#define B_SUPPORTS(b) B_SECTION(b, unk44)               /* what each group rests on (func_802BF668) */
#define B_END(b) B_SECTION(b, unk48)

/* B_GROUP_DLS: game/model.h's GroupCond, GroupDls and GDL_*() */
/* the damage a hidden-look test takes for the group being destroyed itself
   (func_802C09B8, func_802C0E8C, func_802C1438: the look it had just
   before) */
#define GROUP_DYING_DAMAGE 90

/* B_ANIMS: game/model.h's AnimTex */
#define ANIM_NEXT(a) ((AnimTex *)&(a)->frames[(a)->n - 1])
/* frame f's texture (f >= 1), its physical address */
#define ANIM_FRAME(a, f) tex_phys((a)->frames[(f) - 1])

/* B_SUPPORTS: {u8 group (1-based), strength, n; n x {u8 group, weight}} */
#define SUP_NEXT(r) ((r) + (r)[2] * 2 + 3)

/* ---- a building's state, past objects.h's fields -------------------------- */

#define B_DAMAGE(b) ((b)->damage)
/* per group (0-based): falling (nonzero), the frames it has fallen, and its
   spin rates (objects.h) */
#define B_FALLING(b) ((b)->falling)
#define B_FALL_T(b) ((b)->fall_t)
#define B_SPIN_X(b) ((b)->spin_x)
#define B_SPIN_Y(b) ((b)->spin_y)
#define B_SPIN_Z(b) ((b)->spin_z)
#define B_RADIUS(b) ((b)->unkC)         /* its sphere, << 5 (func_8029CFA4) */
#define B_ID(b) ((b)->unk30)            /* the model number */
#define B_CELL(b) ((b)->unkE8)          /* the grid cell it is drawn in */
#define B_NGROUPS(b) ((b)->unkE9)
#define B_DESTROYED(b) ((b)->unkEA)
#define B_TARGET(b) ((b)->unkEB)        /* one of the level's targets */
/* the level's goal building: drawn and hit only on terms (func_802BD8C8) */
#define MODEL_GOAL 0x38

/* the effect records (Effect, NFX): game/buildings.h */

/* 77E20's .bss records and the collision tests' state: game/buildings.h */

/* the level's solid objects (Solid, D_803A7300) and the kinds' parts
   (KindPart, D_803A6B30): game/collision.h */

/* divu, as the VR4300 (and the translation) gives it for 0 */
static inline u32 engine_divu(u32 n, u32 d) { return d != 0 ? n / d : 0xFFFFFFFFu; }
static inline u32 engine_remu(u32 n, u32 d) { return d != 0 ? n % d : n; }

/* the display list commands 77E20 and 8A2E0 write */
#define DL_SEGMENT(seg) (0xBC000006 | (seg) * 4 << 8)  /* G_MOVEWORD: segment seg's address */
#define DL_CALL 0x06000000              /* G_DL, pushing */
#define DL_END 0xB8000000               /* G_ENDDL */
#define DL_MTX_PUSH 0x01040040          /* G_MTX: modelview, multiplied, pushed */
#define DL_MTX_POP 0xBD000000           /* G_POPMTX */
#define DL_PIPESYNC 0xE7000000
#define DL_ENVCOLOR 0xFB000000
#define DL_SETTIMG 0xFD                 /* (opcodes) */
#define DL_SETPRIMCOLOR 0xFA

/* ---- 56040's (engine-A's): the collision tests ---- */

/* whether the spheres (x, y, z, r) and (bx, by, bz, br) overlap */
REGS(v0, v1, a0, a1, a2, a3, t0, t1 -> t2)
s32 func_8029CFA4(s32 x, s32 y, s32 z, s32 r, s32 bx, s32 by, s32 bz, s32 br);
/* whether the sphere (x, y, z, r) crosses piece p's plane; where it does,
   the point on the plane (*px, *py, *pz) */
REGS(t3, t4, t5, t6, s0 -> v0, v1, a0, a1)
s32 func_8029C160(s32 x, s32 y, s32 z, s32 r, CollisionTri *p, s32 *px, s32 *py, s32 *pz);
/* that point and piece p's corners, flattened along its axis (56040.c,
   native): the corners in 2D left in $v0-$a3, the point in $t0, $t1 */
REGS(s0, v1, a0, a1)
void func_8029C0DC(u8 *part, s32 x, s32 y, s32 z);
/* whether the 2D point (x, z) is inside the triangle */
REGS(v0, v1, a0, a1, a2, a3, t0, t1 -> t7)
s32 func_8029BF64(s32 x1, s32 z1, s32 x2, s32 z2, s32 x3, s32 z3, s32 x, s32 z);
/* whether the sphere crosses one of piece p's edges */
REGS(t3, t4, t5, t6, s0 -> t7)
s32 func_8029BD0C(s32 x, s32 y, s32 z, s32 r, CollisionTri *p);
/* whether the sphere holds piece p's first corner (56040.c, native) */
REGS(s0, t3, t4, t5, t6 -> t7)
s32 func_8029BEE4(CollisionTri *t, s32 x, s32 y, s32 z, s32 r);

/* Piece p's corners and the point (x, y, z) seen along its axis (0 drops
   z, 1 y, else x): func_8029BF64's arguments, by 56040.c's
   collision_flatten() (func_8029C0DC's body; shared.h's
   FlatTri, the same words).  (The original also leaves them in $v0-$t1;
   the taint build finds no reader of those but the callers here, which
   take them from the struct now.) */
typedef FlatTri PieceFlat;

static inline void piece_flat(CollisionTri *p, s32 x, s32 y, s32 z, PieceFlat *f) {
    collision_flatten((const struct CollisionTri *)p, x, y, z, f);
}

/* The sphere (x, y, z, r) (>> 2) against piece p: across its plane
   (func_8029C160), and then inside its triangle there, across one of its
   edges or holding its first corner.  Three callers (func_802BEADC,
   func_802BEBB0, func_802CDC7C) do it alike. */
static inline s32 piece_touched(CollisionTri *p, s32 x, s32 y, s32 z, s32 r) {
    PieceFlat f;
    s32 px, py, pz, in;

    in = func_8029C160(x, y, z, r, p, &px, &py, &pz);
    if (!in)
        return 0;
    piece_flat(p, px, py, pz, &f);
    in = collision_flat_inside(&f);
    if (in)
        return 1;
    in = func_8029BD0C(x, y, z, r, p);
    if (in)
        return 1;
    in = func_8029BEE4(p, x, y, z, r);
    return in;
}

/* the camera's heading kept between two angles */
REGS(a0, a1)
void func_8029B7CC(s32 a, s32 b);
/* the vehicle collision against the buildings (89250's func_802CE5BC) */
REGS(a1, a2, a3, t3, t4, t5, t6, t8, fp)
void func_8029B02C(s32 a1, s32 a2, s32 a3, s32 x, s32 y, s32 z, s32 r, s32 t8, s32 fp);

/* The heading from (x, z) to (tx, tz), a 12-bit angle (0 along +x, a
   quarter towards -z): the arcsine (func_802AD7FC) of the 16.16 sine,
   quadrant by quadrant.  Three functions
   (func_802BDDB4, func_802C1438, func_802CE204) do it alike. */

static inline s32 heading_to(s32 x, s32 z, s32 tx, s32 tz) {
    f32 d, q;
    s32 h;

    d = (f32)(tx - x) * (f32)(tx - x);
    q = (f32)(tz - z) * (f32)(tz - z);
    d = __builtin_sqrtf(d + q);
    if (!(tx < x)) {
        if (!(tz < z)) {
            h = func_802AD7FC(engine_cvt_w_s(65536.0f * ((f32)(tx - x) / d)));
            return (u32)h >> 4;
        }
        h = func_802AD7FC(engine_cvt_w_s(65536.0f * ((f32)(z - tz) / d)));
        return ((u32)h >> 4) + 0x400;
    }
    if (tz < z) {
        h = func_802AD7FC(engine_cvt_w_s(65536.0f * ((f32)(x - tx) / d)));
        return ((u32)h >> 4) + 0x800;
    }
    h = func_802AD7FC(engine_cvt_w_s(65536.0f * ((f32)(tz - z) / d)));
    return ((u32)h >> 4) + 0xC00;
}

/* ---- 77E20 (this module's), as 89250 and 8A2E0 call it ---- */
REGS(-> t1)
s32 func_802BD8C8(void);
REGS(s0)
void func_802BF264(CollisionTri *p);
REGS(t3, t5, t9)
void func_802BF898(s32 group, s32 damage, Building *b);
REGS(t3, t9)
void func_802BF1F0(s32 group, Building *b);
REGS(t3, t9)
void func_802C1438(s32 group, Building *b);
REGS(t3, t9)
void func_802C09B8(s32 group, Building *b);
REGS(t3, t9)
void func_802C0E8C(s32 group, Building *b);
REGS(t9)
void func_802BF384(Building *b);
REGS(t9)
void func_802BF668(Building *b);
REGS(t9)
void func_802BF534(Building *b);
REGS()
void func_802BCBD8(void);
REGS(a1, t3, t4, t5, t6)
void func_802C18D4(s32 a1, s32 x, s32 y, s32 z, s32 t6);
REGS()
void func_802C049C(void);
REGS(v1)
void func_802C04F0(Effect *fx);

#endif
