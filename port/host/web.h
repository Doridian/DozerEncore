/*
 * The page's JavaScript that the host calls (PORT_WASM_WEB only): the
 * functions of port/web/host_lib.ts, an emcc --js-library that tsc
 * compiles in the page's build (port/CMakeLists.txt).  Each one's __sig
 * there is its prototype here.
 */
#ifndef PORT_HOST_WEB_H
#define PORT_HOST_WEB_H

#ifdef PORT_WASM_WEB
#include <stdint.h>

/* audio.c: the sound through an AudioWorklet at rate Hz, played skew times
   as fast as it is made: 1 if the page has one, else 0 (SDL plays it) */
int web_audio_open(int rate, double skew);
/* a buffer (frames of host-order s16 pairs) to the worklet: none until it
   has started */
void web_audio_push(const int16_t *p, int frames);
/* 0: the level queued (ms); 1: the times it ran dry or was trimmed; -1
   before it has started */
int web_audio_stat(int which);

/* main.c (Asyncify: each returns to the page until its promise settles) */
/* the first animation frame from deadline - early on (ms, the clock of
   emscripten_get_now), or a timer if none comes; returns when it resumed */
double wait_display(double deadline, double early);
/* the page's turn now, without setTimeout's clamp */
void yield_now(void);

/* perf.c: PORT_PERF's report (work p50, p95, p99 in ms; new images and game
   frames a second) to Module.perf, and each new picture's time to
   Module.shown */
void web_perf_report(double p50, double p95, double p99, double images, double frames);
void web_perf_shown(void);

/* video.c: the game wrote its EEPROM (the page's IndexedDB copy) */
void web_sync_save(void);
#endif

#endif
