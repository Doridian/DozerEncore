/*
 * The textures' records: the texture loader's (hd_code 5BF40) and
 * decoder's (60F60), and the vehicles' texture animations (56040).
 * port/engine/texture.h has their functions.
 */
#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "game/types.h"

/* the ROM's texture table (docs/ASSETS.md, "Texture table") */
typedef struct TextureEntry {
    /* 0x0 */ u32 offset;   /* from the table's start; the next entry's ends it */
    /* 0x4 */ u16 length;   /* what the decoder gets (the packed stream's bytes) */
    /* 0x6 */ u16 type;     /* the decoder: 0 raw ... 6 */
} TextureEntry;
SIZE_CHECK(TextureEntry, 8);

/* a loaded texture: its number and its address as a G_SETTIMG has it
   (DL_ADDR) */
typedef struct TexCacheEntry {
    /* 0x0 */ u32 id;
    /* 0x4 */ uintptr_t phys;
} TexCacheEntry;
SIZE_CHECK_C(TexCacheEntry, 8);

/* a decode (func_802A57DC): in place at dst */
typedef struct TexDecode {
    /* 0x0 */ u8 *dst;
    /* 0x4 */ u32 length;
    /* 0x8 */ u32 type;
    /* 0xC */ u8 *param;    /* the palette's address, for types 4 and 5 */
} TexDecode;
SIZE_CHECK_C(TexDecode, 0x10);
extern TexDecode *D_803C4B50;   /* 60F60's queue of decodes: where the next goes */

/* A texture animation's data (an Anim's for D_803B35F8): the vehicle type
   whose model it patches, n keys, the textures a key changes (c), whether
   it blends each into the next key's (by the fraction), n + 1 rates (u16,
   from 4), then each key's c texture kinds. */
typedef struct TexAnim {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 n;
    /* 0x02 */ u8 c;
    /* 0x03 */ u8 second;
    /* 0x04 */ u16 rate[];       /* n rates, then n textures */
} TexAnim;

/* An effect's sprite (60F60's func_802A6274, func_802A64A4): cols x rows
   texture cells, w x h each, a quad apiece, coloured `color`; `frames`
   frames of their texture numbers, a frame's cells row by row.  The
   records are in hd_code's .text, after the texture animations (7D9D0). */
typedef struct EffectAnim {
    /* 0x00 */ s16 texture;         /* loaded into the slot's matrix cell first (-1: none) */
    /* 0x02 */ u8 cols;
    /* 0x03 */ u8 rows;
    /* 0x04 */ u16 unk4;            /* func_802575F4's fourth argument */
    /* 0x06 */ u8 color[4];         /* the quads' vertex colour */
    /* 0x0A */ u16 w;
    /* 0x0C */ u16 h;
    /* 0x0E */ u16 frames;
    /* 0x10 */ u16 textures[];      /* frames x rows x cols */
} EffectAnim;
#define TEXANIM_KINDS(T, k) ((u16 *)((u8 *)(T) + (T)->n * 2 + 4) + (T)->c * (k))

/* D_803A7440: the textures the texture animations have loaded */
typedef struct TexSlot {
    /* 0x0000 */ TexAnim *owner;
    /* 0x0004 */ u16 kind;
    /* 0x0006 */ u8 used;
    /* 0x0007 */ u8 refs;           /* the animations that use it this frame */
    /* 0x0008 */ u8 pad8[8];
    /* 0x0010 */ u8 data[0x1000];   /* (the texture; its physical address is
                                       what goes into the display list) */
} TexSlot;
SIZE_CHECK_C(TexSlot, 0x1010);
#define TEX_SLOTS 12
extern TexSlot D_803A7440[TEX_SLOTS];

/* D_803B3500..D_803B35F0: where a model's display list loads an animated
   texture (a G_SETTIMG's word), by func_8029DF78 */
typedef struct TexPatch {
    /* 0x00 */ TexAnim *anim;
    /* 0x04 */ s32 off;             /* the G_SETTIMG's address word, from the list's start (bytes) */
    /* 0x08 */ s32 idx;             /* which of the frame's textures */
} TexPatch;
SIZE_CHECK_C(TexPatch, 0xC);
extern TexPatch D_803B3500[];
extern TexPatch *D_803B35F0;            /* one past the last */

/* 60F60's effect sprites */
/* An effect's animated sprite: 16 slots of 0x3C bytes (D_803C4B70), each
   with its frames' texture cells (up to four of the 16 in D_803EB770, 0x100
   bytes each in D_803EA770). */
typedef struct EffectSlot {
    /* 0x00 */ EffectAnim *anim;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 pos[3];          /* << 11 */
    /* 0x14 */ s32 unk14[3];
    /* 0x20 */ s32 vel[3];
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 unk30, unk31;
    /* 0x32 */ u8 frame;
    /* 0x33 */ u8 active;
    /* 0x34 */ u8 mode;
    /* 0x35 */ u8 unk35;
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 cells[4];
    /* 0x3B */ u8 unk3B;
} EffectSlot;
SIZE_CHECK_C(EffectSlot, 0x3C);

#define EFFECT_SLOTS 16
#define EFFECT_PIECE_FRAMES 60          /* a piece of the effects' heap is kept this many frames unused */

extern EffectSlot D_803C4B70[EFFECT_SLOTS];
extern u8 D_803EA770[16][0x100];
extern u8 D_803EB770[16];       /* the cells in use */
/* the effects' heap (D_803EB788..D_803EB78C, 60F60's func_802A5FA8): a
   frame's texture, which animation it is (its key, 60F60's piece_anim; 0
   when free), its age and its frame */
typedef struct EffectPiece {
    /* 0x0000 */ u8 texture[0x1000];
    /* 0x1000 */ u32 key;
    /* 0x1004 */ u16 age;
    /* 0x1006 */ u8 frame;
    /* 0x1007 */ u8 pad1007[9];
} EffectPiece;
SIZE_CHECK(EffectPiece, 0x1010);
extern EffectPiece *D_803EB788, *D_803EB78C;
extern s16 D_803EB790;          /* ... in 0x1010-byte pieces */
extern u8 D_803EB792;

/* the loader's (hd_code 5BF40) */
#define N_LOADED 250            /* D_803B8570's entries */
#define N_DMAS 144              /* DMAs (and decodes) in flight at most */
extern TexCacheEntry D_803B8570[N_LOADED];
extern TexCacheEntry *D_803B8D40; /* the list's end */
extern TextureEntry *D_803B8D44; /* the table, on the heap */
extern OSIoMesg D_803B8D48[N_DMAS]; /* one per DMA in flight */
extern u8 D_803B9888; /* the table is in */
extern TexDecode D_803C4250[N_DMAS]; /* decodes waiting for their DMAs */

#endif
