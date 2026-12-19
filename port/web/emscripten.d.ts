// The Emscripten runtime the page's script (shell.ts) runs beside: what it
// reads of FS and IDBFS, and what the runtime and the port put on Module.
// Declarations only: the runtime itself is in the generated dozerencore.js,
// which comes after the page's script and keeps its Module (shell.html).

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
  SDL2?: { audioContext?: AudioContext };
  /* each new picture's time (port/host/perf.c) */
  shown?: number[];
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
