// What host_lib.ts (an emcc --js-library) uses of Emscripten's library and
// runtime, beside emscripten.d.ts's Module: declarations only.  Each one a
// library function uses is in its __deps too, so emcc links it in.

/* a library: its functions (NAME, NAME__deps, NAME__sig, NAME__async) and
   $-prefixed objects, merged into the generated JavaScript */
declare function addToLibrary(lib: Record<string, unknown>): void;

/* the runtime's Module: the page's (shell.ts), with what the runtime and
   the port add to it */
declare var Module: PortModule;

/* the program's memory as 16-bit words (wasm32: pointers are numbers) */
declare const HEAP16: Int16Array<ArrayBuffer>;

/* (where the browser has it under the old name only) */
declare var webkitAudioContext: typeof AudioContext | undefined;

/* The AudioWorkletGlobalScope's, for the processor in host_lib.ts: its
   source goes to the worklet as text and only runs there (the page's
   global scope has none of these). */
declare abstract class AudioWorkletProcessor {
  readonly port: MessagePort;
  constructor();
}
declare function registerProcessor(name: string,
  processor: new (options: never) => AudioWorkletProcessor): void;
declare const sampleRate: number;
declare const currentTime: number;
