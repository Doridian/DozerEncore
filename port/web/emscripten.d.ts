// The Emscripten runtime the page's script (shell.ts) runs beside: what it
// reads of FS and IDBFS, and what the runtime and the port put on Module.
// Declarations only: the runtime itself is in the generated dozerencore.js,
// which comes after the page's script and keeps its Module (shell.html).
// The port's own JavaScript library (host_lib.ts) shares them.

/* the sound's counts, from the port's AudioWorklet (port/host/audio.c) */
interface PortAudioStats {
  rate: number;
  underruns: number;
  silentFrames: number;
  trimmed: number;
  queuedMs: number;
  ratio: number;
  lowMs?: number;
  apartMs?: number;
}

/* what the worklet posts back, three times a second (host_lib.ts) */
interface PortAudioReport {
  underruns: number;
  silentFrames: number;
  trimmed: number;
  queuedMs: number;
  lowMs: number;
  apartMs: number;
  ratio: number;
}

/* the port's sound: its context, and the worklet's node once it has
   started (host_lib.ts) */
interface PortWebAudio {
  ctx: AudioContext;
  node: AudioWorkletNode | null;
}

/* the Module the page hands the runtime (shell.ts): what it sets, and what
   the runtime and the port add to it */
interface PortModule {
  canvas: HTMLCanvasElement;
  print(s: string): void;
  printErr(s: string): void;
  setStatus(s: string): void;
  preRun: (() => void)[];
  onRuntimeInitialized(): void;
  /* the game wrote its EEPROM (port/host/video.c) */
  syncSave(): void;
  /* the runtime's (-sEXPORTED_RUNTIME_METHODS=callMain,FS,ENV) */
  ENV?: Record<string, string>;
  callMain?(args: string[]): void;
  /* the port's sound (port/host/audio.c), or SDL's */
  audioContext?: AudioContext;
  audioStats?: PortAudioStats;
  webAudio?: PortWebAudio;
  SDL2?: { audioContext?: AudioContext };
  /* each new picture's time (port/host/perf.c) */
  shown?: number[];
  /* PORT_PERF's last report: work p50, p95, p99 (ms a retrace); new
     images, game frames a second (port/host/perf.c) */
  perf?: number[];
  /* the loop's turns to the page: a message to itself (port/host/main.c's
     yield_now), and the promise it resolves */
  yieldChannel?: MessageChannel;
  yieldResolve?: (() => void) | null;
}

interface FSStat {
  size: number;
}

declare var FS: {
  mkdir(path: string): void;
  mount(type: object, options: object, mountpoint: string): void;
  syncfs(populate: boolean, callback: (err: unknown) => void): void;
  stat(path: string): FSStat;
  writeFile(path: string, data: Uint8Array): void;
  unlink(path: string): void;
};

declare var IDBFS: object;
