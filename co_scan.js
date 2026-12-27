/*
 * co_scan.js  -  reads a record before it is played, a few milliseconds per frame, so the picture never stops:
 *   1. tempo and beat grid, if tracks.json does not know them
 *   2. the map: one row per turn of the record (usually one bar), 1024 places around it, each with bass, middle and treble. The grooves are drawn from it
 *   3. the energy of every eight bars, so that the DJ knows where the music is thin and where it is full (the middle is measured between the beats,
 *      because there a kick drum cannot pretend to be a chord)
 *   4. loudness, and a good place to scratch
 */

const ANGLES = 1024, TURNS = 128;

// tempo from an onset curve (one value every `hop` seconds): autocorrelation, then a comb search for period and phase
function tempo(on, hop) {
    const n = on.length; let mean = 0; for (let i = 0; i < n; i++) mean += on[i]; mean /= n; const x = new Float64Array(n); for (let i = 0; i < n; i++) x[i] = on[i] - mean;
    const lo = Math.floor(60 / 200 / hop), hi = Math.ceil(60 / 62 / hop), ac = new Float64Array(4 * hi + 4); let r0 = 1e-9; for (let i = 0; i < n; i++) r0 += x[i] * x[i];
    for (let l = lo; l < ac.length; l++) { let s = 0; for (let i = l; i < n; i++) s += x[i] * x[i - l]; ac[l] = s / r0; }
    const at = function (l) { const i = Math.floor(l), f = l - i; return i + 1 < ac.length ? ac[i] * (1 - f) + ac[i + 1] * f : 0; }; let best = 0, period = 0;
    for (let l = lo; l <= hi; l += 0.05) { const bpm = 60 / (l * hop), w = Math.exp(-0.5 * Math.pow(Math.log2(bpm / 122) / 0.6, 2)), s = (at(l) + 0.6 * at(2 * l) + 0.3 * at(3 * l) + 0.4 * at(4 * l)) * w; if (s > best) { best = s; period = l; } }
    if (best < 0.07) return null;                            // no steady beat
    let top = -1, bp = period, bf = 0; const val = function (t) { const i = Math.floor(t), f = t - i; return i >= 0 && i + 1 < n ? on[i] * (1 - f) + on[i + 1] * f : 0; };
    for (let d = -0.6; d <= 0.6; d += 0.01) { const p = period + d; for (let f = 0; f < p; f += 0.5) { let s = 0, c = 0; for (let t = f; t < n - 1; t += p) { s += val(t); c++; } s /= c; if (s > top) { top = s; bp = p; bf = f; } } }
    let bpm = 60 / (bp * hop); if (Math.abs(bpm - Math.round(bpm)) < 0.12) bpm = Math.round(bpm); return { bpm: bpm, phase: bf * hop };
}

// generator: every `yield` hands control back to the player. map = Float32Array for the texture (planes alpha, red, green, blue)
function* scan(buf, t, map) {
    const n = buf.framecount(), sr = t.sr, get = function (at, count) { const v = buf.peek(1, at, count); return v && v.length !== undefined ? v : [v]; };
    if (!(t.bpm > 0)) {
        const hop = Math.round(sr / 100), span = Math.min(n, Math.floor(75 * sr)), start = Math.max(0, Math.floor((n - span) * 0.4)), N = Math.floor(span / hop) - 1, on = new Float64Array(Math.max(0, N)); let lp = 0, last = 0, pl = 0, ph = 0;
        for (let h = 0; h < N; h++) {
            const v = get(start + h * hop, hop); let el = 0, eh = 0; for (let i = 0; i < v.length; i++) { const a = v[i]; lp += 0.02 * (a - lp); el += lp * lp; const d = a - last; last = a; eh += d * d; }
            const cl = Math.log(1 + 400 * el / hop), ch = Math.log(1 + 400 * eh / hop); on[h] = Math.max(0, cl - pl) + 0.7 * Math.max(0, ch - ph); pl = cl; ph = ch; if (h % 60 == 59) yield 0.2 * h / N;
        }
        const r = N > 800 ? tempo(on, hop / sr) : null; if (r) { t.bpm = r.bpm; const t0 = start / sr + r.phase, p = 60 / r.bpm; t.offset = t0 - Math.floor(t0 / p) * p; t.grid = true; t.guessed = true; } else { t.bpm = 120; t.offset = 0; t.grid = false; }
        yield 0.2;
    } else t.grid = true;
    const spb = 60 / t.bpm * sr, beats = Math.max(4, Math.floor((n - t.offset * sr) / spb)), E = [new Float32Array(beats), new Float32Array(beats), new Float32Array(beats)], hit = new Float32Array(beats);
    let per = 4; while (beats / per > TURNS) per *= 2; t.perTurn = per; t.turns = Math.min(TURNS, Math.ceil(beats / per));      // very long recordings: one turn = more than one bar
    map.fill(0); const cell = spb * per / ANGLES, cells = t.turns * ANGLES, seen = new Float32Array(3); let lo = 0, lo2 = 0, md = 0, sum = 0, cnt = 0, p0 = Math.max(0, Math.floor(t.offset * sr)), prevHigh = 0;
    for (let c = 0; c < cells; c += 32) {                    // 32 places at a time
        const from = Math.floor(t.offset * sr + c * cell), to = Math.min(n, Math.floor(t.offset * sr + (c + 32) * cell)); if (from >= n) break; const v = get(from, to - from); let i = 0;
        for (let k = 0; k < 32; k++) {
            const end = Math.min(v.length, Math.floor((k + 1) * cell)); let a = 0, b = 0, h = 0, ea = 0, eb = 0, eh = 0, m = 0;
            for (; i < end; i++) { const x = v[i]; lo += 0.018 * (x - lo); lo2 += 0.018 * (lo - lo2); md += 0.30 * (x - md); const l = lo2 < 0 ? -lo2 : lo2, q = md - lo2, w = x - md, q1 = q < 0 ? -q : q, w1 = w < 0 ? -w : w; if (l > a) a = l; if (q1 > b) b = q1; if (w1 > h) h = w1; ea += l * l; eb += q * q; eh += w * w; m++; }
            const o = (c + k) * 4; map[o] = 1; map[o + 1] = a; map[o + 2] = b; map[o + 3] = h; if (a > seen[0]) seen[0] = a; if (b > seen[1]) seen[1] = b; if (h > seen[2]) seen[2] = h;
            const bx = (c + k) * per / ANGLES, bt = Math.floor(bx); if (bt < beats) { E[0][bt] += ea; if (bx - bt > 0.4) E[1][bt] += eb; E[2][bt] += eh; const jump = b * 0.7 + h - prevHigh; if (jump > hit[bt]) hit[bt] = jump; prevHigh = b * 0.7 + h; } sum += ea + eb + eh; cnt += m;
        }
        if (c % 1024 == 992) { t.scanned = (c + 32) / cells; yield 0.2 + 0.75 * t.scanned; }
    }
    // scale the three bands so that every record uses the whole range
    for (let k = 0; k < 3; k++) { const s = []; for (let i = 0; i < cells; i += 37) s.push(map[i * 4 + 1 + k]); s.sort(function (x, y) { return x - y; }); const m = s[Math.floor(s.length * 0.985)] || 1e-6; for (let i = 0; i < cells; i++) { const o = i * 4 + 1 + k, v = map[o] / m; map[o] = v > 1 ? 1 : v; } yield 0.96 + 0.01 * k; }
    // energy of every eight bars; if the grid was guessed, find out which beat is the first of a bar
    if (t.guessed && beats > 64) { let bs = 0, bk = 0; for (let k = 0; k < 4; k++) { let s = 0; for (let b = k; b < beats; b += 4) s += E[0][b] + (b > 0 ? Math.max(0, E[1][b] - E[1][b - 1]) * 0.6 : 0); if (s > bs * 1.04) { bs = s; bk = k; } } if (bk) { t.offset += bk * 60 / t.bpm; t.guessed = false; yield* scan(buf, t, map); return; } }
    const P = []; for (let b = 0; b + 16 <= beats; b += 32) { const q = [0, 0, 0]; let c = 0; for (let i = b; i < Math.min(b + 32, beats); i++, c++) for (let k = 0; k < 3; k++) q[k] += E[k][i]; P.push(q.map(function (x) { return Math.sqrt(x / c / spb); })); } if (!P.length) P.push([1, 1, 1]);
    const mx = [0, 1, 2].map(function (k) { return Math.max.apply(null, P.map(function (q) { return q[k]; })) || 1; }); t.phrases = P.map(function (q) { const a = q[0] / mx[0], b = q[1] / mx[1], c = q[2] / mx[2]; return { low: a, mid: b, high: c, all: 0.4 * a + 0.35 * b + 0.25 * c }; });
    if (t.scratch === undefined) { let b0 = 0, v0 = 0; for (let b = 0; b < beats; b++) if (hit[b] > v0) { v0 = hit[b]; b0 = b; } t.scratch = b0; }
    let loud = 0; P.forEach(function (q) { loud = Math.max(loud, Math.sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2])); }); t.gain = Math.min(2.5, 0.235 / Math.max(loud, 0.02)); t.beats = beats; t.spb = spb; t.scanned = 1;
}

exports.ANGLES = ANGLES; exports.TURNS = TURNS; exports.scan = scan; exports.tempo = tempo;
