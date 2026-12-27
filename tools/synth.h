// synth.h  -  a small studio in one header: oscillators, filters, drums, effects, mastering. No samples, no libraries.
// Taken from the renderer of QUASAR (the sister project) and extended for the crate of COLLIDER.
// Everything runs at 2x oversampling and is decimated before the limiter.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

using std::max;
using std::min;
using std::string;
using std::vector;
typedef double D;

static const int OS = 2;
static const D FS = 44100.0;
static const D SR = FS * OS;
static const D PI = M_PI, TP = 2 * M_PI;

static D clampd(D x, D a, D b) { return x < a ? a : (x > b ? b : x); }
static D mtof(D m) { return 440.0 * pow(2.0, (m - 69.0) / 12.0); }
static D db(D x) { return pow(10.0, x / 20.0); }
static D smooth(D x) { x = clampd(x, 0, 1); return x * x * (3 - 2 * x); }
static D lerp(D a, D b, D x) { return a + (b - a) * x; }

struct Rng {
    uint64_t s;
    explicit Rng(uint64_t x) : s(x) {}
    D u() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return (s >> 11) * (1.0 / 9007199254740992.0); }
    D b() { return 2 * u() - 1; }
};
static Rng rng(20261224);

struct Bus {
    vector<float> L, R;
    void init(size_t n) { L.assign(n, 0); R.assign(n, 0); }
    long n() const { return (long)L.size(); }
    inline void add(long i, D l, D r) { if (i >= 0 && i < (long)L.size()) { L[i] += (float)l; R[i] += (float)r; } }
};

// ---------------------------------------------------------------- building blocks
struct Svf {                                     // state-variable filter (trapezoidal)
    D a1 = 0, a2 = 0, a3 = 0, k = 1, s1 = 0, s2 = 0, lp = 0, bp = 0, hp = 0;
    void set(D f, D q) {
        D g = tan(PI * clampd(f, 5, SR * 0.45) / SR);
        k = 1 / q; a1 = 1 / (1 + g * (g + k)); a2 = g * a1; a3 = g * a2;
    }
    void run(D v) {
        D v3 = v - s2, v1 = a1 * s1 + a2 * v3, v2 = s2 + a2 * s1 + a3 * v3;
        s1 = 2 * v1 - s1; s2 = 2 * v2 - s2; lp = v2; bp = v1; hp = v - k * v1 - v2;
    }
};
struct One {                                     // one-pole low-pass
    D z = 0, c = 0;
    void set(D f) { c = 1 - exp(-TP * f / SR); }
    D lp(D x) { z += c * (x - z); return z; }
};
static inline D blep(D t, D dt) {
    if (t < dt) { t /= dt; return t + t - t * t - 1; }
    if (t > 1 - dt) { t = (t - 1) / dt; return t * t + t + t + 1; }
    return 0;
}
struct Osc {
    D ph = 0;
    D saw(D dt) { ph += dt; if (ph >= 1) ph -= 1; return 2 * ph - 1 - blep(ph, dt); }
    D sqr(D dt, D pw = 0.5) {
        ph += dt; if (ph >= 1) ph -= 1;
        D v = ph < pw ? 1 : -1; v += blep(ph, dt);
        D p2 = ph + (1 - pw); if (p2 >= 1) p2 -= 1;
        return v - blep(p2, dt);
    }
};
struct Adsr {
    D a, d, s, r;
    D body(D x) const { return x < a ? x / a : s + (1 - s) * exp(-(x - a) * 3.0 / d); }
    D at(D t, D g) const { return t < g ? body(t) : body(g) * exp(-(t - g) * 4.0 / r); }
};

// ---------------------------------------------------------------- general subtractive voice
struct Patch {
    int nosc = 2;                                // number of saws
    D det = 0.08;                                // detune spread, semitones
    D sq = 0;                                    // square mix
    D sub = 0;                                   // sine one octave below
    D sine = 0;                                  // sine at pitch
    Adsr amp{0.005, 0.25, 0.6, 0.1};
    Adsr fil{0.005, 0.25, 0.2, 0.1};
    D fc = 500, oct = 3, q = 0.8;                // cutoff and envelope amount in octaves
    int poles = 4;
    D drive = 0;
    D width = 0.5;
    D vib = 0, vibRate = 5.3, vibDelay = 0.35;
    D glide = 0;
    D hp = 0;
    D bend = 0, bendT = 0.05;                    // start-of-note pitch bend, semitones
};

static void voice(Bus& b, D t, D gate, D midi, D vel, const Patch& p, D pan = 0, D from = -1, D cutMul = 1) {
    long i0 = lround(t * SR), n = lround((gate + p.amp.r * 1.6) * SR);
    vector<Osc> o(p.nosc); vector<D> dt(p.nosc), gl(p.nosc), gr(p.nosc);
    for (int k = 0; k < p.nosc; k++) {
        D x = p.nosc > 1 ? 2.0 * k / (p.nosc - 1) - 1 : 0;
        o[k].ph = rng.u();
        dt[k] = pow(2.0, x * p.det / 12.0 * (1 + 0.15 * rng.b()));
        D w = clampd(pan + p.width * ((k & 1) ? x : -x), -1, 1);
        gl[k] = cos((w + 1) * PI / 4); gr[k] = sin((w + 1) * PI / 4);
    }
    Osc sq; sq.ph = rng.u();
    D ps = 0, pn = 0, pv = rng.u(), norm = 1.0 / sqrt((D)p.nosc);
    D cl = cos((pan + 1) * PI / 4), cr = sin((pan + 1) * PI / 4);
    Svf fl[2], fr[2], hl, hr;
    if (p.hp > 0) { hl.set(p.hp, 0.7); hr.set(p.hp, 0.7); }
    D f0 = mtof(midi), fs = from >= 0 ? mtof(from) : f0, inc = f0 / SR;
    for (long i = 0; i < n; i++) {
        D tt = i / SR;
        if ((i & 15) == 0) {
            D f = f0;
            if (p.glide > 0 && from >= 0) f = f0 * pow(fs / f0, exp(-tt / p.glide));
            if (p.bend != 0) f *= pow(2.0, p.bend / 12.0 * exp(-tt / p.bendT));
            if (p.vib > 0) {
                pv += 16 * p.vibRate / SR;
                f *= pow(2.0, p.vib / 12.0 * smooth((tt - p.vibDelay) / 0.4) * sin(TP * pv));
            }
            inc = f / SR;
            D fc = p.fc * cutMul * pow(2.0, p.oct * p.fil.at(tt, gate) * (0.5 + 0.5 * vel));
            fl[0].set(fc, p.q); fr[0].set(fc, p.q);
            if (p.poles > 2) { fl[1].set(fc, 0.62); fr[1].set(fc, 0.62); }
        }
        D l = 0, r = 0;
        for (int k = 0; k < p.nosc; k++) { D s = o[k].saw(inc * dt[k]); l += s * gl[k]; r += s * gr[k]; }
        l *= norm; r *= norm;
        if (p.sq > 0) { D s = p.sq * sq.sqr(inc); l += s * cl; r += s * cr; }
        if (p.sub > 0) { ps += inc * 0.5; if (ps >= 1) ps -= 1; D s = p.sub * sin(TP * ps); l += s * cl; r += s * cr; }
        if (p.sine > 0) { pn += inc; if (pn >= 1) pn -= 1; D s = p.sine * sin(TP * pn); l += s * cl; r += s * cr; }
        fl[0].run(l); l = fl[0].lp; fr[0].run(r); r = fr[0].lp;
        if (p.poles > 2) { fl[1].run(l); l = fl[1].lp; fr[1].run(r); r = fr[1].lp; }
        if (p.hp > 0) { hl.run(l); l = hl.hp; hr.run(r); r = hr.hp; }
        if (p.drive > 0) { D g = 1 + p.drive; l = tanh(l * g) / tanh(g); r = tanh(r * g) / tanh(g); }
        D a = p.amp.at(tt, gate) * vel;
        b.add(i0 + i, l * a, r * a);
    }
}
static void chord(Bus& b, D t, D gate, const vector<int>& notes, D vel, const Patch& p, D cutMul = 1) {
    D g = vel / sqrt((D)notes.size());
    for (size_t k = 0; k < notes.size(); k++) voice(b, t, gate, notes[k], g, p, 0.25 * ((k & 1) ? 1 : -1), -1, cutMul);
}

// two-operator FM (bells, electric piano)
static void fm(Bus& b, D t, D dur, D midi, D vel, D ratio, D index, D decay, D idecay, D pan) {
    long i0 = lround(t * SR), n = lround(dur * SR);
    D f = mtof(midi), pc = 0, pm = 0, l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4);
    for (long i = 0; i < n; i++) {
        D tt = i / SR, e = min(1.0, tt / 0.002) * exp(-tt / decay) * min(1.0, (dur - tt) / 0.02);
        pm += f * ratio / SR; pc += f / SR;
        D s = sin(TP * pc + index * exp(-tt / idecay) * sin(TP * pm)) * e * vel;
        b.add(i0 + i, s * l, s * r);
    }
}

// ---------------------------------------------------------------- drums
struct Kick { D f0 = 165, f1 = 47, tp = 0.028, ta = 0.24, hold = 0.03, click = 0.25, drive = 1.2; };
static void kick(Bus& b, D t, D vel, const Kick& k) {
    long i0 = lround(t * SR), n = lround((k.hold + k.ta * 5) * SR);
    D ph = 0; Svf h; h.set(3500, 0.7);
    for (long i = 0; i < n; i++) {
        D tt = i / SR, f = k.f1 + (k.f0 - k.f1) * exp(-tt / k.tp) + 900 * exp(-tt / 0.0025);
        ph += f / SR;
        D a = tt < k.hold ? 1 : exp(-(tt - k.hold) / k.ta);
        D s = sin(TP * ph) * a; s = tanh(s * (1 + k.drive)) / tanh(1 + k.drive);
        h.run(rng.b()); s += k.click * h.hp * exp(-tt / 0.004);
        s *= vel * min(1.0, tt / 0.0004);
        b.add(i0 + i, s, s);
    }
}
static void snare(Bus& b, D t, D vel, D tone, D noise, D dn, D bright) {
    long i0 = lround(t * SR), n = lround(dn * 6 * SR);
    D p1 = 0, p2 = 0; Svf hl, hr, bl, br; hl.set(1100, 0.7); hr.set(1100, 0.7); bl.set(bright, 0.7); br.set(bright, 0.7);
    for (long i = 0; i < n; i++) {
        D tt = i / SR; p1 += (188 + 110 * exp(-tt / 0.012)) / SR; p2 += (331 + 90 * exp(-tt / 0.01)) / SR;
        D body = (sin(TP * p1) + 0.55 * sin(TP * p2)) * exp(-tt / 0.075) * tone;
        hl.run(rng.b()); hr.run(rng.b()); bl.run(hl.hp); br.run(hr.hp);
        D e = (0.75 * exp(-tt / dn) + 0.6 * exp(-tt / 0.012)) * noise, m = 0.5 * (bl.lp + br.lp);
        D l = body + (0.65 * m + 0.5 * bl.lp) * e, r = body + (0.65 * m + 0.5 * br.lp) * e;
        D a = vel * min(1.0, tt / 0.0003);
        b.add(i0 + i, tanh(1.4 * l) * a * 0.8, tanh(1.4 * r) * a * 0.8);
    }
}
static void hat(Bus& b, D t, D vel, D dec, D pan, D hpf = 7600) {
    static const D fr[6] = {205.3, 304.4, 369.6, 522.7, 540.0, 800.0};
    long i0 = lround(t * SR), n = lround(dec * 6 * SR);
    Osc o[6]; for (auto& x : o) x.ph = rng.u();
    Svf h1, h2; h1.set(hpf, 0.8); h2.set(hpf, 0.7);
    D tune = 1.72 * (1 + 0.01 * rng.b()), l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4);
    for (long i = 0; i < n; i++) {
        D tt = i / SR, s = 0; for (int k = 0; k < 6; k++) s += o[k].sqr(fr[k] * tune / SR);
        s = s / 6 * 0.9 + 0.55 * rng.b(); h1.run(s); h2.run(h1.hp);
        s = h2.hp * vel * exp(-tt / dec) * min(1.0, tt / 0.0004);
        b.add(i0 + i, s * l, s * r);
    }
}
static void crash(Bus& b, D t, D vel, D dec, bool rev = false) {
    long i0 = lround(t * SR), n = lround(dec * (rev ? 3.2 : 5) * SR);
    Svf a, c, e, f; a.set(3200, 0.6); c.set(3200, 0.6); e.set(11500, 0.6); f.set(11500, 0.6);
    Osc o[6]; static const D fr[6] = {411, 587, 743, 1012, 1187, 1613}; for (auto& x : o) x.ph = rng.u();
    for (long i = 0; i < n; i++) {
        D tt = i / SR, m = 0; for (int k = 0; k < 6; k++) m += o[k].sqr(fr[k] * 2.1 / SR);
        a.run(rng.b() + m * 0.07); c.run(rng.b() + m * 0.07); e.run(a.hp); f.run(c.hp);
        D env = rev ? pow((D)i / n, 3.0) * min(1.0, (n - i) / (0.004 * SR)) : exp(-tt / dec) * min(1.0, tt / 0.001);
        b.add(rev ? i0 - n + i : i0 + i, e.lp * env * vel, f.lp * env * vel);
    }
}
static void tom(Bus& b, D t, D vel, D f, D pan) {
    long i0 = lround(t * SR), n = lround(0.7 * SR); D ph = 0, l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4);
    for (long i = 0; i < n; i++) {
        D tt = i / SR; ph += f * (1 + 0.9 * exp(-tt / 0.035)) / SR;
        D s = tanh(1.6 * (sin(TP * ph) * exp(-tt / 0.16) + 0.1 * rng.b() * exp(-tt / 0.02))) * vel;
        b.add(i0 + i, s * l, s * r);
    }
}

// ---------------------------------------------------------------- effects sounds
static void riser(Bus& b, D t, D dur, D vel, D f0, D f1, D tone = 0) {      // filtered noise that opens up
    long i0 = lround(t * SR), n = lround(dur * SR); Svf a, c; Osc o1, o2;
    for (long i = 0; i < n; i++) {
        D x = (D)i / n;
        if ((i & 31) == 0) { D f = f0 * pow(f1 / f0, x); a.set(f, 1.6); c.set(f * 1.06, 1.6); }
        a.run(rng.b()); c.run(rng.b());
        D e = pow(x, 1.8) * vel * min(1.0, (n - i) / (0.01 * SR)), f = 110 * pow(2.0, 3 * x) / SR;
        D s = tone > 0 ? tone * (o1.saw(f) + o2.saw(f * 1.012)) * 0.3 : 0;
        b.add(i0 + i, (a.bp + s) * e, (c.bp - s * 0.6) * e);
    }
}
static void boom(Bus& b, D t, D vel, D f0, D f1, D dec) {                     // sub impact
    long i0 = lround(t * SR), n = lround(dec * 5 * SR); D ph = 0; One lp; lp.set(900);
    for (long i = 0; i < n; i++) {
        D tt = i / SR; ph += (f1 + (f0 - f1) * exp(-tt / 0.22)) / SR;
        D s = tanh(1.5 * sin(TP * ph)) * exp(-tt / dec) + 1.4 * lp.lp(rng.b()) * exp(-tt / 0.18);
        s *= vel * min(1.0, tt / 0.002); b.add(i0 + i, s, s);
    }
}
static void ping(Bus& b, D t, D f, D vel, D pan) {                            // radar ping
    long i0 = lround(t * SR), n = lround(1.2 * SR); D ph = 0, l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4);
    for (long i = 0; i < n; i++) {
        D tt = i / SR; ph += f * (1 - 0.02 * tt) / SR;
        D s = (sin(TP * ph) + 0.25 * sin(TP * 2.756 * ph) * exp(-tt / 0.05)) * exp(-tt / 0.16) * min(1.0, tt / 0.003) * vel;
        b.add(i0 + i, s * l, s * r);
    }
}
static void zap(Bus& b, D t, D vel, D f0, D f1, D dur, D pan) {               // laser
    long i0 = lround(t * SR), n = lround(dur * SR); D ph = 0, l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4);
    for (long i = 0; i < n; i++) {
        D x = (D)i / n; ph += f1 * pow(f0 / f1, exp(-x * 5)) / SR;
        D s = tanh(2 * sin(TP * ph + 1.5 * sin(TP * ph * 0.5))) * exp(-x * 4) * vel; b.add(i0 + i, s * l, s * r);
    }
}
static void wind(Bus& b, D t, D dur, D vel, D lo, D hi) {                     // slow random band-pass noise
    long i0 = lround(t * SR), n = lround(dur * SR); Svf a, c; D m1 = 0.4, m2 = 0.6, t1 = 0.5, t2 = 0.5;
    for (long i = 0; i < n; i++) {
        if (i % 40000 == 0) { t1 = rng.u(); t2 = rng.u(); }
        m1 += (t1 - m1) * 0.00003; m2 += (t2 - m2) * 0.00003;
        if ((i & 63) == 0) { a.set(lo * pow(hi / lo, m1), 2.2); c.set(lo * pow(hi / lo, m2), 2.2); }
        a.run(rng.b()); c.run(rng.b());
        D e = vel * smooth(i / (2.5 * SR)) * smooth((n - i) / (3.0 * SR));
        b.add(i0 + i, a.bp * e * (0.5 + m2), c.bp * e * (0.5 + m1));
    }
}

// ---------------------------------------------------------------- bus effects
static void duck(Bus& b, const vector<D>& k, D depth, D hold, D rel) {         // side-chain from the kick times
    vector<float> g(b.n(), 1.f);
    for (D t : k) {
        long i0 = lround((t - 0.004) * SR), n = lround((hold + rel + 0.004) * SR);
        for (long i = 0; i < n; i++) {
            long j = i0 + i; if (j < 0 || j >= b.n()) continue;
            D tt = i / SR, v = tt < 0.004 ? 1 - depth * tt / 0.004 : 1 - depth * (1 - smooth((tt - 0.004 - hold) / rel));
            g[j] = min(g[j], (float)v);
        }
    }
    for (long i = 0; i < b.n(); i++) { b.L[i] *= g[i]; b.R[i] *= g[i]; }
}
static void pingpong(const Bus& in, Bus& out, D time, D fb, D lpf, D hpf, D gain) {
    long d = lround(time * SR); vector<float> l(d, 0), r(d, 0); long p = 0;
    One a, c, e, f; a.set(lpf); c.set(lpf); e.set(hpf); f.set(hpf);
    for (long i = 0; i < in.n(); i++) {
        D yl = l[p], yr = r[p]; D m = 0.5 * (in.L[i] + in.R[i]);
        D fl = a.lp(yl); fl -= e.lp(fl); D fr = c.lp(yr); fr -= f.lp(fr);
        l[p] = (float)(m + fb * fr); r[p] = (float)(fb * fl + 0.0 * m);
        if (++p >= d) p = 0;
        out.add(i, gain * (yl + 0.15 * yr), gain * (yr + 0.15 * yl));
    }
}
struct Reverb {                                                                // 16-line feedback delay network
    D size = 1, rt = 3, damp = 5200, pre = 0.02, low = 140;
    void run(const Bus& in, Bus& out, D gain, D gate = 0, const vector<D>* gt = nullptr) const {
        static const D ms[16] = {29.7, 33.1, 37.9, 41.3, 44.9, 49.1, 53.3, 58.7, 62.3, 67.1, 71.9, 76.1, 81.7, 86.3, 91.9, 97.3};
        const int N = 16; vector<vector<float>> d(N); long len[N], w = 0; D g[N], z[N] = {0}, h[N] = {0}, lfo[N];
        for (int k = 0; k < N; k++) {
            len[k] = lround(ms[k] * size * 0.001 * SR); d[k].assign(len[k] + 400, 0);
            g[k] = pow(10.0, -3.0 * ms[k] * size * 0.001 / rt); lfo[k] = k * 0.37;
        }
        long pd = max(1L, lround(pre * SR)); vector<float> pl(pd, 0), pr(pd, 0); long pp = 0;
        vector<float> ap[2][4]; static const D am[4] = {4.77, 3.59, 12.73, 9.31}; long ai[2][4] = {{0}};
        for (int c = 0; c < 2; c++) for (int k = 0; k < 4; k++) ap[c][k].assign(lround(am[k] * (c ? 1.07 : 1) * 0.001 * SR), 0);
        D cd = 1 - exp(-TP * damp / SR), cl = 1 - exp(-TP * low / SR), s = 1 / sqrt((D)N); size_t gi = 0; D last = -9;
        for (long i = 0; i < in.n(); i++) {
            D x[2] = {pl[pp], pr[pp]}; pl[pp] = in.L[i]; pr[pp] = in.R[i]; if (++pp >= pd) pp = 0;
            for (int c = 0; c < 2; c++) for (int k = 0; k < 4; k++) {
                auto& v = ap[c][k]; long& q = ai[c][k]; D y = v[q], u = x[c] + 0.62 * y; v[q] = (float)u; x[c] = y - 0.62 * u; if (++q >= (long)v.size()) q = 0;
            }
            D r[N];
            for (int k = 0; k < N; k++) {
                if ((i & 31) == 0) lfo[k] += 32 * (0.31 + 0.043 * k) / SR;
                long L = (long)d[k].size(); D off = len[k] + (k & 1 ? 26 * sin(TP * lfo[k]) : 0), rp = w - off;
                long ri = (long)floor(rp); D fr = rp - ri; ri = ((ri % L) + L) % L; long r2 = ri + 1 < L ? ri + 1 : 0;
                D y = d[k][ri] + fr * (d[k][r2] - d[k][ri]);
                z[k] += cd * (y - z[k]); h[k] += cl * (z[k] - h[k]); r[k] = (z[k] - h[k]) * g[k];
            }
            for (int st = 1; st < N; st <<= 1) for (int a = 0; a < N; a += st << 1) for (int e = a; e < a + st; e++) { D u = r[e], v = r[e + st]; r[e] = u + v; r[e + st] = u - v; }
            for (int k = 0; k < N; k++) { long L = (long)d[k].size(); d[k][w % L] = (float)(r[k] * s + 0.35 * x[k & 1] * ((k >> 1) & 1 ? -1 : 1)); }
            D l = 0, rr = 0; for (int k = 0; k < N; k += 2) { l += z[k] * (k & 2 ? -1 : 1); rr += z[k + 1] * (k & 2 ? -1 : 1); }
            w++;
            D gg = gain;
            if (gate > 0 && gt) {                                              // gated: only for a moment after each hit
                D t = i / SR; while (gi < gt->size() && (*gt)[gi] <= t) last = (*gt)[gi++];
                D e = t - last; gg *= e < gate ? 1 : max(0.0, 1 - (e - gate) / 0.05);
            }
            out.add(i, l * gg, rr * gg);
        }
    }
};
static void mixInto(Bus& dst, const Bus& src, D g) { for (long i = 0; i < min(dst.n(), src.n()); i++) { dst.L[i] += (float)(src.L[i] * g); dst.R[i] += (float)(src.R[i] * g); } }
static void automate(Bus& b, D bar, const vector<std::pair<D, D>>& pts) {       // mix level in dB, {bar, dB}, linear between points
    size_t k = 0; for (long i = 0; i < b.n(); i++) { D x = i / SR / bar; while (k + 1 < pts.size() && pts[k + 1].first <= x) k++; D v = pts[k].second; if (k + 1 < pts.size()) v = lerp(v, pts[k + 1].second, clampd((x - pts[k].first) / (pts[k + 1].first - pts[k].first), 0, 1)); float g = (float)db(v); b.L[i] *= g; b.R[i] *= g; }
}
static void report(const char* name, const Bus& b) {
    D s = 0, pk = 0; long act = 0; for (long i = 0; i < b.n(); i++) { D e = b.L[i] * b.L[i] + b.R[i] * b.R[i]; pk = max(pk, (D)max(fabsf(b.L[i]), fabsf(b.R[i]))); if (e > 1e-7) { s += e; act++; } }
    printf("    %-8s peak %6.1f dB   rms %6.1f dB\n", name, 20 * log10(pk + 1e-9), 10 * log10(s / max(1L, 2 * act) + 1e-12));
}

// ---------------------------------------------------------------- mastering and file output
static void writeWav(const string& path, const vector<D>& L, const vector<D>& R) {
    FILE* f = fopen(path.c_str(), "wb"); if (!f) { printf("cannot write %s\n", path.c_str()); exit(1); }
    uint32_t n = (uint32_t)L.size(), data = n * 6, sr = (uint32_t)FS; auto u32 = [&](uint32_t v) { fwrite(&v, 4, 1, f); }; auto u16 = [&](uint16_t v) { fwrite(&v, 2, 1, f); };
    fwrite("RIFF", 1, 4, f); u32(36 + data); fwrite("WAVEfmt ", 1, 8, f); u32(16); u16(1); u16(2); u32(sr); u32(sr * 6); u16(6); u16(24); fwrite("data", 1, 4, f); u32(data);
    for (uint32_t i = 0; i < n; i++) for (int c = 0; c < 2; c++) {
        D x = (c ? R[i] : L[i]) * 8388607.0 + (rng.u() - rng.u()); int32_t v = (int32_t)lround(clampd(x, -8388607, 8388607)); uint8_t q[3] = {(uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16)}; fwrite(q, 1, 3, f);
    }
    fclose(f);
}
struct Eq { D f, g, q; int type; };                                            // type 0 low shelf, 1 bell, 2 high shelf
static void eq(Bus& b, const Eq& e) {
    D A = pow(10, e.g / 40), w = TP * e.f / SR, cs = cos(w), al = sin(w) / (2 * e.q), b0, b1, b2, a0, a1, a2, sa = 2 * sqrt(A) * al;
    if (e.type == 1) { b0 = 1 + al * A; b1 = -2 * cs; b2 = 1 - al * A; a0 = 1 + al / A; a1 = -2 * cs; a2 = 1 - al / A; }
    else { D s = e.type == 0 ? 1 : -1; b0 = A * ((A + 1) - s * (A - 1) * cs + sa); b1 = s * 2 * A * ((A - 1) - s * (A + 1) * cs); b2 = A * ((A + 1) - s * (A - 1) * cs - sa); a0 = (A + 1) + s * (A - 1) * cs + sa; a1 = -s * 2 * ((A - 1) + s * (A + 1) * cs); a2 = (A + 1) + s * (A - 1) * cs - sa; }
    for (auto* v : {&b.L, &b.R}) { D x1 = 0, x2 = 0, y1 = 0, y2 = 0; for (auto& s : *v) { D x = s, y = (b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2) / a0; x2 = x1; x1 = x; y2 = y1; y1 = y; s = (float)y; } }
}
static void master(Bus& m, const string& path, D drive, const vector<Eq>& eqs, D fadeIn, D fadeOut) {
    for (auto& e : eqs) eq(m, e);
    Svf h1, h2, xo; h1.set(27, 0.7); h2.set(27, 0.7); xo.set(120, 0.6); D env = 0;   // sub-sonic cut, mono bass, glue compressor
    D g = db(drive), at = 1 - exp(-1 / (0.012 * SR)), re = 1 - exp(-1 / (0.16 * SR));
    for (long i = 0; i < m.n(); i++) {
        h1.run(m.L[i] * g); h2.run(m.R[i] * g); D l = h1.hp, r = h2.hp, mid = 0.5 * (l + r), sd = 0.5 * (l - r);
        xo.run(sd); sd = xo.hp; D p = mid * mid + sd * sd; env += (p > env ? at : re) * (p - env);
        D lv = 10 * log10(env + 1e-12), over = lv + 15, gr = over > 0 ? -over * 0.42 : 0, k = db(gr + 1.5);
        l = (mid + sd) * k; r = (mid - sd) * k;
        auto clip = [](D x) { D a = fabs(x); return a < 0.7 ? x : (x > 0 ? 1 : -1) * (0.7 + 0.3 * tanh((a - 0.7) / 0.3)); };
        m.L[i] = (float)clip(l); m.R[i] = (float)clip(r);
    }
    const int T = 95; vector<D> h(T); D sum = 0;                                 // decimation filter (Blackman-windowed sinc)
    for (int k = 0; k < T; k++) { D x = k - (T - 1) / 2.0, w = 0.42 - 0.5 * cos(TP * k / (T - 1)) + 0.08 * cos(2 * TP * k / (T - 1)), fc = 0.465 / OS; h[k] = (x == 0 ? 2 * fc : sin(TP * fc * x) / (PI * x)) * w; sum += h[k]; }
    for (auto& v : h) v /= sum;
    long n = m.n() / OS; vector<D> L(n), R(n);
    for (long i = 0; i < n; i++) { D a = 0, c = 0; for (int k = 0; k < T; k++) { long j = i * OS + k - T / 2; if (j >= 0 && j < m.n()) { a += h[k] * m.L[j]; c += h[k] * m.R[j]; } } L[i] = a; R[i] = c; }
    const D ceil = db(-1.2); long la = lround(0.003 * FS); vector<D> gain(n, 1), mn(n, 1);   // look-ahead limiter
    for (long i = 0; i < n; i++) { D p = max(fabs(L[i]), fabs(R[i])); gain[i] = p > ceil ? ceil / p : 1; }
    for (long i = 0; i < n; i++) { D v = 1; for (long j = i; j < min(n, i + la); j++) v = min(v, gain[j]); mn[i] = v; }
    D z = 1, rel = 1 - exp(-1 / (0.09 * FS)), z2 = 1, sm = 1 - exp(-1 / (0.0008 * FS)), maxgr = 0;
    for (long i = 0; i < n; i++) { z = mn[i] < z ? mn[i] : z + rel * (mn[i] - z); z2 += sm * (z - z2); D k = min(z2, gain[i]); maxgr = min(maxgr, 20 * log10(k)); D t = i / FS, f = smooth(t / fadeIn) * smooth((n / FS - t) / fadeOut); L[i] *= k * f; R[i] *= k * f; }
    writeWav(path, L, R); printf("    limiter max %.1f dB -> %s\n", maxgr, path.c_str());
}

// ---------------------------------------------------------------- more instruments, for the crate
struct Ladder {                                                                // four-pole low-pass that whistles, with a soft clipper in the loop
    D s[4] = {0, 0, 0, 0}, g = 0, k = 0;
    void set(D f, D res) { g = 1 - exp(-TP * clampd(f, 20, SR * 0.4) / SR); k = res * 4.1; }
    D run(D x) { D u = tanh(x - k * (s[3] - 0.35 * x)); s[0] += g * (u - s[0]); s[1] += g * (s[0] - s[1]); s[2] += g * (s[1] - s[2]); s[3] += g * (s[2] - s[3]); return s[3]; }
};
struct AcidStep { int note; bool accent, slide; };                             // note < 0 = rest
// a bass line on a silver box: one voice, sixteenth notes, slides and accents
static void acid(Bus& b, D t0, D s16, const vector<AcidStep>& seq, int steps, std::function<D(D)> cut, D res, D env, D dec, D drive, D vel, bool square = false) {
    long n = lround((steps * s16 + 0.4) * SR), i0 = lround(t0 * SR); Osc o; Ladder f; One dc; dc.set(18); D fr = 110, amp = 0, fe = 0, ac = 0, gate = 0; int last = -1; bool sl = false;
    for (long i = 0; i < n; i++) {
        D t = i / SR; int st = (int)floor(t / s16); D x = t / s16 - st; const AcidStep* q = st < steps ? &seq[st % seq.size()] : nullptr;
        if (st != last) { last = st; bool prev = sl; sl = q && q->note >= 0 && q->slide; if (q && q->note >= 0) { if (!prev) { fe = 1; ac = q->accent ? 1 : 0; fr = mtof(q->note); } gate = 1; } else gate = 0; }
        if (q && q->note >= 0) fr += (mtof(q->note) - fr) * (1 - exp(-1 / (0.022 * SR)));
        D on = gate > 0 && (x < 0.55 || sl) ? 1 : 0; amp += (on - amp) * (1 - exp(-1 / ((on > amp ? 0.0012 : 0.010) * SR))); fe *= exp(-1 / ((ac > 0 ? dec * 0.55 : dec) * SR));
        if ((i & 7) == 0) f.set(cut(t0 + t) * pow(2.0, env * fe * (1 + 0.45 * ac)), clampd(res + 0.06 * ac, 0, 1.02));
        D s = square ? o.sqr(fr / SR, 0.48) : o.saw(fr / SR); s = f.run(s * 0.9); s -= dc.lp(s); s = tanh(s * (1.5 + drive * 3) * (1 + 0.5 * ac)) * amp * (0.75 + 0.35 * ac) * vel;
        b.add(i0 + i, s, s);
    }
}
static void ladderBass(Bus& b, D t, D gate, D midi, D vel, D cut, D res, D oct, D dec, D sub, D drive) {      // round, funky bass
    long i0 = lround(t * SR), n = lround((gate + 0.08) * SR); Osc o, p; Ladder f; D ph = 0, inc = mtof(midi) / SR; o.ph = 0; p.ph = 0.25;
    for (long i = 0; i < n; i++) {
        D tt = i / SR; if ((i & 7) == 0) f.set(cut * pow(2.0, oct * exp(-tt / dec) * (0.4 + 0.6 * vel)), res);
        D s = f.run(0.6 * o.saw(inc) + 0.4 * p.sqr(inc * 1.003, 0.4)); ph += inc; s = tanh((s * 1.4 + sub * sin(TP * ph)) * (1 + drive)) / tanh(1 + drive);
        D a = min(1.0, tt / 0.002) * (tt < gate ? 1 - 0.35 * tt / gate : 0.65 * exp(-(tt - gate) / 0.018)); b.add(i0 + i, s * a * vel, s * a * vel);
    }
}
static void rhodes(Bus& b, D t, D gate, D midi, D vel, D pan) {                // electric piano: a tine and a tone bar
    long i0 = lround(t * SR), n = lround((gate + 0.5) * SR); D f = mtof(midi) / SR, a = 0, c = 0, m = 0, w = 0, trem = rng.u(); (void)w;
    D key = clampd((midi - 36) / 48.0, 0, 1), dec = 2.6 - 1.5 * key;
    for (long i = 0; i < n; i++) {
        D tt = i / SR; a += f; c += f * 14.0; m += f; trem += 4.7 / SR;
        D bar = sin(TP * a + (0.55 + 1.5 * vel) * exp(-tt / (0.55 - 0.25 * key)) * sin(TP * m)), tine = sin(TP * a + 0.35 * vel * vel * exp(-tt / 0.045) * sin(TP * c));
        D e = min(1.0, tt / 0.0015) * exp(-tt / dec) * (tt < gate ? 1 : exp(-(tt - gate) / 0.09)), s = (0.62 * bar + 0.38 * tine) * e * vel, p = clampd(pan + 0.42 * sin(TP * trem), -1, 1);
        b.add(i0 + i, s * cos((p + 1) * PI / 4), s * sin((p + 1) * PI / 4));
    }
}
static void rhodesChord(Bus& b, D t, D gate, const vector<int>& v, D vel) { for (size_t k = 0; k < v.size(); k++) rhodes(b, t + 0.004 * k, gate, v[k], vel * (0.92 + 0.12 * rng.u()), -0.3 + 0.6 * k / max((size_t)1, v.size() - 1)); }
static void clap(Bus& b, D t, D vel, D tail = 0.13, D tone = 1250) {
    long i0 = lround(t * SR), n = lround(tail * 6 * SR); Svf l1, r1, l2, r2; l1.set(tone, 1.1); r1.set(tone * 1.06, 1.1); l2.set(620, 0.7); r2.set(620, 0.7);
    static const D at[4] = {0, 0.0105, 0.0215, 0.0315};
    for (long i = 0; i < n; i++) {
        D tt = i / SR, e = 0; for (int k = 0; k < 4; k++) if (tt >= at[k]) { D x = tt - at[k]; e = max(e, k < 3 ? exp(-x / 0.0042) : exp(-x / tail) * 0.9); }
        l1.run(rng.b()); r1.run(rng.b()); l2.run(l1.bp + 0.35 * l1.hp); r2.run(r1.bp + 0.35 * r1.hp); b.add(i0 + i, tanh(2.2 * l2.hp * e) * vel, tanh(2.2 * r2.hp * e) * vel);
    }
}
static void rim(Bus& b, D t, D vel, D f = 1750, D pan = 0.2) {
    long i0 = lround(t * SR), n = lround(0.12 * SR); D p1 = 0, p2 = 0, l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4); Svf h; h.set(700, 0.7);
    for (long i = 0; i < n; i++) { D tt = i / SR; p1 += f / SR; p2 += f * 0.47 / SR; h.run(sin(TP * p1) * exp(-tt / 0.008) + 0.8 * sin(TP * p2) * exp(-tt / 0.014) + 0.5 * rng.b() * exp(-tt / 0.002)); D s = tanh(1.8 * h.hp) * vel * min(1.0, tt / 0.0002); b.add(i0 + i, s * l, s * r); }
}
static void shaker(Bus& b, D t, D vel, D dec, D pan) {
    long i0 = lround(t * SR), n = lround(dec * 6 * SR); Svf h, k; h.set(6200, 0.8); k.set(11000, 0.7); D l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4);
    for (long i = 0; i < n; i++) { D tt = i / SR; h.run(rng.b()); k.run(h.hp); D s = k.lp * vel * min(1.0, tt / (dec * 0.45)) * exp(-tt / dec); b.add(i0 + i, s * l, s * r); }
}
static void conga(Bus& b, D t, D vel, D f, D pan, bool slap = false) {
    long i0 = lround(t * SR), n = lround(0.5 * SR); D ph = 0, p2 = 0, l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4); Svf bp; bp.set(slap ? 2100 : 900, 1.4);
    for (long i = 0; i < n; i++) { D tt = i / SR; ph += f * (1 + 0.16 * exp(-tt / 0.018)) / SR; p2 += f * 1.62 / SR; bp.run(rng.b()); D s = (sin(TP * ph) + 0.35 * sin(TP * p2) * exp(-tt / 0.03)) * exp(-tt / (slap ? 0.05 : 0.14)) + bp.bp * (slap ? 1.6 : 0.7) * exp(-tt / 0.012); s = tanh(1.3 * s) * vel * min(1.0, tt / 0.0006); b.add(i0 + i, s * l, s * r); }
}
static void metal(Bus& b, D t, D vel, D f, D ratio, D index, D dec, D pan) {    // frequency modulation percussion
    long i0 = lround(t * SR), n = lround(dec * 7 * SR); D c = 0, m = 0, l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4);
    for (long i = 0; i < n; i++) { D tt = i / SR; m += f * ratio / SR; c += f / SR; D s = sin(TP * c + index * exp(-tt / (dec * 0.6)) * sin(TP * m)) * exp(-tt / dec) * vel * min(1.0, tt / 0.0005); b.add(i0 + i, s * l, s * r); }
}
static void ride(Bus& b, D t, D vel, D dec, D pan) {
    static const D fr[6] = {317, 474, 571, 791, 1043, 1319}; long i0 = lround(t * SR), n = lround(dec * 5 * SR); Osc o[6]; for (auto& x : o) x.ph = rng.u(); Svf h, k; h.set(5200, 0.7); k.set(3100, 2.5); D l = cos((pan + 1) * PI / 4), r = sin((pan + 1) * PI / 4);
    for (long i = 0; i < n; i++) { D tt = i / SR, s = 0; for (int q = 0; q < 6; q++) s += o[q].sqr(fr[q] * 1.9 / SR); s /= 6; h.run(s + 0.25 * rng.b()); k.run(s); s = (h.hp * exp(-tt / dec) + 0.8 * k.bp * exp(-tt / 0.02)) * vel * min(1.0, tt / 0.0006); b.add(i0 + i, s * l, s * r); }
}
// a robot throat: saw waves through moving vowels. v0 -> v1: 0 ooh, 1 oh, 2 ah, 3 eh, 4 ee
static void robot(Bus& b, D t, D gate, D midi, D vel, D v0, D v1, D bend = 0, D width = 0.4) {
    static const D F[5][3] = {{320, 800, 2300}, {480, 880, 2500}, {760, 1180, 2600}, {560, 1750, 2550}, {300, 2250, 3000}}, G[5][3] = {{1, 0.42, 0.10}, {1, 0.55, 0.16}, {1, 0.75, 0.28}, {0.95, 0.70, 0.35}, {0.8, 0.62, 0.5}};
    long i0 = lround(t * SR), n = lround((gate + 0.09) * SR); Osc o[4]; for (auto& x : o) x.ph = rng.u(); Svf fl[3], fr[3]; D inc = mtof(midi) / SR; static const D det[4] = {-0.13, -0.04, 0.05, 0.12};
    for (long i = 0; i < n; i++) {
        D tt = i / SR, x = clampd(tt / gate, 0, 1);
        if ((i & 15) == 0) { D v = clampd(lerp(v0, v1, smooth(x * 1.4)), 0, 4); int q = min(3, (int)v); D w = v - q; for (int k = 0; k < 3; k++) { D f = F[q][k] * pow(F[q + 1][k] / F[q][k], w); fl[k].set(f * 0.985, 9); fr[k].set(f * 1.015, 9); } }
        D l = 0, r = 0, p = pow(2.0, bend * exp(-tt / 0.05) / 12); for (int k = 0; k < 4; k++) { D s = o[k].saw(inc * pow(2.0, det[k] / 12) * p); l += s * (k & 1 ? 1 : 1 - width); r += s * (k & 1 ? 1 - width : 1); }
        D sl = 0, sr = 0; D v = clampd(lerp(v0, v1, smooth(x * 1.4)), 0, 4); int q = min(3, (int)v); D w = v - q; for (int k = 0; k < 3; k++) { fl[k].run(l); fr[k].run(r); D g = lerp(G[q][k], G[q + 1][k], w); sl += fl[k].bp * g; sr += fr[k].bp * g; }
        D a = min(1.0, tt / 0.004) * (tt < gate ? 1 : exp(-(tt - gate) / 0.018)) * vel * 0.10; b.add(i0 + i, tanh(sl * 1.1) * a * 4, tanh(sr * 1.1) * a * 4);
    }
}
static void reese(Bus& b, D t, D gate, D midi, D vel, D f0, D f1, D drive) {    // the growl of drum and bass
    long i0 = lround(t * SR), n = lround((gate + 0.05) * SR); Osc o[3]; for (auto& x : o) x.ph = rng.u(); Svf a, c, h1, h2; h1.set(105, 0.7); h2.set(105, 0.7); D inc = mtof(midi) / SR, ph = 0;
    for (long i = 0; i < n; i++) {
        D tt = i / SR, x = tt / gate; if ((i & 15) == 0) { D f = f0 * pow(f1 / f0, 0.5 - 0.5 * cos(PI * clampd(x, 0, 1))); a.set(f, 1.3); c.set(f * 1.05, 1.3); }
        D m = o[0].saw(inc), s1 = o[1].saw(inc * 1.0075), s2 = o[2].saw(inc * 0.9925); a.run(tanh((m + 1.2 * s1) * (0.6 + drive))); c.run(tanh((m + 1.2 * s2) * (0.6 + drive))); h1.run(a.lp); h2.run(c.lp); ph += inc;
        D e = min(1.0, tt / 0.004) * (tt < gate ? 1 : exp(-(tt - gate) / 0.012)) * vel, sub = 0.95 * sin(TP * ph); b.add(i0 + i, (h1.hp * 0.62 + sub) * e, (h2.hp * 0.62 + sub) * e);
    }
}
static void filterBus(Bus& b, D bar, const vector<std::pair<D, D>>& pts, bool high, D q = 0.8) {      // a sweep over the whole bus: {bar, Hz}
    Svf l, r, l2, r2; size_t k = 0; for (long i = 0; i < b.n(); i++) { if ((i & 15) == 0) { D x = i / SR / bar; while (k + 1 < pts.size() && pts[k + 1].first <= x) k++; D v = pts[k].second; if (k + 1 < pts.size()) v = v * pow(pts[k + 1].second / v, clampd((x - pts[k].first) / (pts[k + 1].first - pts[k].first), 0, 1)); l.set(v, q); r.set(v, q); l2.set(v, 0.7); r2.set(v, 0.7); }
        l.run(b.L[i]); r.run(b.R[i]); D a = high ? l.hp : l.lp, c = high ? r.hp : r.lp; l2.run(a); r2.run(c); b.L[i] = (float)(high ? l2.hp : l2.lp); b.R[i] = (float)(high ? r2.hp : r2.lp); }
}
static void drive(Bus& b, D g) { for (long i = 0; i < b.n(); i++) { b.L[i] = (float)(tanh(b.L[i] * g) / tanh(g)); b.R[i] = (float)(tanh(b.R[i] * g) / tanh(g)); } }
static void cutTail(Bus& b, D from, D to) { long a = lround(from * SR), c = lround(to * SR); for (long i = a; i < b.n(); i++) { D g = i >= c ? 0 : 1 - (D)(i - a) / (c - a); b.L[i] *= (float)g; b.R[i] *= (float)g; } }
static void widen(Bus& b, D g) {                                               // more side signal, but only above the bass
    Svf h; h.set(260, 0.6); for (long i = 0; i < b.n(); i++) { D m = 0.5 * (b.L[i] + b.R[i]), d = 0.5 * (b.L[i] - b.R[i]); h.run(d); d += (g - 1) * h.hp; b.L[i] = (float)(m + d); b.R[i] = (float)(m - d); }
}
