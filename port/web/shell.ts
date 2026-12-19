// The page's script (port/web/shell.html, docs/PORT.md "WebAssembly"): a
// plain script, compiled by tsc and put into the page at build time
// (port/web/inline_shell.cmake), before the runtime's own script.  Its
// globals stay vars and functions, as they were inline: the runtime's
// `var Module` picks this one up.

/* the elements the script needs, by id (the page has them all) */
function byId(id: string): HTMLElement {
  var e = document.getElementById(id);
  if (!e) throw new Error('the page has no #' + id);
  return e;
}
function inputById(id: string): HTMLInputElement {
  var e = byId(id);
  if (!(e instanceof HTMLInputElement)) throw new Error('#' + id + ' is not an input');
  return e;
}
function canvasById(id: string): HTMLCanvasElement {
  var e = byId(id);
  if (!(e instanceof HTMLCanvasElement)) throw new Error('#' + id + ' is not a canvas');
  return e;
}
function errorText(e: unknown): string {
  return e instanceof Error ? e.message : String(e);
}

var statusEl = byId('status');
/* (not "status": that is window.status, which a global function would
   only shadow) */
function showStatus(s: string): void { statusEl.textContent = s; }
var ROM = '/save/rom.z64', PACK = '/save/pack.zip', SAVE = '/save/blastcorps.eep';
var ready = false, started = false, syncTimer = 0;
var Module: PortModule = {
  canvas: canvasById('canvas'),
  print: function (s: string) { console.log(s); },
  printErr: function (s: string) { console.warn(s); if (/^fatal/.test(s)) showStatus(s); },
  setStatus: function (s: string) { if (!started && s) showStatus(s); },
  /* the environment from the address too (read at startup) */
  preRun: [function () {
    var e = new URLSearchParams(location.search).get('env');
    if (e) {
      const env = Module.ENV;
      if (!env) throw new Error('the runtime has no ENV');
      e.split(',').forEach(function (kv) {
        var i = kv.indexOf('=');
        if (i > 0) env[kv.slice(0, i)] = kv.slice(i + 1);
      });
    }
  }],
  onRuntimeInitialized: function () {
    FS.mkdir('/save');
    FS.mount(IDBFS, {}, '/save');
    FS.syncfs(true, function (err) {
      if (err) console.warn('IndexedDB:', err);
      ready = true;
      /* ?rom=URL or ?pack=URL: the ROM or a resource pack from there (your
         own copy, on your own server) */
      var q = new URLSearchParams(location.search);
      var url = q.get('pack') || q.get('rom');
      if (url) {
        showStatus('Fetching ' + url + '...');
        fetch(url).then(function (r) {
          if (!r.ok) throw new Error(r.status + ' ' + r.statusText);
          return r.arrayBuffer();
        }).then(function (buf) {
          keep(new Uint8Array(buf));
          FS.syncfs(false, function () { haveRom(); });
        }).catch(function (e: unknown) { showStatus('Fetching ' + url + ': ' + errorText(e)); });
        return;
      }
      haveRom();
    });
  },
  /* the game wrote its EEPROM (port/host/video.c): to IndexedDB, once the burst is over */
  syncSave: function () {
    clearTimeout(syncTimer);
    syncTimer = setTimeout(function () {
      FS.syncfs(false, function (err) { if (err) console.warn('saving:', err); });
    }, 500);
  },
};
function exists(p: string): boolean {
  try { return FS.stat(p).size > 0; } catch { return false; }
}
/* a file the player gave: a pack (a zip: "PK") or the ROM */
function keep(bytes: Uint8Array): void {
  var zip = bytes.length > 4 && bytes[0] === 0x50 && bytes[1] === 0x4B;
  FS.writeFile(zip ? PACK : ROM, bytes);
  if (zip) inputById('usepack').checked = true;
}
function haveRom(): void {
  var rom = exists(ROM), pack = exists(PACK);
  byId('play').hidden = !(rom || pack);
  byId('packrow').hidden = !pack;
  showStatus(pack ? (rom ? 'The ROM and a resource pack are ready.' : 'The resource pack is ready.')
             : rom ? 'The ROM is ready.'
             : 'Choose your Blast Corps ROM, or a resource pack made from it (it stays in this browser).');
}
byId('forgetpack').onclick = function () {
  try { FS.unlink(PACK); } catch {}
  FS.syncfs(false, function () { haveRom(); });
};
function start(): void {
  if (started || !ready) return;
  started = true;
  byId('start').hidden = true;
  var args = ['--save', SAVE];
  /* (the port's improvements are on by default: the boxes turn them off;
     the display's rate, measured below, for the in-between frames) */
  if (inputById('interp').checked) args.push('--display-hz', 'auto');
  else args.push('--no-interpolate');
  if (!inputById('hdtext').checked) args.push('--no-hd-text');
  if (!inputById('micons').checked) args.push('--no-model-icons');
  if (!inputById('freecam').checked) args.push('--no-free-camera');
  /* more from the address: ?args=--aspect%20window&env=PORT_AUTOSTART=1 */
  var q = new URLSearchParams(location.search);
  var more = q.get('args');
  if (more) args = args.concat(more.split(' ').filter(Boolean));
  /* the picture follows the page's shape (the port's default with a
     window, --aspect window); its internal resolution is as many times
     240 lines as the canvas has display pixels, but not more than about
     1.3 million pixels (each drawn twice with --interpolate): a high-DPI
     laptop's integrated GPU otherwise draws 4 million, and the browser
     scales the picture up as well as the GPU would.  The port lowers it
     further if the GPU can't keep up (PORT_ADAPT). */
  if (args.indexOf('--scale') < 0 && args.indexOf('--max-pixels') < 0)
    args.push('--max-pixels', '1300000');
  /* --display-hz auto: the display's rate, as the animation frames have it
     (measured before starting: SDL can't tell in a browser) */
  var dh = args.indexOf('--display-hz');
  if (dh >= 0 && args[dh + 1] === 'auto' && displayHz) args[dh + 1] = String(displayHz);
  var pack = exists(PACK) && (inputById('usepack').checked || !exists(ROM));
  args.push(pack ? PACK : ROM);
  showStatus('Running' + (pack ? ' the resource pack' : '') + '. Click the picture for the keyboard.');
  /* (the panel as it stays, before SDL reads the canvas's size) */
  byId('full').hidden = !document.fullscreenEnabled;
  Module.canvas.focus();
  if (!Module.callMain) throw new Error('the runtime has no callMain');
  Module.callMain(args);
  dispatchEvent(new Event('resize'));
}
byId('play').onclick = start;
/* the display's rate: the median of 60 animation frames' spacing */
var displayHz = 0;
(function () {
  var t: number[] = [], last = 0;
  function f(ts: number): void {
    if (last) t.push(ts - last);
    last = ts;
    if (t.length < 60) { requestAnimationFrame(f); return; }
    t.sort(function (a, b) { return a - b; });
    displayHz = Math.round(1000 / t[30]);
  }
  requestAnimationFrame(f);
})();
var romInput = inputById('rom');
romInput.onchange = function () {
  var f = romInput.files && romInput.files[0];
  if (!f || !ready) return;
  showStatus('Reading ' + f.name + '...');
  f.arrayBuffer().then(function (buf) {
    keep(new Uint8Array(buf));
    FS.syncfs(false, function () { start(); });
  });
};
Module.canvas.addEventListener('click', function () { Module.canvas.focus(); });
/* the browser may start the sound suspended, or suspend it later: any
   input is a chance to resume it */
function resumeAudio(): void {
  var ac = Module.audioContext || (Module.SDL2 && Module.SDL2.audioContext);
  if (ac && ac.state !== 'running' && ac.state !== 'closed') ac.resume();
}
['keydown', 'pointerdown', 'touchstart'].forEach(function (e) { addEventListener(e, resumeAudio, true); });
/* SDL takes the canvas's size from its CSS size on the window's resize
   events only: the stage also changes when the panel does (a status line
   that wraps) and in and out of full screen, so any change of it is
   passed on as one */
if (typeof ResizeObserver !== 'undefined')
  new ResizeObserver(function () {
    if (started) dispatchEvent(new Event('resize'));
  }).observe(byId('stage'));
/* full screen: the stage (the canvas fills it, in the screen's shape) */
byId('full').onclick = function () {
  byId('stage').requestFullscreen().then(function () {
    Module.canvas.focus();
  }).catch(function (e: unknown) { showStatus('Full screen: ' + errorText(e)); });
};
