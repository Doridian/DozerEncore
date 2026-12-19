// The page's JavaScript that port/host's C calls (port/host/web.h): the
// sound's AudioWorklet (audio.c), the waits for the display and the page's
// turns (main.c), PORT_PERF's numbers (perf.c) and the save's IndexedDB
// copy (video.c).  An emcc --js-library, compiled by tsc in the build
// (port/CMakeLists.txt, tsconfig.lib.json), and only in the page's build
// (PORT_WASM_TARGET=web), the one that compiles those calls.
//
// A library is a classic script (no import or export), and emcc copies each
// function's source into its output, so everything a function uses is a
// global of the runtime's (emscripten_library.d.ts, emscripten.d.ts) or the
// page's.  Each function's __sig is its C prototype's (web.h); the two
// __async ones return a promise, which Asyncify waits for with the C stack
// unwound (emcc adds them to the Asyncify imports).  (No triple braces and
// no line starting with a hash anywhere in this file, comments too: emcc's
// preprocessor reads both.)

/* the worklet's processor options */
interface PortRingOptions {
  srcRate: number;
  skew: number;
}

addToLibrary({
  /*
   * The sound, in a page, at rate Hz played skew times as fast: 1 when an
   * AudioWorklet will play it (audio.c has the design), 0 when the page has
   * none (the sound goes through SDL then).
   */
  web_audio_open__sig: 'iid',
  web_audio_open: function (rate: number, skew: number): number {
    var AC = globalThis.AudioContext || globalThis.webkitAudioContext;
    if (!AC || !globalThis.AudioWorkletNode || !globalThis.isSecureContext) return 0;
    var ctx: AudioContext;
    try { ctx = new AC({ sampleRate: rate, latencyHint: 'interactive' }); }
    catch (e) { ctx = new AC({ latencyHint: 'interactive' }); }
    /* (older browsers' contexts have none) */
    var worklet: AudioWorklet | undefined = ctx.audioWorklet;
    if (!worklet) { ctx.close(); return 0; }
    var A: PortWebAudio = Module.webAudio = { ctx: ctx, node: null };
    Module.audioContext = ctx;
    Module.audioStats = { rate: ctx.sampleRate, underruns: 0, silentFrames: 0, trimmed: 0, queuedMs: 0, ratio: 1 };
    /* the processor, as source (the page stays one file) */
    var src = '(' + (function () {
      class Ring extends AudioWorkletProcessor {
        cap: number;
        buf: Float32Array;
        w: number;
        r: number;
        base: number;
        target: number;
        band: number;
        start: number;
        max: number;
        playing: boolean;
        level: number;
        low: number;
        wmin: number;
        wn: number;
        ratio: number;
        underruns: number;
        silent: number;
        trimmed: number;
        n: number;
        lastPut: number;
        maxApart: number;
        constructor(o: { processorOptions: PortRingOptions }) {
          super();
          var q = o.processorOptions;
          this.cap = 1 << 15;                 /* frames: 1.5 s at 22047 Hz */
          this.buf = new Float32Array(this.cap * 2);
          this.w = 0;                         /* frames written, ever */
          this.r = 0;                         /* the read position (frames, fractional) */
          this.base = q.srcRate / sampleRate * q.skew;    /* source frames an output frame */
          this.target = q.srcRate * 0.020;    /* the low point steered to (source frames) */
          this.band = q.srcRate * 0.005;
          this.start = q.srcRate * 0.040;     /* queued before playing (again) */
          this.max = q.srcRate * 0.250;
          this.playing = false;
          this.level = 0;                     /* the level, averaged */
          this.low = 0;                       /* its low points, averaged */
          this.wmin = 1e9; this.wn = 0;       /* the low point of the last 32 quanta */
          this.ratio = this.base;
          this.underruns = 0; this.silent = 0; this.trimmed = 0; this.n = 0;
          this.lastPut = -1; this.maxApart = 0;   /* the longest wait for a buffer (s), since the last report */
          this.port.onmessage = (e: MessageEvent<Int16Array>) => { this.put(e.data); };
        }
        put(f: Int16Array): void {
          var n = f.length >> 1, cap = this.cap, b = this.buf;
          if (this.w + n - this.r > cap - 4) return;          /* (full: only past the trim) */
          for (var i = 0, j = (this.w % cap) * 2; i < n; i++) {
            b[j] = f[2 * i] / 32768; b[j + 1] = f[2 * i + 1] / 32768;
            j += 2;
            if (j === cap * 2) j = 0;
          }
          this.w += n;
          if (this.lastPut >= 0 && currentTime - this.lastPut > this.maxApart) this.maxApart = currentTime - this.lastPut;
          this.lastPut = currentTime;
        }
        process(inputs: Float32Array[][], outputs: Float32Array[][]): boolean {
          var L = outputs[0][0], R = outputs[0][1] || L, n = L.length, cap = this.cap, b = this.buf;
          var avail = this.w - this.r, i = 0;
          if (avail > this.max) {             /* far behind: on from 40 ms back */
            this.r = this.w - this.start;
            avail = this.start;
            this.playing = false;
            this.trimmed++;
          }
          if (!this.playing && avail >= this.start) {
            this.playing = true;
            this.level = avail;
            this.low = this.target;
            this.wmin = 1e9; this.wn = 0;
          }
          if (this.playing) {
            /* the level, and its low points (each just before the
               next buffer came), over about a second */
            var dt = n / sampleRate;
            this.level += (avail - this.level) * dt;
            if (avail < this.wmin) this.wmin = avail;
            if (++this.wn === 32) {
              this.low += (this.wmin - this.low) * 32 * dt;
              this.wmin = 1e9; this.wn = 0;
            }
            var off = this.low - this.target;
            if (off > this.band || off < -this.band) {
              var adj = off / this.target * 0.01;
              if (adj > 0.005) adj = 0.005;
              if (adj < -0.005) adj = -0.005;
              this.ratio = this.base * (1 + adj);
            } else if (this.base === 1 && this.r !== Math.floor(this.r)) {
              /* back in the band: on to the next whole sample, a
                 ten-thousandth faster (under half a second), and
                 from there the samples as they are */
              this.ratio = 1.0001;
            } else {
              this.ratio = this.base;
            }
            var r = this.r, ratio = this.ratio, end = this.w - 2;
            if (ratio === 1 && r === Math.floor(r)) {
              for (; i < n && r < end; i++, r++) {
                var k = (r % cap) * 2;
                L[i] = b[k]; R[i] = b[k + 1];
              }
            } else {
              for (; i < n && r < end; i++, r += ratio) {
                var i0 = Math.floor(r), t = r - i0;
                var km = ((i0 - 1 + cap) % cap) * 2, k0 = (i0 % cap) * 2;
                var k1 = ((i0 + 1) % cap) * 2, k2 = ((i0 + 2) % cap) * 2;
                for (var c = 0; c < 2; c++) {
                  var p0 = b[km + c], p1 = b[k0 + c], p2 = b[k1 + c], p3 = b[k2 + c];
                  var v = p1 + 0.5 * t * (p2 - p0 + t * (2 * p0 - 5 * p1 + 4 * p2 - p3 + t * (3 * (p1 - p2) + p3 - p0)));
                  if (c) R[i] = v; else L[i] = v;
                }
              }
            }
            if (ratio === 1.0001 && r - Math.floor(r) < n * 0.0001)
              r = Math.floor(r);          /* (a shift of a hundredth of a sample) */
            this.r = r;
            if (i < n) {                    /* run dry */
              this.playing = false;
              this.underruns++;
            }
          }
          if (i < n) {
            this.silent += n - i;
            for (; i < n; i++) { L[i] = 0; R[i] = 0; }
          }
          if (++this.n % 64 === 0) {          /* (3 times a second at 22 kHz) */
            var report: PortAudioReport = {
              underruns: this.underruns, silentFrames: this.silent, trimmed: this.trimmed,
              queuedMs: this.level / (this.base * sampleRate) * 1000,
              lowMs: this.low / (this.base * sampleRate) * 1000, apartMs: this.maxApart * 1000,
              ratio: this.ratio / this.base };
            this.port.postMessage(report);
          }
          if (this.n % 64 === 0) this.maxApart = 0;
          return true;
        }
      }
      registerProcessor('port-audio', Ring);
    }).toString() + ')();';
    var url = URL.createObjectURL(new Blob([src], { type: 'text/javascript' }));
    worklet.addModule(url).then(function () {
      var opts: PortRingOptions = { srcRate: rate, skew: skew };
      var node = new AudioWorkletNode(ctx, 'port-audio', { numberOfInputs: 0, outputChannelCount: [2],
                                                          processorOptions: opts });
      node.port.onmessage = function (e: MessageEvent<PortAudioReport>) {
        var s = Module.audioStats, d = e.data;
        if (!s) return;
        s.underruns = d.underruns; s.silentFrames = d.silentFrames; s.trimmed = d.trimmed;
        s.queuedMs = d.queuedMs; s.lowMs = d.lowMs; s.ratio = d.ratio;
        s.apartMs = Math.max(s.apartMs || 0, d.apartMs);
      };
      node.connect(ctx.destination);
      A.node = node;
    }).catch(function (e: unknown) { console.warn('audio: ' + e); });
    return 1;
  },

  /* a buffer (frames of host-order s16 pairs at p) to the worklet: none
     until it has started */
  web_audio_push__deps: ['$HEAP16'],
  web_audio_push__sig: 'vpi',
  web_audio_push: function (p: number, frames: number): void {
    var A = Module.webAudio;
    if (!A || !A.node) return;
    var s = HEAP16.slice(p >> 1, (p >> 1) + frames * 2);  /* (the worklet makes them floats) */
    A.node.port.postMessage(s, [s.buffer]);
  },

  /* PORT_PERF's: 0 the level queued (ms), 1 the times it ran dry or was
     trimmed; -1 before the sound has started */
  web_audio_stat__sig: 'ii',
  web_audio_stat: function (which: number): number {
    var s = Module.audioStats;
    if (!s) return -1;
    return which === 0 ? Math.round(s.queuedMs) : s.underruns + s.trimmed;
  },

  /* A retrace waits for the display: the first animation frame from
     deadline - early on (ms, performance.now()'s clock: the frame the
     picture will be shown in), or a timer if none comes (a hidden page has
     none).  Resolves to when it resumed. */
  wait_display__sig: 'ddd',
  wait_display__async: 'auto',
  wait_display: function (deadline: number, early: number): Promise<number> {
    return new Promise(function (resolve: (t: number) => void) {
      var done = false, timer = 0;
      function fin(): void {
        if (done) return;
        done = true;
        clearTimeout(timer);
        resolve(performance.now());
      }
      function frame(): void {
        if (performance.now() >= deadline - early) fin();
        else requestAnimationFrame(frame);
      }
      requestAnimationFrame(frame);
      timer = setTimeout(fin, Math.max(0, deadline - performance.now()) + 4 * early);
    });
  },

  /* the page's turn now (input, sound, the frame just drawn), with none of
     setTimeout's 4 ms clamp: a message to ourselves */
  yield_now__sig: 'v',
  yield_now__async: 'auto',
  yield_now: function (): Promise<void> {
    var ch = Module.yieldChannel;
    if (!ch) {
      ch = Module.yieldChannel = new MessageChannel();
      ch.port1.onmessage = function () {
        var r = Module.yieldResolve;
        Module.yieldResolve = null;
        if (r) r();
      };
    }
    var port = ch.port2;
    return new Promise(function (resolve: () => void) {
      Module.yieldResolve = resolve;
      port.postMessage(0);
    });
  },

  /* PORT_PERF's report, for a page's own display (and the tests that drive
     it): work p50, p95, p99 (ms a retrace); new images, game frames a second */
  web_perf_report__sig: 'vddddd',
  web_perf_report: function (p50: number, p95: number, p99: number, images: number, frames: number): void {
    Module.perf = Array.of(p50, p95, p99, images, frames);
  },

  /* a new picture was presented: its time, for a page that watches what
     reaches the screen (it empties Module.shown) */
  web_perf_shown__sig: 'v',
  web_perf_shown: function (): void {
    (Module.shown = Module.shown || []).push(performance.now());
  },

  /* the game wrote its EEPROM: the page's IndexedDB copy of the file
     (shell.ts) */
  web_sync_save__sig: 'v',
  web_sync_save: function (): void {
    if (Module.syncSave) Module.syncSave();
  },
});
