/*
 * collider.js  -  the control room of COLLIDER (runs in [v8], Max 9)
 *
 * co_brain.js throws the dice. This script carries out the orders: it loads and reads records, tells the gen~ engine what to do and when,
 * and draws. The engine plays every move on the beat by itself, so a slow frame never becomes a late cut.
 *
 * Inlet 0   messages (also from anywhere in Max through [send collider]):
 *             play | pause | toggle | dice [move] | next [way] | auto <0|1> | chaos <0..1> | run <number> | volume <0..1> | fader <0..1> | add <file or folder> | deck <record number>
 *             scratch <deck 0|1> <beats> , release <deck>       (a hand on the record)          record <0|1> | full <0|1> | hud <0|1> | picture [path]
 *             moves: scratch roll build reverse gate filter drop jump          ways: blend cut echo backspin scratchin brake splice
 * Inlet 1   bang from [jit.world] before every frame
 * Inlet 2   mouse from the view
 * Outlets   0 buffer~ A   1 buffer~ B   2 scene shader   3 bloom, final picture   4 textures   5 particle tracks   6 window   7 audio on, recorder
 */

autowatch = 0;
inlets = 3;
outlets = 8;

const font = require("co_font.js"), brain = require("co_brain.js"), scanner = require("co_scan.js");
const me = this;

// ------------------------------------------------------------------------------------------------ constants
const AUDIO = [".wav", ".aif", ".aiff", ".mp3", ".m4a", ".flac", ".aac", ".caf", ".mp4", ".ogg"], KIND = { ROLL: 1, BUILD: 1, REVERSE: 2, BACKSPIN: 3, BRAKE: 4, SCRATCH: 5, GATE: 6 };
const LIME = [0.72, 1.0, 0.16], INK = [0.90, 0.94, 0.98], BLUE = [0.30, 0.76, 1.0], RED = [1.0, 0.40, 0.26], DARK = [0.03, 0.04, 0.05], DECK = [BLUE, RED];
const ABOUT = { SCRATCH: "THE RECORD GOES BACK AND FORTH, THE BEAT RUNS ON UNDERNEATH", ROLL: "A SHORT PIECE REPEATS", BUILD: "THE LOOP GETS SHORTER AND SHORTER", REVERSE: "BACKWARDS, AND BACK IN TIME", GATE: "THE SOUND IS CUT INTO STEPS", FILTER: "A WAVE THROUGH THE SPECTRUM", DROP: "THE BASS LEAVES FOR ONE BAR", JUMP: "THE NEEDLE LANDS SOMEWHERE ELSE" };
const CX = 1.17, R0 = 0.955, R1 = 0.385;

// ------------------------------------------------------------------------------------------------ state
const ctl = new Buffer("co_ctl"), tap = new Buffer("co_tap"), jam = new Buffer("jam_clock");
const decks = [0, 1].map(function (i) { return { buf: new Buffer(i ? "co_b" : "co_a"), tr: null, ready: false, job: null, map: new Float32Array(scanner.ANGLES * scanner.TURNS * 4), m: new JitterMatrix(i ? "co_mapbm" : "co_mapam", 4, "float32", scanner.ANGLES, scanner.TURNS), turn: 0, turns: 0, level: 0, speed: 0, low: [0, 0, 0], glow: 0, place: 0, hand: false, sig: [0.3, 0.6, 0.2, 0.8] }; });
let tracks = [], B = null, run = 1, playing = false, volume = 0.8, ids = { move: [0, 0], jump: [0, 0], tempo: 0, fade: 0 }, beat = 0, bpm = 124, speedy = 0, fader = 0, kick = 0, level = 0, stale = 99, lastClock = -1;
let started = false, focus = true, full = false, vw = 1280, vh = 720, dpi = 2, screenW = 1470, screenH = 956, waiting = 0, hideIn = 0, cleanIn = 0, last = 0, real = 0, fps = 60, quality = 1, slow = 0;
let recording = false, recName = "", flash = 0, tear = 0, dim = 1, bursts = [], coming = [], odds = null, label = { text: "", sub: "", t: 0, colour: LIME }, view = {}, lamp = 0;
let mg = null, hud = null, hudW = 0, hudH = 0, dirty = true, lastDraw = 0, zones = [], hover = null, drag = null, idle = 0, letters = 1, hidden = false, message = "", messageT = 0, hudMs = 0, clockShown = "";
let mgP = null, panelM = null, panelW = 0, panelH = 0, panelA = 0, panelStep = -1, mgL = null, labelM = null, labelW = 0, labelH = 0, labelA = 0;

function clamp(v, a, b) { return v < a ? a : (v > b ? b : v); }
function ease(from, to, dt, t) { return from + (to - from) * (1 - Math.exp(-dt / t)); }
function dir() { const f = me.patcher.filepath; return f ? f.substring(0, f.lastIndexOf("/") + 1) : ""; }
function keepClean() { if (cleanIn <= 0 && !me.patcher.wind.dirty) cleanIn = 1.5; }        // changes made by the player itself must not make Max ask "save changes?"
function say(s, t) { message = s; messageT = t || 3; dirty = true; }
function put(i, v) { ctl.poke(1, i, v); }
function stamp() { const d = new Date(), z = function (n) { return (n < 10 ? "0" : "") + n; }; return "collider_" + d.getFullYear() + z(d.getMonth() + 1) + z(d.getDate()) + "_" + z(d.getHours()) + z(d.getMinutes()) + z(d.getSeconds()); }

// ------------------------------------------------------------------------------------------------ the crate
function isAudio(n) { const s = n.toLowerCase(); return AUDIO.some(function (e) { return s.endsWith(e); }); }
function makeTrack(path, meta) {
    const file = path.substring(path.lastIndexOf("/") + 1); meta = meta || {}; let h = 2166136261; for (const c of file) { h ^= c.codePointAt(0); h = Math.imul(h, 16777619); } const r = brain.dice(h >>> 0);
    return { path: path, file: file, title: meta.title || file.replace(/\.[^.]+$/, "").replace(/^\d+[\s._-]+/, "").replace(/_/g, " "), about: meta.about || "", key: meta.key || "", bpm: meta.bpm || 0, offset: meta.offset || 0, scratch: meta.scratch, grid: meta.bpm > 0, beats: 0, phrases: null, sr: 44100, gain: 0.7, sig: [r(), r(), r(), r()], scanned: 0 };
}
function readText(path) { const f = new File(path, "read"); if (!f.isopen) return ""; let s = ""; while (f.position < f.eof) { const p = f.readstring(8000); if (!p) break; s += p; } f.close(); return s; }
function addFolder(d) {
    if (d.charAt(d.length - 1) != "/") d += "/"; const names = [], f = new Folder(d); let meta = {}; f.reset(); while (!f.end) { if (isAudio(f.filename) && f.filename.charAt(0) != ".") names.push(f.filename); f.next(); } f.close();
    try { const t = readText(d + "tracks.json"); if (t) meta = JSON.parse(t); } catch (e) { post("collider: tracks.json could not be read:", String(e), "\n"); } names.sort(); names.forEach(function (n) { tracks.push(makeTrack(d + n, meta[n])); });
}
function add() {
    const path = arrayfromargs(arguments).join(" "), before = tracks.length; if (isAudio(path)) tracks.push(makeTrack(path)); else { try { addFolder(path); } catch (e) { } }
    const n = tracks.length - before; say(n ? n + (n == 1 ? " RECORD" : " RECORDS") + " IN THE CRATE. THE DICE WILL FIND " + (n == 1 ? "IT" : "THEM") : "NO AUDIO FILE FOUND", 4); if (n && B && !B.on && playing) begin_set(run); dirty = true;
}
function load(d, i) { const k = decks[d], t = tracks[i]; k.job = null; k.tr = t; k.ready = false; k.turns = 0; k.sig = t.sig; k.map.fill(0); upload(d); t.scanned = 0; put(d * 40, 0); outlet(d, "replace", t.path); dirty = true; }
function loaded(d) {                                         // buffer~ has the file; now read it
    const k = decks[d], t = k.tr, n = k.buf.framecount(), ms = k.buf.length(); if (!t || n < 1000) { if (t && B) { t.bad = true; post("collider: cannot read", t.file, "\n"); } return; }
    t.sr = ms > 0 ? Math.round(n / ms * 1000) : 44100; k.job = scanner.scan(k.buf, t, k.map); k.shown = 0;
}
function upload(d) { const k = decks[d]; k.m.copyarraytomatrix(k.map); outlet(4, d ? "mapb" : "mapa", "jit_matrix", k.m.name); }
function scanSlice() {
    for (const d of (B && !B.waiting ? [1 - B.live, B.live] : [0, 1])) {
        const k = decks[d]; if (!k.job) continue; const t0 = Date.now(); let r; try { do r = k.job.next(); while (!r.done && Date.now() - t0 < 5); } catch (e) { post("collider: scan", String(e), "\n"); r = { done: true }; k.tr.bad = true; }
        k.turns = k.tr.turns || 0; if (r.done) { k.job = null; k.ready = !k.tr.bad; upload(d); if (k.ready && B) B.loaded(d); dirty = true; } else if (k.tr.scanned - k.shown > 0.12) { k.shown = k.tr.scanned; upload(d); } return;
    }
}

// ------------------------------------------------------------------------------------------------ orders from the brain
const hands = {
    load: function (d, i) { load(d, i); },
    ready: function (d) { return decks[d].ready; },
    deck: function (d, t, o) { const b = d * 40; put(b + 1, t.spb); put(b + 2, t.offset * t.sr); put(b + 3, o.b0); put(b + 4, t.gain); put(b + 5, o.cut); put(b + 6, o.filt); put(b + 7, o.send); put(b + 16, o.b0); put(b + 17, 0); put(b + 18, ++ids.jump[d] % 10000); put(b, o.on); },
    set: function (d, k, v) { put(d * 40 + { on: 0, cut: 5, filt: 6, send: 7 }[k], v); },
    move: function (d, name, when, len, arg, pos) { const b = d * 40; put(b + 8, KIND[name]); put(b + 9, when); put(b + 10, len); put(b + 11, arg); put(b + 12, pos); put(b + 13, ++ids.move[d] % 10000); },
    jump: function (d, b0, when) { const b = d * 40; put(b + 16, b0); put(b + 17, when); put(b + 18, ++ids.jump[d] % 10000); },
    fade: function (a, b, when, len) { put(105, a); put(106, b); put(107, when); put(108, len); put(109, ++ids.fade % 10000); },
    tempo: function (v, when) { put(101, v); if (when !== null) { put(102, v); put(103, when); put(104, ++ids.tempo % 10000); } },
    riser: function (end, len, v) { put(114, len); put(115, v); put(113, end); }, impact: function (when, v) { put(117, v); put(116, when); },
    odds: function (title, d, when) { odds = { title: title, names: d.names.map(function (n) { return n.toUpperCase(); }), odds: d.odds, choice: d.choice, t: 0, roll: 1.25 }; panelStep = -1; dirty = true; },
    event: function (e) { coming.push(e); },
    live: function (d, t) { tellKey(); dirty = true; }
};
function tellKey() {                                          // the key of the record that plays, for HOLOCHORD (with the shift in pitch when the record runs faster or slower)
    const d = B && B.on ? B.deck[B.live] : null, t = d ? tracks[d.i] : null, k = t ? brain.parseKey(t.key) : null; jam.poke(1, 3, k ? (k.root + Math.round(12 * Math.log2(bpm / t.bpm)) + 120) % 12 : 0); jam.poke(1, 4, k ? (k.minor ? 1 : 0) : -1);
}
function begin_set(seed) { run = seed; for (let i = 0; i < 98; i++) put(i, 0); ids.fade++; put(115, 0); put(117, 0); const c = B ? B.chaos : 0.4, a = B ? B.auto : true; B = brain.create(hands, tracks); B.chaos = c; B.auto = a; B.beat = beat; bursts = []; coming = []; B.start(seed, beat); dirty = true; }
function newRun() { return 1 + Math.floor(Math.random() * 9999); }

// ------------------------------------------------------------------------------------------------ what a person can do
function audio() { outlet(7, "on"); }
function play() { if (!tracks.length) return; audio(); playing = true; put(100, 1); if (!B || !B.on) begin_set(run); dirty = true; }
function pause() { playing = false; put(100, 0); dirty = true; }
function toggle() { if (playing) pause(); else play(); }
function throwDice(name) { if (!playing) { play(); return; } if (B) B.throwDice(name); }
function next(way) { if (!playing) { play(); return; } if (B && !B.next(way ? { blend: "BLEND", cut: "CUT", echo: "ECHO", backspin: "BACKSPIN", scratchin: "SCRATCH IN", brake: "BRAKE", splice: "SPLICE" }[String(way).toLowerCase()] : undefined)) say("A CHANGE IS ALREADY ON ITS WAY"); }
function setauto(v) { if (!B) return; B.setAuto(v > 0); say(B.auto ? "THE DICE DECIDE" : "YOU DECIDE: DICE, NEXT AND THE TRICKS WAIT FOR YOU"); }
function setchaos(v) { if (!B) return; B.chaos = Math.round(clamp(v, 0, 1) * 100) / 100; dirty = true; }        // whole percent, so that a show can be repeated
function setvolume(v) { volume = clamp(v, 0, 1); put(110, volume); dirty = true; }
function setfader(v) { hands.fade(v, v, 0, 0); }
function setrun(n) { begin_set(clamp(Math.round(n), 1, 9999)); say("RUN " + run + ": THE SAME NUMBER ALWAYS GIVES THE SAME SHOW", 4); }
function pick(i) { if (!playing) play(); if (B && !B.next(undefined, i)) say("A CHANGE IS ALREADY ON ITS WAY"); }
function hold(d, place) { const b = d * 40; if (!decks[d].hand) { decks[d].hand = true; } put(b + 15, place); put(b + 14, 1); }
function release(d) { decks[d].hand = false; put(d * 40 + 14, 0); }
function record(v) {
    const on = v === undefined ? !recording : v > 0; if (on == recording) return; recording = on; if (on) { audio(); recName = stamp() + "_run" + run + ".wav"; outlet(7, "rec", "samptype", "int24"); outlet(7, "rec", "open", dir() + "recordings/" + recName); outlet(7, "rec", 1); say("RECORDING"); } else { outlet(7, "rec", 0); say("SAVED  RECORDINGS/" + recName.toUpperCase(), 5); }
}
function setfull(v) {
    full = v > 0; keepClean(); if (full) { outlet(6, "full", "enable", 1); outlet(6, "full", "visible", 1); outlet(6, "full", "sendwindow", "idlemouse", 1); outlet(6, "full", "fsmenubar", 0); outlet(6, "full", "fullscreen", 1); } else { outlet(6, "full", "fullscreen", 0); hideIn = 0.9; } resize(true);
}
function picture() { const a = arrayfromargs(arguments).join(" "); outlet(4, "picture", a || dir() + "recordings/" + stamp()); if (!a) say("PICTURE SAVED IN RECORDINGS"); }
function screen() { const a = arrayfromargs(arguments); if (a.length >= 4) { screenW = a[2] - a[0]; screenH = a[3] - a[1]; } }
function status() { const f = function (k) { return k.tr ? k.tr.title + " " + k.place.toFixed(2) + " x" + k.speed.toFixed(2) + " lv " + k.level.toFixed(2) + (k.ready ? "" : " reading") : "-"; }; post("collider: fps", fps.toFixed(1), "| hud", hudMs.toFixed(1), "ms | run", run, "event", B ? B.event : 0, "| beat", beat.toFixed(2), "bpm", bpm.toFixed(2), "| fader", fader.toFixed(2), "| A", f(decks[0]), "| B", f(decks[1]), "| live", B ? B.live : "-", "| next", B && B.change ? (B.change.next >= 0 ? tracks[B.change.next].title : "?") + " " + B.change.way + " at " + B.change.at : "-", "| pending", B ? B.pending() : 0, "| level", level.toFixed(2), "\n"); }

function anything() {
    const a = arrayfromargs(arguments);
    switch (messagename) {
        case "mouse": case "mouseidle": case "mouseidleout": pointer(messagename, a); break; case "volume": setvolume(a[0]); break; case "auto": setauto(a[0]); break; case "chaos": setchaos(a[0]); break; case "run": setrun(a[0]); break; case "fader": setfader(a[0]); break; case "deck": pick(clamp(Math.round(a[0]) - 1, 0, tracks.length - 1)); break;
        case "dice": throwDice(a.length ? String(a[0]).toUpperCase() : undefined); break; case "scratch": hold(a[0] > 0 ? 1 : 0, a[1]); break; case "full": setfull(a.length ? a[0] : !full); break; case "hud": hidden = !(a[0] > 0); idle = 0; dirty = true; break;
        case "size": if (inlet == 2 && full && a[0] > 700) { screenW = a[0]; screenH = a[1]; } break;
        default: if (inlet == 0 && messagename.indexOf("/") >= 0) add([messagename].concat(a).join(" "));
    }
}
const CODES = { 0: "a", 1: "s", 2: "d", 3: "f", 4: "h", 5: "g", 6: "z", 7: "x", 8: "c", 9: "v", 11: "b", 12: "q", 13: "w", 14: "e", 15: "r", 16: "y", 17: "t", 31: "o", 32: "u", 34: "i", 35: "p", 37: "l", 38: "j", 39: "'", 40: "k", 41: ";", 45: "n", 46: "m" };      // place of a key on a Mac keyboard: works with any layout and input method
function letter(c, code) { return max.os != "windows" && CODES[code] !== undefined ? CODES[code] : String.fromCharCode(c).toLowerCase(); }
function active(v) { focus = v > 0; }
function key(c, code) {
    if (!focus && !full) return; idle = 0; const ch = letter(c, code); if (c >= 49 && c <= 56) { throwDice(brain.MOVES[c - 49]); return; }
    switch (c) { case 32: toggle(); return; case 27: if (full) setfull(0); return; case 28: setfader(clamp(fader - 0.25, 0, 1)); return; case 29: setfader(clamp(fader + 0.25, 0, 1)); return; case 30: setvolume(volume + 0.05); return; case 31: setvolume(volume - 0.05); return; }
    switch (ch) { case "d": throwDice(); break; case "n": next(); break; case "a": setauto(B && B.auto ? 0 : 1); break; case "z": setchaos((B ? B.chaos : 0) - 0.1); break; case "x": setchaos((B ? B.chaos : 0) + 0.1); break; case "s": setrun(newRun()); break; case "l": outlet(6, "open"); break; case "r": record(); break; case "f": setfull(!full); break; case "h": hidden = !hidden; dirty = true; break; case "p": picture(); break; }
}

// ------------------------------------------------------------------------------------------------ mouse
function camera() { const asp = vw / vh; view = { asp: asp, H: 2.18, D: 1.36, p: 1.012, f: 1.70 * Math.min(1, asp / 1.72), s: 0.045, k: clamp(Math.min(vw / 1280, vh / 720), 0.5, 2.2) }; }
function ground(px, py) {                                    // the point on the table under a point of the window
    const v = view, X = (px / vw * 2 - 1) * v.asp, Y = (1 - py / vh) * 2 - 1 - v.s, cp = Math.cos(v.p), sp = Math.sin(v.p), dy = -sp * v.f + cp * Y, dz = cp * v.f + sp * Y; if (dy > -0.01) return null; const t = v.H / -dy; return [X * t, -v.D + dz * t];
}
function project(x, y, z, o) { const v = view, cp = Math.cos(v.p), sp = Math.sin(v.p), ry = y - v.H, rz = z + v.D, d = -sp * ry + cp * rz; o[0] = x * v.f / d / v.asp; o[1] = (cp * ry + sp * rz) * v.f / d + v.s; o[2] = v.f / d; return d > 0.75; }
function deckAt(x, y) { const g = ground(x, y); if (!g) return null; for (let d = 0; d < 2; d++) { const u = g[0] + (d ? -CX : CX), w = g[1], r = Math.hypot(u, w); if (r < 1.06) return { d: d, r: r, a: Math.atan2(w, u) }; } return null; }
function zoneAt(x, y) { for (let i = zones.length - 1; i >= 0; i--) { const z = zones[i]; if (x >= z.x0 && x <= z.x1 && y >= z.y0 && y <= z.y1) return z; } return null; }
function slide(z, x) { const v = clamp((x - z.x0) / (z.x1 - z.x0), 0, 1); if (z.id == "chaos") setchaos(v); else if (z.id == "volume") setvolume(v); else if (z.id == "fader") setfader(Math.abs(v - 0.5) < 0.03 ? 0.5 : v); }
function pointer(kind, a) {
    if (kind == "mouseidleout") { hover = null; dirty = true; return; } const x = a[0], y = a[1], press = kind == "mouse" && a[2] > 0; idle = 0; const z = hidden ? null : zoneAt(x, y);
    if (kind == "mouseidle") { const id = z ? z.id + z.arg : "", old = hover ? hover.id + hover.arg : ""; if (id != old) dirty = true; hover = z; return; }
    if (press && !drag) {
        const q = z ? null : deckAt(x, y); drag = { zone: z, disc: q, a: q ? q.a : 0 }; if (z) { if (z.slider) slide(z, x); else click(z); } else if (q && decks[q.d].tr && decks[q.d].ready) { drag.place = decks[q.d].place; hold(q.d, drag.place); } return;
    }
    if (press && drag) {
        if (drag.zone) { if (drag.zone.slider) slide(drag.zone, x); return; } if (!drag.disc || drag.place === undefined) return; const g = ground(x, y); if (!g) return; const d = drag.disc.d, an = Math.atan2(g[1], g[0] + (d ? -CX : CX)); let da = an - drag.a; if (da > Math.PI) da -= 2 * Math.PI; if (da < -Math.PI) da += 2 * Math.PI; drag.a = an;
        drag.place -= da / (2 * Math.PI) * (decks[d].tr.perTurn || 4); hold(d, drag.place); return;                        // the hand moves the groove, the groove moves the sound
    }
    if (!press && drag) { if (drag.disc) release(drag.disc.d); drag = null; dirty = true; }
}
function click(z) {
    switch (z.id) {
        case "play": toggle(); break; case "auto": setauto(B && B.auto ? 0 : 1); break; case "dice": throwDice(); break; case "next": next(); break; case "move": throwDice(brain.MOVES[z.arg]); break; case "track": pick(z.arg); break; case "run": setrun(newRun()); break;
        case "load": outlet(6, "open"); drag = null; break; case "rec": record(); break; case "full": setfull(!full); drag = null; break;
    }
}

// ------------------------------------------------------------------------------------------------ collisions: particle tracks in a magnetic field
const BN = 34, BM = 40, BMAX = 3, N = BN * BM * BMAX, mesh = { pos: new JitterMatrix("co_burstp", 3, "float32", N, 3), col: new JitterMatrix("co_burstc", 4, "float32", N, 3) }, mp = new Float32Array(N * 9), mc = new Float32Array(N * 12); let quietMesh = false;
function burst(power, colour, at) {
    const list = []; for (let i = 0; i < BN; i++) { const th = Math.random() * 2 * Math.PI, up = Math.pow(Math.random(), 0.7), e = 0.35 + 0.65 * Math.random(), curl = (Math.random() < 0.5 ? -1 : 1) * (0.4 + 5.5 * Math.pow(Math.random(), 2.2)); list.push({ th: th, up: up * 1.15, v: (0.8 + 1.7 * e) * (0.7 + 0.5 * power), curl: curl, drag: 0.25 + Math.abs(curl) * 0.22, c: Math.random() < 0.55 ? colour : Math.random() < 0.5 ? [1, 1, 1] : Math.random() < 0.5 ? BLUE : RED, w: 0.0022 + 0.0034 * Math.random() * power, late: Math.random() * 0.05 }); }
    bursts.push({ t: 0, list: list, power: power, x: at || 0 }); if (bursts.length > BMAX) bursts.shift(); flash = Math.max(flash, 0.35 + 0.65 * power);
}
const pt = [0, 0, 0], px = new Float32Array(BM), py = new Float32Array(BM), pw = new Float32Array(BM);
function particles(dt) {
    bursts.forEach(function (b) { b.t += dt; }); bursts = bursts.filter(function (b) { return b.t < 2.4; }); if (!bursts.length) { if (quietMesh) return; quietMesh = true; } else quietMesh = false; mc.fill(0); let q = 0;
    bursts.forEach(function (b) {
        const grow = 1 - Math.exp(-b.t / 0.16), fade = Math.pow(clamp(1 - b.t / 2.4, 0, 1), 1.8);
        b.list.forEach(function (p) {
            const len = 1.5 * grow; for (let j = 0; j < BM; j++) { const s = len * j / (BM - 1), r = p.v * (1 - Math.exp(-s * p.drag)) / p.drag, a = p.th + p.curl * s, m = p.curl * p.curl + p.drag * p.drag, ex = Math.exp(-p.drag * s), X = p.v * ((p.drag * Math.cos(p.th) + p.curl * Math.sin(p.th) * -1) - ex * (p.drag * Math.cos(a) - p.curl * Math.sin(a))) / m, Z = p.v * ((p.drag * Math.sin(p.th) + p.curl * Math.cos(p.th)) - ex * (p.drag * Math.sin(a) + p.curl * Math.cos(a))) / m; const ok = project(b.x + X, 0.02 + p.up * r * 0.55, Z, pt); px[j] = pt[0] * view.asp; py[j] = pt[1]; pw[j] = ok ? pt[2] : 0; }
            for (let j = 0; j < BM; j++) {
                const i0 = j ? j - 1 : 0, i1 = j < BM - 1 ? j + 1 : j, tx = px[i1] - px[i0], ty = py[i1] - py[i0], l = Math.hypot(tx, ty) + 1e-9, w = p.w * pw[j] * 1.6, nx = -ty / l * w, ny = tx / l * w, o = q * BM + j, ends = j == 0 || j == BM - 1 ? 0 : 1, tail = j / (BM - 1), e = ends * (pw[i0] > 0 && pw[j] > 0 && pw[i1] > 0 ? 1 : 0) * fade * (0.55 + 1.5 * Math.exp(-b.t * 5)) * (0.25 + 0.75 * Math.pow(tail, 0.7)) * (b.t < 0.5 && j > BM - 5 ? 2.4 : 1) * b.power * 2.6;
                for (let r = 0; r < 3; r++) { const k = (r * N + o) * 3; mp[k] = (px[j] + (r - 1) * nx) / view.asp; mp[k + 1] = py[j] + (r - 1) * ny; mp[k + 2] = 0; } const k = (N + o) * 4; mc[k] = p.c[0] * e; mc[k + 1] = p.c[1] * e; mc[k + 2] = p.c[2] * e; mc[k + 3] = 1;
            } q++;
        });
    });
    for (let o = q * BM; o < N; o++) for (let r = 0; r < 3; r++) { const k = (r * N + o) * 3; mp[k] = mp[k + 1] = 2; } mesh.pos.copyarraytomatrix(mp); mesh.col.copyarraytomatrix(mc); outlet(5, "colors", "jit_matrix", mesh.col.name); outlet(5, "points", "jit_matrix", mesh.pos.name);
}

// ------------------------------------------------------------------------------------------------ one frame
function bang() {
    if (inlet != 1) return; if (!started) { if (++waiting > 90) begin(); return; }
    const t0 = Date.now(), dt = clamp((t0 - last) / 1000, 0.001, 0.1); last = t0; real += dt; idle += dt; fps = ease(fps, 1 / dt, dt, 0.5);
    if (Math.floor(real * 4) != Math.floor((real - dt) * 4)) { if (full) outlet(6, "full", "getsize"); resize(false); tellKey(); } if (hideIn > 0 && (hideIn -= dt) <= 0 && !full) { outlet(6, "full", "visible", 0); outlet(6, "full", "enable", 0); } if (cleanIn > 0 && (cleanIn -= dt) <= 0) outlet(6, "clean");
    slow = fps < 46 ? slow + dt : Math.max(0, slow - dt); if (slow > 2.5 && quality > 0.45) { quality *= 0.8; slow = 0; resize(true); }

    const v = tap.peek(1, 0, 60); stale = v[0] == lastClock ? stale + 1 : 0; lastClock = v[0]; const on = stale < 15; beat = v[1] + v[2]; bpm = v[3] || 124; speedy = v[4]; fader = v[5]; kick = on ? v[51] : ease(kick, 0, dt, 0.1); level = ease(level, on ? v[50] : 0, dt, 0.06);
    if (B && playing) B.tick(beat); scanSlice();
    for (let i = coming.length - 1; i >= 0; i--) if (beat >= coming[i].beat - 0.02) { const e = coming.splice(i, 1)[0], way = e.kind == "way"; burst(way ? 1 : 0.55, way ? LIME : DECK[e.deck], 0); label = { text: e.name, sub: "EVENT " + e.n + (way ? "" : "   " + (ABOUT[e.name] || "")), t: 2.6, colour: way ? LIME : INK }; drawLabel(); if (e.name == "SCRATCH" || e.name == "REVERSE" || e.name == "GATE" || way) tear = way ? 0.40 : 0.28; dirty = true; }
    decks.forEach(function (k, d) {
        const o = 10 + d * 20, per = k.tr && k.tr.perTurn || 4, sp = on ? v[o + 2] : 0; k.place = v[o]; k.speed = sp; k.turn = k.ready ? k.place / per : k.turn; const g = on && k.ready ? v[o + 7] : 0; k.level = ease(k.level, g * Math.min(1, speedy * 1.2 + (k.hand ? 1 : 0)), dt, 0.03); for (let j = 0; j < 3; j++) k.low[j] = Math.min(1, (on ? v[o + 3 + j] : 0) * [2.0, 2.4, 3.2][j] * (k.ready ? 1 : 0));
    });
    flash = flash < 0.004 ? 0 : ease(flash, 0, dt, 0.20); tear = tear < 0.004 ? 0 : ease(tear, 0, dt, 0.16); dim = ease(dim, playing || (decks[0].hand || decks[1].hand) ? 0 : 1, dt, 0.4); lamp += dt; particles(dt);
    if (messageT > 0) { messageT -= dt; if (messageT <= 0) { message = ""; dirty = true; } } if (label.t > 0) { label.t -= dt; if (label.t <= 0) dirty = true; }
    const quiet = playing && idle > 6 && !drag; letters = ease(letters, hidden ? 0 : quiet ? 0.0 : 1, dt, 0.4); panel(dt);
    const cs = clockText(); if (cs != clockShown && t0 - lastDraw > 600) { clockShown = cs; dirty = true; } if (dirty && (letters > 0.01 || !lastDraw) && t0 - lastDraw > 60) { lastDraw = t0; draw(); hudMs = ease(hudMs, Date.now() - t0, 1, 4); }
    const s = function () { outlet(2, "param", ...arguments); }, f = function () { outlet(3, "param", ...arguments); }, a = decks[0], b = decks[1];
    s("uTime", lamp % 3600); s("uKick", kick); s("uLevel", Math.min(1, level * 1.1)); s("uFlash", flash); s("uDeckA", a.turn, a.turns, a.level, a.speed); s("uDeckB", b.turn, b.turns, b.level, b.speed); s("uLowA", a.low[0], a.low[1], a.low[2]); s("uLowB", b.low[0], b.low[1], b.low[2]); s("uSigA", ...a.sig); s("uSigB", ...b.sig); s("uTouch", a.hand ? 1 : 0, b.hand ? 1 : 0);
    f("uTime", real % 3600); f("uLevel", Math.min(1, level)); f("uHud", letters); f("uBreak", tear); f("uDim", dim * 0.75); f("uPanelOn", panelA); labelA = ease(labelA, label.t > 0.5 ? 1 : 0, dt, label.t > 0.5 ? 0.03 : 0.25); f("uLabelOn", labelA); outlet(4, "draw", "jit_gl_texture", "co_mapa");
}
function clockText() { return playing ? bpm.toFixed(1) : "p"; }
function resize(force) {
    let w, h; if (full) { w = screenW; h = screenH; } else { const s = me.patcher.wind.size; w = Math.max(320, Math.round(s[0])); h = Math.max(200, Math.round(s[1])); } if (!force && w == vw && h == vh) return;
    if (started) keepClean(); vw = w; vh = h; dpi = Math.min(2, 2880 / vw); camera(); const pw = Math.round(vw * dpi / 2) * 2, ph = Math.round(vh * dpi / 2) * 2, q = Math.min(1, 2560 / pw) * quality, v = view, k = v.k; if (!full) { outlet(6, "view", "presentation_rect", 0, 0, vw, vh); }
    outlet(2, "dim", Math.round(pw * q / 2) * 2, Math.round(ph * q / 2) * 2); outlet(5, "size", "dim", pw, ph); outlet(3, "dim", pw, ph); outlet(2, "param", "uAspect", v.asp); outlet(2, "param", "uCam", v.H, v.D, v.p, v.f); outlet(2, "param", "uShift", v.s); outlet(3, "param", "uUnit", 1 / vw, 1 / vh, k); outlet(3, "param", "uPanel", vw / 2 - 215 * k, 18 * k, 430 * k, 128 * k); panelStep = -1; if (label.t > 0) drawLabel(); dirty = true;
}

// ------------------------------------------------------------------------------------------------ lettering
const SYSTEM = max.os == "windows" ? "Microsoft YaHei" : "PingFang SC";
function colour(c, a) { mg.set_source_rgba(c[0], c[1], c[2], a); }
function width(s, size, track) { if (font.known(s)) return font.measure(s, size, track); mg.select_font_face(SYSTEM); mg.set_font_size(size * 1.42); const m = mg.text_measure(s); return m ? m[0] : s.length * size; }
function text(s, x, y, size, c, a, o) {
    o = o || {}; const track = o.track === undefined ? 2.6 : o.track; let w = width(s, size, track); if (o.max && w > o.max) { size *= Math.max(o.min || 0.5, o.max / w); w = width(s, size, track); while (w > o.max && s.length > 4) { s = s.substring(0, s.length - 2).trim() + "."; w = width(s, size, track); } }
    if (o.align == "r") x -= w; else if (o.align == "c") x -= w / 2; colour(c, a); if (font.known(s)) font.draw(mg, s, x, y, size, track, o.weight || Math.max(1, size * 0.105)); else { mg.select_font_face(SYSTEM); mg.set_font_size(size * 1.42); mg.move_to(x, y); mg.show_text(s); } return w;
}
function line(x0, y0, x1, y1, w) { mg.set_line_width(w); mg.move_to(x0, y0); mg.line_to(x1, y1); mg.stroke(); }
function zone(id, arg, x0, y0, x1, y1, slider) { zones.push({ id: id, arg: arg, x0: x0, y0: y0, x1: x1, y1: y1, slider: !!slider }); }
function over(id, arg) { return hover && hover.id == id && hover.arg == arg; }
function surface(m) { m.clear_surface(); m.identity_matrix(); m.set_line_cap("round"); m.set_line_join("round"); }

// The odds. Before every decision the bars show how likely each possibility is. Then the dice roll, and one bar takes it all.
function panel(dt) {
    if (!odds) { panelA = ease(panelA, 0, dt, 0.2); return; } odds.t += dt; panelA = ease(panelA, odds.t < odds.roll + 1.9 ? 1 : 0, dt, odds.t < 1 ? 0.06 : 0.25); if (odds.t > odds.roll + 3) { odds = null; return; }
    const x = clamp(odds.t / odds.roll, 0, 1), step = x < 1 ? Math.floor(16 * (1 - Math.pow(1 - x, 2.2))) : 100 + Math.floor(clamp((odds.t - odds.roll) / 0.35, 0, 1) * 10); if (step == panelStep) return; panelStep = step;
    const k = view.k, w = 430 * k, h = 128 * k, W = Math.round(w * dpi), H = Math.round(h * dpi), old = mg; if (!mgP || W != panelW || H != panelH) { panelW = W; panelH = H; if (mgP) mgP.freepeer(); mgP = new JitterObject("jit.mgraphics", W, H); panelM = new JitterMatrix("co_panelm", 4, "char", W, H); } surface(mgP); mg = mgP; mg.scale(dpi, dpi);
    const n = odds.names.length, shown = Math.min(10, n), first = clamp(odds.choice - 5, 0, n - shown), done = step >= 100 ? (step - 100) / 10 : 0, at = step < 100 ? first + (step * 7 + odds.choice + 3) % shown : odds.choice, gap = 6 * k, bw = Math.min(46 * k, (w - 20 * k) / shown - gap), x0 = w / 2 - (shown * (bw + gap) - gap) / 2, base = 88 * k, top = 60 * k; let mx = 0; odds.odds.forEach(function (o) { mx = Math.max(mx, o); });
    text(odds.title, w / 2, 12 * k, 6.6 * k, INK, 0.8, { align: "c", track: 4 });
    for (let i = 0; i < shown; i++) {
        const j = first + i, x = x0 + i * (bw + gap), win = j == odds.choice, p = odds.odds[j] / (mx || 1), hgt = Math.max(1.5 * k, top * (win ? p + (1 - p) * done : p * (1 - done))), lit = j == at; colour(lit ? LIME : INK, lit ? 1 : 0.30 * (1 - done) + 0.05); mg.rectangle(x, base - hgt, bw, hgt); mg.fill();
        text(odds.names[j], x + bw / 2, base + 13 * k, 5.4 * k, lit ? LIME : INK, lit ? 1 : 0.62 * (1 - 0.75 * done), { align: "c", track: 1.6, max: (win && done > 0.5 ? 150 : bw + 3 * k / 1), min: 0.62, weight: Math.max(1, 0.62 * k) }); if (step < 100 || win) text(Math.round(100 * (win && done >= 1 ? odds.odds[j] : odds.odds[j])) + "%", x + bw / 2, base - hgt - 4 * k, 4.6 * k, lit ? LIME : INK, lit ? 0.95 : 0.45, { align: "c", track: 1.2, weight: Math.max(1, 0.55 * k) });
    }
    mg.matrixcalc(panelM, panelM); mg = old; outlet(4, "panel", "jit_matrix", panelM.name);
}

function drawLabel() {                                        // the event that just happened, a small picture of its own
    const k = view.k, w = 560 * k, h = 60 * k, W = Math.round(w * dpi), H = Math.round(h * dpi), old = mg; if (!mgL || W != labelW || H != labelH) { labelW = W; labelH = H; if (mgL) mgL.freepeer(); mgL = new JitterObject("jit.mgraphics", W, H); labelM = new JitterMatrix("co_labelm", 4, "char", W, H); }
    outlet(3, "param", "uLabel", vw / 2 - w / 2, vh * 0.725 - 26 * k, w, h); surface(mgL); mg = mgL; mg.scale(dpi, dpi); text(label.text, w / 2, 26 * k, 19 * k, label.colour, 1, { align: "c", track: 5, weight: 2.0 * k }); text(label.sub, w / 2, 46 * k, 6.2 * k, INK, 0.85, { align: "c", track: 3, max: 540 * k }); mg.matrixcalc(labelM, labelM); mg = old; outlet(4, "label", "jit_matrix", labelM.name);
}

function draw() {
    const W = Math.round(vw * dpi / 2) * 2, H = Math.round(vh * dpi / 2) * 2; if (!mg || W != hudW || H != hudH) { hudW = W; hudH = H; if (mg) mg.freepeer(); mg = new JitterObject("jit.mgraphics", W, H); hud = new JitterMatrix("co_hudm", 4, "char", W, H); }
    dirty = false; zones = []; surface(mg); mg.scale(W / vw, H / vh); const k = view.k, u = function (v) { return v * k; }, m = u(34), x1 = vw - m, chaos = B ? B.chaos : 0.4, auto_ = B ? B.auto : true;
    // top left
    text("COLLIDER", m, m + u(15), u(15), INK, 1, { track: 7.5, weight: u(2.1) }); { const w = text("RUN " + ("0000" + run).slice(-4), m, m + u(38), u(7.4), LIME, 1, { track: 3 }); zone("run", 0, m - u(6), m + u(26), m + w + u(6), m + u(44)); text("EVENT " + (B ? B.event : 0), m + w + u(18), m + u(38), u(7.4), INK, 0.85, { track: 3 }); }
    text("GROOVES = THE MUSIC   ONE TURN = ONE BAR", m, m + u(55), u(6.0), INK, 0.62, { track: 3 });
    let y = m + u(84); const c1 = m + u(56), item = function (id, key_, name, val, on_, arg) { const h = over(id, arg || 0); text(key_, m, y, u(6.8), LIME, 0.95, { track: 2 }); const w = text(name, c1, y, u(6.8), h ? LIME : INK, h ? 1 : 0.92, { track: 3 }); let w2 = 0; if (val) w2 = u(16) + text(val, c1 + w + u(16), y, u(6.8), on_ ? LIME : INK, on_ ? 1 : 0.7, { track: 3 }); zone(id, arg || 0, m - u(6), y - u(13), c1 + w + w2 + u(6), y + u(7)); y += u(20); };
    item("play", "SPACE", playing ? "PAUSE" : "PLAY", "", false); item("dice", "D", "THROW THE DICE", "", false); item("next", "N", "NEXT RECORD NOW", "", false); item("auto", "A", "AUTO", auto_ ? "ON" : "OFF", auto_);
    [["chaos", "Z X", "CHAOS", chaos], ["volume", "", "VOLUME", volume]].forEach(function (q) { const v0 = c1 + u(66), v1 = v0 + u(84), vx = v0 + (v1 - v0) * q[3], h = over(q[0], 0); text(q[1], m, y, u(6.8), LIME, 0.95, { track: 2 }); text(q[2], c1, y, u(6.8), INK, 0.92, { track: 3 }); colour(INK, 0.30); line(v0, y - u(3.2), v1, y - u(3.2), u(1.2)); colour(LIME, 1); line(v0, y - u(3.2), vx, y - u(3.2), u(2)); colour(h ? LIME : [1, 1, 1], 1); mg.ellipse(vx - u(4), y - u(7.2), u(8), u(8)); mg.fill(); text(String(Math.round(q[3] * 100)), v1 + u(12), y, u(6.8), INK, 0.8, { track: 2 }); zone(q[0], 0, v0, y - u(14), v1, y + u(8), true); y += u(20); });
    // top right: the crate
    const rows = Math.min(8, tracks.length), cur = B && B.deck[B.live] ? B.deck[B.live].i : -1, nx = B && B.change ? B.change.next : -1, first = clamp((nx >= 0 ? nx : cur) - 4, 0, Math.max(0, tracks.length - rows));
    for (let r = 0; r < rows; r++) { const i = first + r, t = tracks[i], yy = m + u(9) + r * u(18.5), on_ = i == cur, nxt = i == nx, h = over("track", i), c = on_ ? DECK[B.live] : nxt ? LIME : INK; text(t.bpm ? String(Math.round(t.bpm)) : "?", x1, yy, u(6.8), c, on_ || nxt ? 0.95 : 0.5, { align: "r" }); const w = text(t.title, x1 - u(34), yy, u(7.2), h ? LIME : c, on_ || nxt || h ? 1 : 0.74, { align: "r", track: 3, max: u(190), min: 0.9 }); if (on_ || nxt) { colour(c, 1); mg.ellipse(x1 - u(34) - w - u(14), yy - u(5.6), u(4), u(4)); mg.fill(); } zone("track", i, x1 - u(34) - w - u(18), yy - u(12), x1 + u(8), yy + u(6)); }
    if (tracks.length > rows) text((first + 1) + "-" + (first + rows) + " OF " + tracks.length, x1, m + u(9) + rows * u(18.5), u(5.8), INK, 0.5, { align: "r" });
    // under the records
    decks.forEach(function (q, d) { const t = q.tr; if (!t) return; const X = d ? x1 : m, al = { align: d ? "r" : "l" }, c = DECK[d], play_ = B && B.deck[d] && decks[d].level > 0.02, facts = []; if (t.bpm) facts.push((t.guessed !== undefined || !t.grid ? "" : "") + Math.round(t.bpm) + " BPM"); if (t.bpm && play_ && Math.abs(bpm / t.bpm - 1) > 0.002) facts.push((bpm > t.bpm ? "+" : "−") + Math.abs((bpm / t.bpm - 1) * 100).toFixed(1) + "%"); if (t.key) facts.push(t.key.toUpperCase().replace(/^([A-G])B?M?$/, function (s) { return s; })); if (t.about) facts.push(t.about); if (!q.ready) facts.push("READING " + Math.round(100 * (t.scanned || 0)) + "%");
        text(t.title, X, vh - u(43), u(15), play_ ? INK : INK, play_ ? 1 : 0.6, { align: al.align, track: 2.4, weight: u(1.7), max: u(330) }); facts[facts.indexOf(t.key.toUpperCase())] = keyName(t.key); text(facts.filter(Boolean).join("   "), X, vh - u(24), u(6.6), c, play_ ? 1 : 0.6, { align: al.align, track: 3, max: u(330) }); });
    // middle: fader and tricks
    const fw = u(150), fx = vw / 2 - fw / 2, fy = vh - u(82), hx = fx + fw * fader; colour(INK, 0.30); line(fx, fy, fx + fw, fy, u(1.2)); for (let i = 0; i <= 4; i++) { colour(INK, 0.4); line(fx + fw * i / 4, fy - u(3), fx + fw * i / 4, fy + u(3), u(1)); } const hc = [0, 1, 2].map(function (i) { return BLUE[i] * (1 - fader) + RED[i] * fader; }); colour(hc, 1); mg.rectangle_rounded(hx - u(5), fy - u(9), u(10), u(18), u(3), u(3)); mg.fill(); zone("fader", 0, fx, fy - u(12), fx + fw, fy + u(12), true);
    const pw = u(72), pg = u(6), p0 = vw / 2 - (4 * pw + 3 * pg) / 2; brain.MOVES.forEach(function (n, i) { const X = p0 + (i % 4) * (pw + pg), Y = vh - u(58) + (i >> 2) * u(23), h = over("move", i), act = label.t > 1.2 && label.text == n; colour(act ? LIME : DARK, act ? 0.95 : 0.45); mg.rectangle_rounded(X, Y, pw, u(18), u(6), u(6)); mg.fill(); colour(act || h ? LIME : INK, act || h ? 1 : 0.42); mg.set_line_width(u(0.9)); mg.rectangle_rounded(X, Y, pw, u(18), u(6), u(6)); mg.stroke(); text(String(i + 1), X + u(7), Y + u(11.6), u(5.0), act ? DARK : LIME, 1, { track: 1 }); text(n, X + u(17), Y + u(11.6), u(5.0), act ? DARK : INK, 1, { track: 1.6 }); zone("move", i, X, Y, X + pw, Y + u(18)); });
    // right: files
    let x = x1; const y2 = m + u(9) + rows * u(18.5) + u(24); [["full", full ? "EXIT" : "FULL"], ["rec", recording ? "STOP" : "REC"], ["load", "LOAD"]].forEach(function (q) { const h = over(q[0], 0), w = text(q[1], x, y2, u(6.8), q[0] == "rec" && recording ? [1, 0.28, 0.22] : h ? LIME : INK, h ? 1 : 0.9, { align: "r", track: 3 }); zone(q[0], 0, x - w - u(6), y2 - u(14), x + u(6), y2 + u(9)); x -= w + u(17); });
    if (!playing) { text(tracks.length ? "PRESS SPACE" : "DROP MUSIC HERE", vw / 2, vh * 0.30, u(9), INK, 0.95, { align: "c", track: 5, weight: u(1.1) }); text(tracks.length ? "THE DICE DO THE REST" : "FILES OR A FOLDER", vw / 2, vh * 0.30 + u(18), u(6.2), INK, 0.7, { align: "c", track: 3.5 }); }
    let hint = message; if (!hint && hover) hint = { play: "SPACE", dice: "D     SOMETHING HAPPENS ON THE NEXT BEAT", next: "N     ANOTHER RECORD, AS SOON AS THE BAR ALLOWS IT", auto: "A     ON: THE DICE DECIDE     OFF: YOU DECIDE", chaos: "Z X     0 = A CAREFUL DJ, 1 = PURE CHANCE", volume: "UP / DOWN", track: "CLICK: THIS ONE NEXT", run: "S     A NEW RUN. THE SAME NUMBER GIVES THE SAME SHOW", fader: "LEFT / RIGHT", move: hover.id == "move" ? (hover.arg + 1) + "     " + ABOUT[brain.MOVES[hover.arg]] : "", load: "L     OPEN MUSIC, OR DROP FILES ON THE PICTURE", rec: "R     RECORD THE SHOW", full: "F     FULL SCREEN, ESC RETURNS" }[hover.id] || ""; if (hint) text(hint, vw / 2, vh - u(8), u(6.0), INK, 0.9, { align: "c", track: 3 });
    mg.matrixcalc(hud, hud); outlet(4, "hud", "jit_matrix", hud.name);
}
function keyName(s) { const k = brain.parseKey(s); return k ? ["C", "D♭", "D", "E♭", "E", "F", "F♯", "G", "A♭", "A", "B♭", "B"][k.root] + (k.minor ? " MINOR" : " MAJOR") : ""; }

// ------------------------------------------------------------------------------------------------ start and stop
function loadbang() { const t = new Task(begin, me); t.schedule(400); }
function begin() {
    if (started) return; last = Date.now(); tracks = []; for (let i = 0; i < 128; i++) put(i, 0); put(101, 124); put(110, volume); put(111, 0.75); put(112, 0.62); try { addFolder(dir() + "tracks/"); } catch (e) { post("collider: no tracks folder found\n"); }
    run = newRun(); B = brain.create(hands, tracks); outlet(6, "screen"); started = true; outlet(5, "size", "sendoutput", "rectangle", 0); resize(true); upload(0); upload(1); burst(0.9, LIME, 0);
}
function notifydeleted() { for (const o of [mg, hud, mgP, panelM, mgL, labelM, mesh.pos, mesh.col, decks[0].m, decks[1].m]) if (o) o.freepeer(); }
