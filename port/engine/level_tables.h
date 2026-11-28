/*
 * The engine's view of the level loader's run-time tables (game/level.h:
 * TargetObj, LevelLight, GroupSet).
 */
#ifndef ENGINE_LEVEL_TABLES_H
#define ENGINE_LEVEL_TABLES_H

#include "engine.h"
#include "game/level.h"
#include "game/objects.h"

/* TargetObj, LevelLight, GroupSet and their tables: game/level.h */
/* Building b's key in a group set: its index in D_803F4030, + 1 */
#define GROUP_SET_KEY(b) ((u32)((b) - D_803F4030) + 1)

#endif
