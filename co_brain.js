/*
 * co_brain.js  -  the random DJ. It throws dice for everything: which record comes next, where the needle lands, how the two records
 * are joined, which tricks are played in between. But it only ever acts on the beat, and it likes what fits (tempo, key, energy).
 * CHAOS says how much it cares: 0 = a careful DJ, 1 = pure chance.
 *
 * All dice come from one number, the RUN. The same run with the same crate gives the same show, down to the last scratch
 * (as long as nobody touches the records).
 *
 * This file knows nothing about Max. collider.js calls tick(beat) and gives it an "out" object that carries out the orders.
 */

function dice(seed) {                                        // mulberry32: small, quick, good enough for a DJ
    let a = seed >>> 0;
    return function () { a = (a + 0x6D2B79F5) >>> 0; let t = a; t = Math.imul(t ^ (t >>> 15), t | 1); t ^= t + Math.imul(t ^ (t >>> 7), t | 61); return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
}

const WAYS = ["BLEND", "CUT", "ECHO", "BACKSPIN", "SCRATCH IN", "BRAKE", "SPLICE"];
const MOVES = ["SCRATCH", "ROLL", "BUILD", "REVERSE", "GATE", "FILTER", "DROP", "JUMP"];

function parseKey(s) {                                       // "Bbm" -> { root: 10, minor: true }
    const m = /^([A-Ga-g])([#b♯♭]?)\s*(m(?!aj)|min)?/.exec(s || ""); if (!m) return null;
    const r = { C: 0, D: 2, E: 4, F: 5, G: 7, A: 9, B: 11 }[m[1].toUpperCase()] + (m[2] == "#" || m[2] == "♯" ? 1 : m[2] ? -1 : 0); return { root: (r + 12) % 12, minor: !!m[3] };
}
function fit(a, b) {                                         // 0..1: how well two keys go together (distance on the circle of fifths; relative keys are neighbours)
    if (!a || !b) return 0.5; const f = function (k) { return (((k.minor ? k.root + 3 : k.root) * 7) % 12 + 12) % 12; }; let d = Math.abs(f(a) - f(b)); d = Math.min(d, 12 - d); return [1, 0.85, 0.5, 0.28, 0.15, 0.08, 0.05][d];
}

function create(out, tracks) {
    const B = { run: 0, event: 0, chaos: 0.4, auto: true, live: 0, tempo: 124, deck: [null, null], change: null, beat: 0, odds: null, busyUntil: 0, lastWay: "", history: [], x: 0, on: false, sweep: null };
    let rnd = dice(1), items = [];

    const between = function (a, b) { return a + (b - a) * rnd(); };
    const pick = function (list) { return list[Math.floor(rnd() * list.length)]; };
    const chance = function (p) { return rnd() < p; };
    function draw(names, weights) {                          // one throw with loaded dice; the odds are kept for the picture
        let sum = 0; weights.forEach(function (w) { sum += w; }); let r = rnd() * sum, i = 0; while (i < weights.length - 1 && (r -= weights[i]) > 0) i++; while (weights[i] <= 0 && i > 0) i--;
        return { names: names, odds: weights.map(function (w) { return w / (sum || 1); }), choice: i };
    }
    function at(beat, f, lead) { const it = { beat: beat, due: beat - (lead === undefined ? 0.35 : lead), f: f, n: at.n = (at.n || 0) + 1 }; items.push(it); items.sort(function (a, b) { return a.due - b.due || a.n - b.n; }); return it; }
    function say(kind, name, beat, deck) { B.event++; out.event({ kind: kind, name: name, beat: beat, deck: deck, n: B.event }); }

    // ---------------------------------------------------------------------------------------- start
    function start(seed, beat, first) {
        B.run = seed; B.event = 0; rnd = dice(seed * 7919 + 13); items = []; B.history = []; B.change = null; B.odds = null; B.lastWay = ""; B.busyUntil = 0; B.on = true; B.live = 0; B.sweep = null; if (!tracks.length) { B.on = false; return; }
        const d = draw(tracks.map(function (t) { return t.title; }), tracks.map(function () { return 1; })); if (first !== undefined) d.choice = first; out.odds("FIRST RECORD", d, beat); B.first = d.choice; out.load(0, d.choice); B.waiting = { deck: 0, i: d.choice, beat: beat };
    }
    function loaded(deck) {                                  // the record is on the deck and has been read
        if (B.waiting && B.waiting.deck == deck) {
            const t = tracks[B.waiting.i], n = Math.max(1, Math.floor(t.beats / 32)), cue = 32 * Math.floor(rnd() * Math.min(n, Math.max(1, Math.floor(n * 0.4)))), go = Math.ceil(B.beat / 4 + 0.05) * 4; B.waiting = null;
            B.deck[deck] = { i: tracks.indexOf(t), b0: go - cue }; out.tempo(t.bpm, 0); B.tempo = t.bpm; out.deck(deck, t, { on: 1, b0: go - cue, cut: 0, filt: 0, send: 0 }); out.fade(deck, deck, go, 0); B.x = deck; B.live = deck; B.history.push(B.deck[deck].i); out.live(deck, t); plan(go, cue);
        }
    }

    // ---------------------------------------------------------------------------------------- how long this record stays, and what happens on the way
    function plan(from, cue) {
        const t = tracks[B.deck[B.live].i], left = Math.floor((t.beats - cue) / 8) * 8, c = B.chaos;
        let stay = pick(c < 0.3 ? [64, 96, 96, 128] : c < 0.65 ? [48, 64, 64, 96] : [16, 32, 32, 48]); stay = Math.max(16, Math.min(stay, left - (left > 48 ? 32 : 0)));
        B.from = from; B.change = tracks.length > 1 || left < 1e9 ? { at: from + stay, next: -1, way: "", ready: false } : null;
        const T = B.change.at; if (B.auto) choreograph(from + 8, T - 8); at(Math.max(from + 1, T - 28), choose, 0);
    }
    function choreograph(a, b) {                             // tricks at the ends of phrases; with more chaos also anywhere else
        for (let x = Math.max(a, B.from + Math.ceil((B.beat + 1.3 - B.from) / 4) * 4); x + 4 <= b; x += 4) {
            const end = (x - B.from) % 16 == 12, p = end ? 0.22 + 0.62 * B.chaos : 0.02 + 0.30 * B.chaos * B.chaos; if (chance(p)) { const when = x; at(when, function () { if (B.auto && B.beat < when + 0.5) trick(when); }, 1.2); x += 4; }
        }
    }

    // ---------------------------------------------------------------------------------------- the next record
    function choose() {
        if (!B.auto && !B.change.forced) { B.change = null; return; }
        const cur = B.deck[B.live].i, skip = B.history.slice(-Math.max(1, Math.min(tracks.length - 1, Math.floor(tracks.length * 0.6)))), k0 = parseKey(tracks[cur].key), soft = 1.25 * (1 - B.chaos);
        const w = tracks.map(function (t, i) {
            if (t.bad || (tracks.length > 1 && i == cur)) return 0; if (tracks.length > 2 && skip.indexOf(i) >= 0) return 0; const r = Math.log2((t.bpm || 120) / B.tempo), k = parseKey(t.key); if (k) k.root = (k.root + Math.round(-r * 12) + 120) % 12;
            return Math.pow((0.12 + Math.exp(-Math.pow(r / 0.075, 2))) * (0.25 + fit(k0, k)), soft) + 0.004;
        });
        const d = draw(tracks.map(function (t) { return t.title; }), w); if (!w.some(function (x) { return x > 0; })) d.choice = cur; B.change.next = d.choice; B.odds = d.odds; out.odds("NEXT RECORD", d, B.beat); out.load(1 - B.live, d.choice); B.change.loading = true; at(Math.max(B.beat + 5, B.change.at - 18), decide, 0);
    }
    function decide() {                                      // how to get there, and where the needle lands
        const c = B.change; if (!c || c.next < 0) return; const t = tracks[c.next], n = 1 - B.live; if (!out.ready(n)) { c.at += 8; at(B.beat + 4, decide, 0); return; }
        const match = t.grid && tracks[B.deck[B.live].i].grid && Math.abs(t.bpm / B.tempo - 1) < 0.065, x = B.chaos, w = match ? [3.2 * (1 - 0.7 * x), 1.1, 0.6, 0.35 + x * 0.8, 0.8 + x, 0.25 + 0.5 * x, 0.6 + x] : [0, 0.5, 1.8, 1.7, 1.0, 1.3, 0];
        const last = WAYS.indexOf(B.lastWay); if (last >= 0) w[last] *= 0.25; const d = draw(WAYS, w); c.way = c.force || WAYS[d.choice]; if (c.force) d.choice = WAYS.indexOf(c.force); out.odds("HOW", d, B.beat); while (c.at < B.beat + 9) c.at += 8;
        // a blend wants a phrase that is mostly rhythm, everything else wants energy; a splice needs music before the landing point
        const ph = t.phrases, m = Math.max(1, Math.min(ph.length - 2, ph.length)), pw = []; for (let i = 0; i < m; i++) pw.push(Math.pow(c.way == "BLEND" ? 1.15 - ph[i].mid : 0.12 + ph[i].all * ph[i].all, 2.6 * (1 - B.chaos * 0.8)) * (ph[i].low < 0.5 ? (c.way == "BLEND" ? 0.05 : 0.2) : 1)); if (c.way == "SPLICE" && m > 1) pw[0] = 0; c.cue = 32 * draw(pw, pw).choice;
        perform(c, t, n, match);
    }

    // ---------------------------------------------------------------------------------------- joining two records
    function perform(c, t, n, match) {
        const o = B.live, T = c.at, cue = c.cue, X = [0, 1], from = X[o], to = X[n], hop = function () { out.tempo(t.bpm, match ? null : T); B.tempo = t.bpm; }, take = function (beat) { finish(c, t, n, beat); }; B.lastWay = c.way; B.busyUntil = T + 1; c.ready = true; const S = Math.max(B.beat + 0.4, T - 2);
        const put = function (when, cut) { at(when, function () { B.deck[n] = { i: c.next, b0: T - cue }; out.deck(n, t, { on: 1, b0: T - cue, cut: cut, filt: 0, send: 0 }); }, 0.6); };
        if (c.way == "BLEND") {
            const len = B.chaos > 0.6 ? 16 : 32; B.busyUntil = T + len; put(T, 1); at(T, function () { say("way", "BLEND", T, n); out.fade(from, 0.5, T, len * 0.45); }); at(T + len / 2, function () { out.set(o, "cut", 1); out.set(n, "cut", 0); out.impact(T + len / 2, 0.35); hop(); }, 0.03); at(T + len * 0.68, function () { out.fade(0.5, to, T + len * 0.68, len * 0.32); }); at(T + len, function () { take(T); }, -0.1); return;
        }
        if (c.way == "CUT") { put(T - 1, 0); if (chance(0.65)) at(T - 4, function () { out.move(o, "BUILD", T - 4, 4, 0, 0); }); at(T - 8, function () { out.riser(T, 8, 0.42); }); }
        if (c.way == "ECHO") { put(T - 1, 0); at(T - 1.5, function () { out.set(o, "send", 0.95); }, 0.05); at(T + 0.3, function () { out.set(o, "send", 0); }, 0); }
        if (c.way == "BACKSPIN") { put(T - 1, 0); at(T - 2, function () { out.move(o, "BACKSPIN", T - 2, 2, pick([4, 5, 6]), 0); }); }
        if (c.way == "BRAKE") { put(T - 1, 0); const len = pick([2, 4]); at(T - len, function () { out.move(o, "BRAKE", T - len, len, 0, 0); }); }
        if (c.way == "SCRATCH IN") { const len = pick([4, 8, 8]), arg = pattern(); put(T - len - 0.5, 0); at(T - len, function () { out.move(n, "SCRATCH", T - len, len, arg, cue); out.fade(from, 0.5, T - len, 0); out.set(o, "cut", 0.55); }); }
        if (c.way == "SPLICE") { put(T - 9, 0); const cuts = pick([[8, 7, 6, 5, 4, 3, 2, 1], [8, 6, 5, 4, 3.5, 3, 2, 1.5, 1, 0.5], [6, 4, 3, 2, 1.5, 1, 0.75, 0.5, 0.25]]); cuts.forEach(function (b, i) { const a = i & 1; at(T - b, function () { out.fade(a ? to : from, a ? from : to, T - b, 0); }, 0.3); }); }
        at(T, function () { say("way", c.way, T, n); out.fade(c.way == "SCRATCH IN" ? 0.5 : from, to, T, 0); out.impact(T, 0.75); hop(); }, 0.3); at(T, function () { take(T); }, -0.12);
    }
    function finish(c, t, n, startBeat) {
        const o = 1 - n; B.live = n; B.x = n; B.history.push(c.next); if (B.history.length > 200) B.history.shift(); out.set(o, "on", 0); out.set(o, "send", 0); out.set(n, "cut", 0); out.set(n, "filt", 0); B.deck[n] = { i: c.next, b0: startBeat - c.cue }; B.odds = null; out.live(n, t); plan(startBeat, c.cue);
    }

    // ---------------------------------------------------------------------------------------- tricks
    function pattern() { const p = [1, 1, 2, 2, 3, 4, 5, 6, 7]; let v = 0; for (let i = 0; i < 4; i++) v = v * 10 + pick(p); return v; }
    function trick(when, name) {
        const t = tracks[B.deck[B.live].i], d = B.live; if (when < B.busyUntil && !name && B.change && B.change.ready) return; const place = when - B.deck[d].b0;
        if (!name) { const x = B.chaos, w = [0.9 + x, 1.1, 0.8, 0.35 + 0.8 * x, 0.7, 0.9, 0.9, 0.25 + 1.1 * x]; const r = draw(MOVES, w); name = MOVES[r.choice]; out.odds("TRICK", r, B.beat); }
        let len = 4; say("move", name, when, d);
        if (name == "SCRATCH") { const s = t.scratch !== undefined && chance(0.55) ? t.scratch : Math.floor(place / 4) * 4 + pick([0, 0, 1, 3]) - 4; out.move(d, "SCRATCH", when, len, pattern(), Math.max(0, s)); }
        if (name == "ROLL") out.move(d, "ROLL", when, len, pick([1, 0.5, 0.5, 0.25]), 0);
        if (name == "BUILD") { out.move(d, "BUILD", when, len, 0, 0); out.riser(when + 4, 4, 0.3); out.impact(when + 4, 0.5); }
        if (name == "REVERSE") { len = pick([2, 4]); out.move(d, "REVERSE", when, len, 0, 0); }
        if (name == "GATE") { len = pick([4, 8]); out.move(d, "GATE", when, len, pick([4, 4, 3, 6, 8]), 0); }
        if (name == "FILTER") { len = 8; B.sweep = { deck: d, at: when, len: len, depth: chance(0.6) ? -between(0.55, 0.85) : between(0.35, 0.6) }; }
        if (name == "DROP") { out.set(d, "cut", 1); at(when + 4, function () { out.set(d, "cut", 0); out.impact(when + 4, 0.55); }, 0.03); }
        // somewhere else in the record, but with enough music left
        if (name == "JUMP") { const need = (B.change ? Math.max(32, B.change.at - when) : 64) + 40, n = Math.max(1, Math.floor((t.beats - need) / 16)), to = 16 * Math.floor(rnd() * n) + ((place % 16) + 16) % 16; B.deck[d].b0 = when - to; out.jump(d, when - to, when); }
        B.busyUntil = Math.max(B.busyUntil, when + len);
    }

    // ---------------------------------------------------------------------------------------- from outside
    function tick(beat) {
        B.beat = beat; if (!B.on) return; const d = B.deck[B.live], t = d && tracks[d.i];
        if (t && t.beats && beat - d.b0 > t.beats - 1.5 && !(B.change && B.change.ready)) { const back = Math.min(32, Math.floor(t.beats / 32) * 32 - 32 > 0 ? 32 : t.beats), when = d.b0 + t.beats - 0; if (B.mended !== when) { B.mended = when; d.b0 += back; out.jump(B.live, d.b0, Math.max(when, beat + 0.2)); } } let guard = 0; while (items.length && items[0].due <= beat && guard++ < 50) items.shift().f();
        if (B.sweep) { const s = B.sweep, x = (beat - s.at) / s.len; if (x >= 1) { out.set(s.deck, "filt", 0); B.sweep = null; } else if (x >= 0) out.set(s.deck, "filt", s.depth * Math.sin(Math.PI * Math.min(1, x * 1.02))); }
    }
    function throwDice(name) { if (!B.on || !B.deck[B.live]) return; trick(Math.ceil(B.beat + 0.3), name); }
    function next(way, i) {                                  // change records as soon as the music allows it
        if (!B.on || !B.deck[B.live] || (B.change && B.change.ready)) return false; const grid = 8, T = B.from + Math.ceil((B.beat - B.from + 9) / grid) * grid;
        if (B.change && B.change.next >= 0 && i === undefined) { B.change.at = Math.min(B.change.at, T); B.change.force = way; B.change.forced = true; items = items.filter(function (q) { return q.f !== decide; }); at(B.beat + 0.1, decide, 0); return true; }
        items = items.filter(function (q) { return q.f !== choose && q.f !== decide; }); B.change = { at: T, next: -1, way: "", ready: false, force: way, forced: true };
        if (i === undefined) { choose(); items = items.filter(function (q) { return q.f !== decide; }); at(B.beat + 1, decide, 0); } else { B.change.next = i; out.odds("NEXT RECORD", { names: tracks.map(function (t) { return t.title; }), odds: tracks.map(function (t, k) { return k == i ? 1 : 0; }), choice: i }, B.beat); out.load(1 - B.live, i); at(B.beat + 1, decide, 0); } return true;
    }
    function setAuto(v) { B.auto = v; if (v && B.on && B.deck[B.live] && !(B.change && B.change.at > B.beat)) { const T = B.from + Math.ceil((B.beat - B.from + 24) / 8) * 8; B.change = { at: T, next: -1, way: "", ready: false }; at(B.beat + 1, choose, 0); choreograph(B.from + Math.ceil((B.beat - B.from) / 4 + 1) * 4, T - 8); } }

    B.start = start; B.loaded = loaded; B.tick = tick; B.throwDice = throwDice; B.next = next; B.setAuto = setAuto; B.pending = function () { return items.length; };
    return B;
}

exports.create = create; exports.dice = dice; exports.parseKey = parseKey; exports.fit = fit; exports.WAYS = WAYS; exports.MOVES = MOVES;
