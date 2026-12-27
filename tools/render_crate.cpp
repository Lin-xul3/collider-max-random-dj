// render_crate.cpp  -  the crate of COLLIDER: eight tracks, synthesised from scratch (no samples, no libraries).
//
//   01 HADRON         128 BPM  A minor    acid techno                  05 NEUTRINO     124 BPM  C minor     melodic, arpeggios
//   02 BOSON          124 BPM  F minor    deep house                   06 MUON         174 BPM  G minor     drum and bass
//   03 STRANGE QUARK  126 BPM  D minor    electro with a robot         07 CHARM        118 BPM  A major     disco with a talk box
//   04 ANTIMATTER     128 BPM  E minor    dark, rolling techno         08 GLUON         96 BPM  B flat min. slow, broken beat
//
// They are made for mixing: the first beat is the first sample, the tempo never moves, and every eight bars something changes.
//
// Build and run:
//   clang++ -O3 -std=c++17 -o render_crate render_crate.cpp
//   ./render_crate <output folder> [track number]          -> 24-bit / 44.1 kHz WAV files

#include "synth.h"

struct Song {                                                                  // time and the buses every track needs
    D bpm, bt, bar, s16; int bars; size_t n; vector<D> kt, st; D swing;
    Bus dr, hh, bs, pd, ar, ld, fx, sn, rv, dl, mix;
    Song(D b, int nb, D sw = 0.5) : bpm(b), bars(nb), swing(sw) { bt = 60 / bpm; bar = 4 * bt; s16 = bt / 4; n = (size_t)((bars * bar + 0.02) * SR); for (Bus* x : {&dr, &hh, &bs, &pd, &ar, &ld, &fx, &sn, &rv, &dl, &mix}) x->init(n); }
    D T(D b, D x) const { return b * bar + x * bt; }                           // bar (from 0) and beat
    D S(D b, int s) const { return b * bar + (s / 2) * 2 * s16 + (s & 1 ? 2 * s16 * swing : 0); }      // sixteenth note, with swing
    void K(D t, D v, Kick k) { k.ta *= 0.72; k.drive *= 0.70; kick(dr, t, v, k); kt.push_back(t); }          // short enough to leave room for the bass
    void space(D size, D rt, D damp, D gain, std::initializer_list<std::pair<Bus*, D>> in, D low = 180, D pre = 0.02) { Bus s; s.init(n); for (auto& p : in) mixInto(s, *p.first, p.second); Reverb r; r.size = size; r.rt = rt; r.damp = damp; r.pre = pre; r.low = low; r.run(s, rv, gain); }
    void echo(D beats, D fb, D gain, std::initializer_list<std::pair<Bus*, D>> in, D lpf = 4200, D hpf = 350) { Bus s; s.init(n); for (auto& p : in) mixInto(s, *p.first, p.second); pingpong(s, dl, bt * beats, fb, lpf, hpf, gain); }
    void finish(const string& path, D dB, vector<Eq> e) { report("drums", dr); report("hats", hh); report("snare", sn); report("bass", bs); report("pads", pd); report("arp", ar); report("lead", ld); report("fx", fx); e.push_back({62, -1.6, 0.7, 0}); e.push_back({7200, 3.2, 0.7, 2}); widen(mix, 1.7); master(mix, path, dB, e, 0.0005, 0.012); }
};
typedef vector<std::pair<int, D>> Line;                                        // note (0 = rest), length in beats

// =====================================================================================================================  01  HADRON
static void hadron(const string& path) {
    Song s(128, 64); const int R = 33;
    Kick K; K.f0 = 205; K.f1 = 49; K.tp = 0.024; K.ta = 0.19; K.hold = 0.05; K.click = 0.38; K.drive = 1.9;
    const vector<AcidStep> A = {{R, true, false}, {R, false, false}, {R + 12, false, true}, {R, false, false}, {-1, 0, 0}, {R + 3, false, false}, {R, false, false}, {R + 7, true, true}, {R + 5, false, false}, {-1, 0, 0}, {R - 2, false, true}, {R, false, false}, {R + 12, true, false}, {-1, 0, 0}, {R + 7, false, false}, {R + 10, false, true}};
    const vector<AcidStep> B = {{R + 12, true, false}, {R + 12, false, true}, {R + 15, false, false}, {-1, 0, 0}, {R + 12, false, false}, {R + 24, true, true}, {R + 19, false, false}, {R + 12, false, false}, {-1, 0, 0}, {R + 10, false, true}, {R + 12, false, false}, {R + 17, true, false}, {R + 15, false, true}, {R + 12, false, false}, {-1, 0, 0}, {R + 19, false, true}};
    // the line opens and closes like a slow breath
    auto cut = [&](D t) { D b = t / s.bar; D v = b < 8 ? 150 : b < 16 ? lerp(150, 330, (b - 8) / 8) : b < 32 ? 330 + 420 * pow(sin(PI * (b - 16) / 16), 2) : b < 40 ? lerp(300, 1900, smooth((b - 32) / 8)) : b < 56 ? 620 + 520 * sin(TP * (b - 40) / 16) : lerp(500, 160, (b - 56) / 8); return v; };
    acid(s.bs, s.T(4, 0), s.s16, A, 60 * 16, cut, 0.86, 2.5, 0.15, 0.7, 0.8);
    acid(s.ar, s.T(40, 0), s.s16, B, 16 * 16, [&](D t) { D b = t / s.bar; return 420 + 900 * smooth((b - 40) / 14); }, 0.90, 2.3, 0.11, 0.9, 0.5, true);
    { Patch q; q.nosc = 1; q.sine = 1; q.amp = {0.004, 0.2, 0.7, 0.03}; q.fc = 120; q.oct = 0.4; for (int b = 16; b < 56; b++) { if (b >= 32 && b < 40) continue; for (int k = 0; k < 4; k++) voice(s.bs, s.T(b, k + 0.5), s.bt * 0.42, R, 0.62, q); } }      // off-beat sub
    for (int b = 0; b < 64; b++) {
        bool brk = b >= 32 && b < 40; if (!brk) for (int k = 0; k < 4; k++) s.K(s.T(b, k), 1, K); if (b % 8 == 7 && !brk) s.K(s.T(b, 3.5), 0.7, K);
        if (b >= 2) for (int q = 0; q < 16; q++) hat(s.hh, s.S(b, q), (q % 4 == 2 ? 0.36 : q % 4 == 0 ? 0.20 : 0.15) * (0.85 + 0.3 * rng.u()) * (brk ? 0.5 : b < 8 ? 0.7 : 1), q % 4 == 2 ? 0.04 : 0.02, -0.25);
        if (b >= 8 && !brk) for (int k = 0; k < 4; k++) hat(s.hh, s.T(b, k + 0.5), 0.46, 0.11, 0.18);
        if (b >= 8 && !brk) for (int k : {1, 3}) { clap(s.sn, s.T(b, k), 0.85); s.st.push_back(s.T(b, k)); }
        if (b >= 24 && !brk && b < 60) for (int k = 0; k < 8; k++) ride(s.hh, s.T(b, k * 0.5), k & 1 ? 0.17 : 0.26, 0.22, 0.35);
        if (b >= 16 && !brk) for (int q : {3, 6, 11, 14}) rim(s.hh, s.S(b, q), 0.20 + 0.06 * rng.u(), 1650, q & 1 ? -0.5 : 0.5);
        if (b % 16 == 15 && !brk) for (int k = 0; k < 6; k++) clap(s.sn, s.T(b, 2.5) + k * s.s16, 0.35 + 0.08 * k, 0.05);
    }
    Patch stab; stab.nosc = 5; stab.det = 0.14; stab.width = 0.7; stab.amp = {0.003, 0.16, 0.0, 0.12}; stab.fil = {0.002, 0.13, 0.05, 0.1}; stab.fc = 420; stab.oct = 3.3; stab.q = 1.2; stab.hp = 260;
    for (int b = 16; b < 56; b++) { if (b >= 32 && b < 40) continue; const vector<int> v = (b % 8) < 6 ? vector<int>{57, 60, 64, 67} : vector<int>{55, 59, 62, 67}; for (D x : {1.75, 3.25}) if (b >= 40 || b % 2) chord(s.pd, s.T(b, x), s.s16 * 1.2, v, 0.75, stab, b < 32 ? 0.8 : 1.4); }
    Patch pad; pad.nosc = 7; pad.det = 0.17; pad.width = 0.95; pad.amp = {0.7, 2, 0.85, 1.0}; pad.fil = {1.2, 2.5, 0.6, 1}; pad.fc = 320; pad.oct = 2.3; pad.hp = 190;
    { const vector<vector<int>> v = {{57, 60, 64, 71}, {53, 60, 64, 69}, {55, 59, 62, 69}, {52, 59, 62, 67}}; for (int k = 0; k < 4; k++) chord(s.pd, s.T(32 + 2 * k, 0), 2 * s.bar * 0.97, v[k], 0.85, pad, 0.8 + 0.3 * k); }
    riser(s.fx, s.T(36, 0), 4 * s.bar - 0.02, 0.5, 300, 9500, 0.25); riser(s.fx, s.T(14, 0), 2 * s.bar - 0.02, 0.28, 500, 8000); for (int b : {8, 16, 24, 40, 48, 56}) crash(s.fx, s.T(b, 0), b == 40 ? 0.42 : 0.26, 1.0); crash(s.fx, s.T(16, 0), 0.2, 0.5, true); crash(s.fx, s.T(40, 0), 0.3, 0.6, true); boom(s.fx, s.T(32, 0), 0.5, 95, 41, 0.9); boom(s.fx, s.T(40, 0), 0.4, 100, 45, 0.6); zap(s.fx, s.T(23, 3), 0.25, 3200, 90, 0.4, -0.4); zap(s.fx, s.T(47, 3), 0.25, 90, 3400, 0.4, 0.4);
    duck(s.bs, s.kt, 0.72, 0.03, 0.13); duck(s.pd, s.kt, 0.5, 0.03, 0.2); duck(s.ar, s.kt, 0.35, 0.02, 0.15); Eq e{95, -8, 0.7, 0}; eq(s.ar, e); drive(s.dr, 1.3);
    s.echo(0.75, 0.48, 0.75, {{&s.pd, 0.5}, {&s.ar, 0.35}, {&s.fx, 0.25}}); s.space(1.1, 2.2, 6000, 0.6, {{&s.pd, 0.6}, {&s.sn, 0.22}, {&s.fx, 0.35}, {&s.ar, 0.15}, {&s.dl, 0.35}}, 220); duck(s.rv, s.kt, 0.55, 0.03, 0.2);
    mixInto(s.mix, s.dr, db(-4.4)); mixInto(s.mix, s.hh, db(-4.5)); mixInto(s.mix, s.sn, db(-7.0)); mixInto(s.mix, s.bs, db(-7.8)); mixInto(s.mix, s.ar, db(-10.5)); mixInto(s.mix, s.pd, db(-7.5)); mixInto(s.mix, s.fx, db(-9)); mixInto(s.mix, s.dl, db(-11)); mixInto(s.mix, s.rv, db(-7.0));
    s.finish(path, 2.6, {{70, -0.5, 0.7, 0}, {320, -1.5, 0.8, 1}, {3000, 1.0, 0.7, 1}, {8000, 1.5, 0.7, 2}});
}

// =====================================================================================================================  02  BOSON
static void boson(const string& path) {
    Song s(124, 64, 0.57); const int root[4] = {29, 25, 34, 36};               // Fm9  Dbmaj9  Bbm9  C7#9
    const vector<vector<int>> V = {{56, 60, 63, 67}, {53, 60, 63, 68}, {56, 61, 65, 72}, {58, 63, 64, 70}};
    Kick K; K.f0 = 150; K.f1 = 48; K.tp = 0.03; K.ta = 0.2; K.hold = 0.03; K.click = 0.2; K.drive = 1.0;
    auto C = [](int b) { return b % 4; };
    for (int b = 0; b < 64; b++) {
        bool brk = b >= 32 && b < 40, out = b >= 56; if (!brk) for (int k = 0; k < 4; k++) s.K(s.T(b, k), 0.95, K);
        for (int q = 0; q < 16; q++) if (!brk || b >= 36) shaker(s.hh, s.S(b, q), (q % 4 == 2 ? 0.55 : q & 1 ? 0.36 : 0.26) * (b < 4 ? 0.6 : 1), 0.028, 0.35);
        if (b >= 4 && !brk) for (int k = 0; k < 4; k++) hat(s.hh, s.T(b, k + 0.5), 0.40, 0.10, -0.15); if (b >= 8 && !brk) for (int k : {1, 3}) { clap(s.sn, s.T(b, k), 0.75, 0.16, 1100); snare(s.sn, s.T(b, k), 0.16, 0.4, 0.7, 0.06, 7000); s.st.push_back(s.T(b, k)); }
        if (b >= 16 && !out) { conga(s.hh, s.S(b, 3), 0.36, 205, -0.4); conga(s.hh, s.S(b, 6), 0.42, 152, -0.3); conga(s.hh, s.S(b, 10), 0.34, 205, -0.4, true); conga(s.hh, s.S(b, 13), 0.38, 152, -0.3); conga(s.hh, s.S(b, 15), 0.26, 205, -0.4); }
        if (b >= 8 && !brk) for (int q : {7, 12}) rim(s.hh, s.S(b, q), 0.24, 1500, 0.45); if (b % 8 == 7 && !brk) { s.K(s.S(b, 14), 0.6, K); clap(s.sn, s.S(b, 15), 0.35, 0.06); }
    }
    // bass: speaks in the gaps
    for (int b = 8; b < 60; b++) { if (b >= 32 && b < 38) continue; int r = root[C(b)]; D c = b < 16 ? 0.75 : 1.1; ladderBass(s.bs, s.S(b, 0), s.bt * 0.55, r, 0.95, 190 * c, 0.35, 2.2, 0.16, 0.9, 0.5); ladderBass(s.bs, s.S(b, 3), s.bt * 0.22, r + 12, 0.6, 230 * c, 0.35, 2.0, 0.1, 0.7, 0.5); ladderBass(s.bs, s.S(b, 6), s.bt * 0.5, r, 0.8, 190 * c, 0.35, 2.2, 0.15, 0.9, 0.5);
        ladderBass(s.bs, s.S(b, 11), s.bt * 0.3, r + 7, 0.7, 210 * c, 0.35, 2.1, 0.12, 0.8, 0.5); if (b & 1) ladderBass(s.bs, s.S(b, 14), s.bt * 0.4, root[C(b + 1)] + (root[C(b + 1)] > r ? -1 : 1), 0.7, 220 * c, 0.35, 2.2, 0.12, 0.8, 0.5); }
    // electric piano
    for (int b = 0; b < 64; b++) { auto& v = V[C(b)]; bool brk = b >= 32 && b < 40; D vel = b < 8 ? 0.45 : b < 16 ? 0.6 : 0.72; if (b >= 60) vel = 0.45; if (brk) { rhodesChord(s.pd, s.T(b, 0), s.bar * 0.9, v, 0.7); rhodes(s.pd, s.S(b, 6), s.bt, v[3] + 12, 0.5, 0.3); rhodes(s.pd, s.S(b, 11), s.bt, v[2] + 12, 0.45, -0.3); } else { rhodesChord(s.pd, s.S(b, 0), s.bt * 0.7, v, vel); rhodesChord(s.pd, s.S(b, 3), s.bt * 0.3, v, vel * 0.8); rhodesChord(s.pd, s.S(b, 10), s.bt * 1.2, v, vel * 0.95); if (b % 4 == 3) rhodesChord(s.pd, s.S(b, 14), s.bt * 0.4, V[0], vel * 0.8); } }
    // a voice without words, and a small tune
    { const Line A = {{72, 1.5}, {0, 0.5}, {75, 0.75}, {74, 0.75}, {72, 0.5}, {68, 2.5}, {0, 1.5}, {70, 1.0}, {72, 0.75}, {73, 0.75}, {77, 1.5}, {75, 2.0}, {72, 0.75}, {70, 1.25}}; for (int p : {24, 28, 40, 44, 48, 52}) { D x = 0; for (auto& e : A) { if (e.first) robot(s.ld, s.T(p, x), e.second * s.bt * 0.92, e.first - 12, 0.5, 0.4, 1.2, 0.5, 0.6); x += e.second; } } }
    { const Line A = {{84, 0.75}, {80, 0.75}, {79, 0.5}, {75, 2}, {0, 4}, {82, 0.75}, {80, 0.75}, {77, 0.5}, {75, 1.5}, {72, 0.5}, {0, 4}}; for (int p : {16, 20, 34, 42, 46, 50}) { D x = 0; for (auto& e : A) { if (e.first) fm(s.ar, s.T(p, x), 1.6, e.first, 0.34, 3.5, 1.3, 0.5, 0.16, 0.3 * sin(x)); x += e.second; } } }
    Patch pad; pad.nosc = 5; pad.det = 0.13; pad.width = 0.95; pad.amp = {0.5, 2, 0.8, 0.9}; pad.fil = {0.8, 2, 0.6, 0.9}; pad.fc = 380; pad.oct = 1.5; pad.hp = 240; for (int b = 16; b < 60; b++) chord(s.ar, s.T(b, 0), s.bar * 0.97, V[C(b)], b >= 32 && b < 40 ? 0.5 : 0.30, pad);
    riser(s.fx, s.T(38, 0), 2 * s.bar - 0.02, 0.3, 500, 9000); for (int b : {16, 40, 56}) crash(s.fx, s.T(b, 0), 0.24, 1.2); crash(s.fx, s.T(40, 0), 0.2, 0.5, true); wind(s.fx, s.T(30, 0), 11 * s.bar, 0.16, 400, 2500);
    duck(s.bs, s.kt, 0.6, 0.02, 0.12); duck(s.pd, s.kt, 0.38, 0.02, 0.2); duck(s.ar, s.kt, 0.45, 0.02, 0.24); duck(s.ld, s.kt, 0.3, 0.02, 0.2);
    s.echo(0.75, 0.42, 0.7, {{&s.ar, 0.55}, {&s.ld, 0.5}, {&s.pd, 0.14}}); s.space(1.3, 2.6, 5200, 0.6, {{&s.ar, 0.6}, {&s.ld, 0.7}, {&s.pd, 0.30}, {&s.sn, 0.30}, {&s.fx, 0.4}, {&s.dl, 0.4}}, 230); duck(s.rv, s.kt, 0.4, 0.02, 0.2);
    mixInto(s.mix, s.dr, db(-5.0)); mixInto(s.mix, s.hh, db(-3.5)); mixInto(s.mix, s.sn, db(-6.5)); mixInto(s.mix, s.bs, db(-7.0)); mixInto(s.mix, s.pd, db(-7.8)); mixInto(s.mix, s.ar, db(-9.5)); mixInto(s.mix, s.ld, db(-7.0)); mixInto(s.mix, s.fx, db(-10)); mixInto(s.mix, s.dl, db(-11)); mixInto(s.mix, s.rv, db(-7.0));
    s.finish(path, 2.8, {{65, 0.5, 0.7, 0}, {380, -1.8, 0.8, 1}, {2600, 1.2, 0.6, 1}, {8500, 2.6, 0.7, 2}});
}

// =====================================================================================================================  03  STRANGE QUARK
static void quark(const string& path) {
    Song s(126, 64); const int R = 26;                                          // D
    Kick K; K.f0 = 220; K.f1 = 51; K.tp = 0.02; K.ta = 0.16; K.hold = 0.045; K.click = 0.45; K.drive = 2.0;
    static const int kp[2][6] = {{0, 4, 8, 12, -1, -1}, {0, 4, 8, 11, 14, -1}};
    for (int b = 0; b < 64; b++) {
        bool brk = b >= 32 && b < 40; if (!brk) for (int q : kp[b >= 8 && b % 4 == 3]) if (q >= 0) s.K(s.S(b, q), 1, K);
        if (!brk && b >= 4) for (int q : {4, 12}) { snare(s.sn, s.S(b, q), 0.55, 0.7, 0.9, 0.055, 9500); clap(s.sn, s.S(b, q), 0.45, 0.07, 1500); s.st.push_back(s.S(b, q)); }
        for (int q = 0; q < 16; q++) if (b >= 2) hat(s.hh, s.S(b, q), (q % 4 == 2 ? 0.42 : (q * 7 + b) % 5 == 0 ? 0.30 : 0.12) * (brk ? 0.55 : 1), (q % 4 == 2) ? 0.055 : 0.018, 0.3 * sin(q * 1.9));
        if (b >= 16 && !brk) for (int q = 0; q < 16; q++) if ((q + b * 16) % 3 == 0) metal(s.hh, s.S(b, q), 0.13, 1150 * (1 + 0.5 * ((q / 3) % 3)), 1.41, 2.5, 0.022, 0.6 * sin(q * 2.2 + b));      // a pattern of three against four
        if (b % 8 == 7 && !brk) for (int k = 0; k < 8; k++) tom(s.dr, s.T(b, 2) + k * s.s16, 0.42, 260 - 22 * k, -0.6 + 0.17 * k);
    }
    // bass: jumps in groups of three sixteenth notes
    static const int bt_[8] = {0, 3, 6, 9, 11, 12, 14, 15}, bn[8] = {0, 0, 12, 0, 10, 0, 3, 5};
    for (int b = 8; b < 60; b++) { if (b >= 32 && b < 40) continue; int tr = (b % 8) >= 6 ? 5 : 0; for (int k = 0; k < 8; k++) { if (b < 16 && k > 4) continue; ladderBass(s.bs, s.S(b, bt_[k]), s.s16 * (k == 2 ? 1.6 : 1.1), R + bn[k] + tr, k == 0 ? 1 : 0.78, b < 16 ? 200 : 260 + 160 * sin(b * 0.7 + k), 0.72, 2.7, 0.075, 0.75, 0.9); } }
    // the robot: talks at the end of every second bar, and alone in the break
    struct W { D x, len; int n; D a, b, bend; }; const vector<W> say1 = {{2.0, 0.22, 50, 0, 2, 7}, {2.5, 0.22, 50, 4, 2, 0}, {3.0, 0.45, 53, 0, 4, -5}}, say2 = {{1.5, 0.2, 57, 2, 2, 12}, {2.0, 0.2, 55, 3, 3, 0}, {2.5, 0.2, 53, 4, 4, 0}, {3.0, 0.7, 50, 2, 0, 5}}, say3 = {{0, 0.3, 62, 0, 2, 0}, {0.75, 0.3, 60, 4, 2, 0}, {1.5, 0.3, 57, 1, 3, 0}, {2.25, 0.3, 55, 0, 4, 0}, {3.0, 0.6, 50, 2, 1, -7}};
    for (int b = 16; b < 60; b++) { const vector<W>& w = b >= 32 && b < 40 ? say3 : (b % 4 == 1 ? say1 : say2); if (b % 2 == 0 && !(b >= 32 && b < 40)) continue; for (auto& q : w) { robot(s.ld, s.T(b, q.x), q.len * s.bt * 1.6, q.n, 0.8, q.a, q.b, q.bend); if (b >= 40) robot(s.ld, s.T(b, q.x), q.len * s.bt * 1.6, q.n + 12, 0.35, q.b, q.a, q.bend); } }
    // blips: a small machine that counts
    Rng r2(77); static const int pen[7] = {74, 77, 79, 81, 84, 86, 89}; int cell[16]; for (int& q : cell) q = r2.u() < 0.62 ? pen[(int)(r2.u() * 7)] : 0; for (int b = 12; b < 60; b++) { if (b % 8 == 0) for (int k = 0; k < 3; k++) cell[(int)(r2.u() * 16)] = pen[(int)(r2.u() * 7)]; for (int q = 0; q < 16; q++) if (cell[q] && (b >= 24 || q % 2 == 0)) fm(s.ar, s.S(b, q), 0.22, cell[q], 0.30, 2.0, 2.2, 0.045, 0.02, 0.7 * sin(q * 1.3)); }
    Patch stab; stab.nosc = 4; stab.det = 0.1; stab.sq = 0.4; stab.width = 0.6; stab.amp = {0.002, 0.12, 0.0, 0.08}; stab.fil = {0.001, 0.1, 0.0, 0.08}; stab.fc = 500; stab.oct = 3.2; stab.q = 1.5; stab.hp = 300;
    for (int b = 24; b < 60; b++) { if (b >= 32 && b < 40) continue; const vector<int> v = (b % 8) >= 6 ? vector<int>{59, 62, 65, 69} : vector<int>{57, 60, 65, 69}; for (int q : {2, 5, 8, 13}) if (b >= 40 || q > 4) chord(s.pd, s.S(b, q), s.s16, v, 0.62, stab, b < 40 ? 0.8 : 1.5); }
    Patch pad; pad.nosc = 5; pad.det = 0.2; pad.width = 1; pad.amp = {0.8, 2, 0.8, 0.8}; pad.fil = {1.5, 2, 0.7, 0.8}; pad.fc = 300; pad.oct = 2.6; pad.hp = 200; chord(s.pd, s.T(32, 0), 4 * s.bar * 0.98, {50, 57, 60, 64}, 0.7, pad); chord(s.pd, s.T(36, 0), 4 * s.bar * 0.98, {50, 55, 59, 65}, 0.75, pad, 1.4);
    riser(s.fx, s.T(37, 0), 3 * s.bar - 0.02, 0.42, 300, 9000, 0.4); for (int b : {8, 16, 24, 40, 48, 56}) crash(s.fx, s.T(b, 0), 0.24, 0.8); for (int b : {15, 31, 47}) { zap(s.fx, s.T(b, 3), 0.3, 4200, 60, 0.45, -0.5); zap(s.fx, s.T(b, 3.5), 0.2, 80, 5000, 0.22, 0.5); } for (int k = 0; k < 6; k++) ping(s.fx, s.T(32 + k, 3.5), 1174.7 * (k & 1 ? 1.5 : 1), 0.22, k & 1 ? 0.6 : -0.6);
    duck(s.bs, s.kt, 0.55, 0.02, 0.1); duck(s.pd, s.kt, 0.4, 0.02, 0.16); duck(s.ld, s.kt, 0.2, 0.02, 0.12); drive(s.dr, 1.35);
    s.echo(0.75, 0.45, 0.75, {{&s.ld, 0.45}, {&s.ar, 0.5}, {&s.pd, 0.3}, {&s.fx, 0.3}}); s.space(0.9, 1.5, 7000, 0.55, {{&s.ld, 0.32}, {&s.ar, 0.45}, {&s.pd, 0.45}, {&s.sn, 0.25}, {&s.fx, 0.4}, {&s.dl, 0.3}}, 240, 0.01);
    mixInto(s.mix, s.dr, db(-4.6)); mixInto(s.mix, s.hh, db(-4.5)); mixInto(s.mix, s.sn, db(-5.0)); mixInto(s.mix, s.bs, db(-6.8)); mixInto(s.mix, s.ld, db(-5.0)); mixInto(s.mix, s.ar, db(-8.5)); mixInto(s.mix, s.pd, db(-8.5)); mixInto(s.mix, s.fx, db(-9.5)); mixInto(s.mix, s.dl, db(-11)); mixInto(s.mix, s.rv, db(-8.0));
    s.finish(path, 2.6, {{70, 0, 0.7, 0}, {350, -1.5, 0.8, 1}, {2500, 0.8, 0.7, 1}, {8000, 1.6, 0.7, 2}});
}

// =====================================================================================================================  04  ANTIMATTER
static void antimatter(const string& path) {
    Song s(128, 64); const int R = 28;                                          // E
    Kick K; K.f0 = 185; K.f1 = 46; K.tp = 0.026; K.ta = 0.2; K.hold = 0.06; K.click = 0.3; K.drive = 2.6;
    for (int b = 0; b < 64; b++) {
        bool brk = b >= 32 && b < 40; if (!brk) for (int k = 0; k < 4; k++) s.K(s.T(b, k), 1, K);
        for (int q = 0; q < 16; q++) if (b >= 4) hat(s.hh, s.S(b, q), (q % 4 == 2 ? 0.40 : q % 4 == 0 ? 0.10 : 0.20) * (0.85 + 0.3 * rng.u()) * (brk ? 0.6 : 1), q % 4 == 2 ? 0.05 : 0.022, 0.2);
        if (b >= 16 && !brk) for (int k = 0; k < 4; k++) { hat(s.hh, s.T(b, k + 0.5), 0.40, 0.14, -0.1); if (b >= 40 || b >= 24) ride(s.hh, s.T(b, k), 0.24, 0.35, 0.3); }
        if (b >= 8 && !brk) for (int k : {1, 3}) { clap(s.sn, s.T(b, k), 0.6, 0.2, 950); s.st.push_back(s.T(b, k)); }
        // metal in circles of five and three sixteenths
        if (b >= 8) for (int q = 0; q < 16; q++) { int g = b * 16 + q; if (g % 5 == 0) metal(s.ar, s.S(b, q), 0.42, 311, 2.76, 3.2, 0.07, -0.55); if (b >= 16 && g % 3 == 1) metal(s.ar, s.S(b, q), 0.24, 523, 1.51, 4.0, 0.035, 0.55); if (b >= 24 && g % 7 == 3) metal(s.ar, s.S(b, q), 0.30, 207, 3.9, 2.2, 0.12, 0.1); }
        if (b % 8 == 7 && !brk) for (int k = 0; k < 4; k++) metal(s.ar, s.T(b, 3) + k * s.s16, 0.42, 420 + 90 * k, 1.41, 5, 0.05, -0.5 + 0.3 * k);
    }
    // rumble: the room answers the kick drum
    { Bus k; k.init(s.n); for (D t : s.kt) { Kick q = K; q.click = 0.1; kick(k, t, 0.8, q); } Reverb r; r.size = 0.7; r.rt = 1.1; r.damp = 1400; r.pre = 0.045; r.low = 30; Bus o; o.init(s.n); r.run(k, o, 0.9); filterBus(o, s.bar, {{0, 105}, {16, 125}, {40, 150}, {64, 110}}, false, 0.9); drive(o, 2.4); duck(o, s.kt, 0.96, 0.05, 0.16); mixInto(s.bs, o, 0.85); }
    { Patch q; q.nosc = 1; q.sine = 1; q.amp = {0.005, 0.1, 0.8, 0.03}; q.fc = 100; q.oct = 0.3; for (int b = 8; b < 60; b++) { if (b >= 32 && b < 40) continue; for (int k = 0; k < 4; k++) for (D x : {0.25, 0.5, 0.75}) voice(s.bs, s.T(b, k + x), s.s16 * 0.8, R + (b % 8 == 7 && k == 3 ? 1 : 0), x == 0.5 ? 0.55 : 0.4, q); } }
    Patch dub; dub.nosc = 5; dub.det = 0.13; dub.width = 0.8; dub.amp = {0.004, 0.24, 0.0, 0.2}; dub.fil = {0.003, 0.2, 0.0, 0.18}; dub.fc = 260; dub.oct = 3.0; dub.q = 1.3; dub.hp = 230;
    for (int b = 16; b < 60; b += 2) { const vector<int> v = (b % 16) >= 12 ? vector<int>{53, 57, 60, 64} : vector<int>{52, 59, 62, 66}; D c = b < 32 ? 0.8 : b < 40 ? 1.6 : 1.3; chord(s.pd, s.T(b, 0.75), s.s16 * 1.4, v, 0.9, dub, c); if (b % 4 == 2) chord(s.pd, s.T(b + 1, 2.5), s.s16, v, 0.6, dub, c); }
    // two notes that never leave: E and F
    Patch o; o.nosc = 3; o.det = 0.09; o.sq = 0.4; o.amp = {0.002, 0.1, 0.15, 0.05}; o.fil = {0.001, 0.08, 0.1, 0.05}; o.fc = 380; o.oct = 2.8; o.q = 2.2; o.width = 0.4; o.hp = 260; static const int os[16] = {64, 0, 64, 65, 0, 64, 0, 64, 64, 0, 65, 64, 0, 64, 67, 0}; for (int b = 24; b < 60; b++) for (int q = 0; q < 16; q++) if (os[q] && !(b >= 32 && b < 34)) voice(s.ld, s.S(b, q), s.s16 * 0.7, os[q], q % 4 == 0 ? 0.75 : 0.5, o, 0.3 * sin(q * 0.8), -1, b < 32 ? 0.6 : b < 40 ? 0.6 + 0.22 * (b - 32) : 1.2 + 0.6 * sin(b * 0.4));
    wind(s.fx, 0, 18 * s.bar, 0.22, 200, 1200); wind(s.fx, s.T(30, 0), 12 * s.bar, 0.4, 160, 1800); { Patch d; d.nosc = 6; d.det = 0.25; d.width = 1; d.amp = {3, 4, 0.9, 1.5}; d.fil = {6, 6, 0.8, 1.5}; d.fc = 150; d.oct = 2.6; d.hp = 60; voice(s.fx, s.T(32, 0), 8 * s.bar * 0.98, 40, 0.5, d); voice(s.fx, s.T(32, 0), 8 * s.bar * 0.98, 47, 0.35, d); }
    riser(s.fx, s.T(35, 0), 5 * s.bar - 0.02, 0.5, 200, 8000, 0.5); for (int b : {8, 16, 24, 40, 48, 56}) { crash(s.fx, s.T(b, 0), 0.26, 1.3); boom(s.fx, s.T(b, 0), 0.28, 80, 41, 0.6); } crash(s.fx, s.T(40, 0), 0.3, 0.7, true);
    duck(s.pd, s.kt, 0.45, 0.03, 0.18); duck(s.ld, s.kt, 0.35, 0.03, 0.15); duck(s.ar, s.kt, 0.25, 0.02, 0.1); duck(s.fx, s.kt, 0.4, 0.03, 0.2); drive(s.dr, 1.5);
    s.echo(0.75, 0.62, 0.8, {{&s.pd, 0.75}, {&s.ar, 0.2}, {&s.ld, 0.2}}, 2600, 400); s.space(1.6, 3.4, 4200, 0.6, {{&s.pd, 0.6}, {&s.ar, 0.35}, {&s.ld, 0.25}, {&s.sn, 0.4}, {&s.fx, 0.35}, {&s.dl, 0.5}}, 260, 0.03); duck(s.rv, s.kt, 0.6, 0.03, 0.22);
    mixInto(s.mix, s.dr, db(-4.2)); mixInto(s.mix, s.hh, db(-5.0)); mixInto(s.mix, s.sn, db(-8.0)); mixInto(s.mix, s.bs, db(-7.2)); mixInto(s.mix, s.ar, db(-9.5)); mixInto(s.mix, s.pd, db(-6.5)); mixInto(s.mix, s.ld, db(-9.0)); mixInto(s.mix, s.fx, db(-9)); mixInto(s.mix, s.dl, db(-8.5)); mixInto(s.mix, s.rv, db(-5.5));
    s.finish(path, 2.8, {{60, 0, 0.7, 0}, {300, -1.2, 0.8, 1}, {3500, 1.0, 0.7, 1}, {9000, 2.0, 0.7, 2}});
}

// =====================================================================================================================  05  NEUTRINO
static void neutrino(const string& path) {
    Song s(124, 64); const int root[4] = {36, 32, 39, 34};                      // Cm9  Abmaj7  Eb(add9)  Bb6
    const vector<vector<int>> V = {{55, 60, 62, 63}, {56, 60, 63, 67}, {55, 58, 63, 65}, {53, 58, 62, 67}}, A = {{60, 63, 67, 70, 74, 75}, {60, 63, 68, 70, 72, 75}, {58, 63, 65, 67, 70, 75}, {58, 62, 65, 67, 70, 74}};
    auto C = [](int b) { return (b % 8) / 2; }; Kick K; K.f0 = 170; K.f1 = 49; K.tp = 0.028; K.ta = 0.2; K.hold = 0.04; K.click = 0.26; K.drive = 1.3;
    for (int b = 0; b < 64; b++) {
        bool brk = b >= 32 && b < 40; if (!brk) for (int k = 0; k < 4; k++) s.K(s.T(b, k), 0.97, K);
        for (int q = 0; q < 16; q++) if (b >= 4) hat(s.hh, s.S(b, q), (q % 4 == 2 ? 0.34 : q % 2 ? 0.13 : 0.17) * (brk ? 0.5 : 1) * (0.85 + 0.3 * rng.u()), q % 4 == 2 ? 0.05 : 0.02, -0.2);
        if (b >= 8 && !brk) for (int k = 0; k < 4; k++) hat(s.hh, s.T(b, k + 0.5), 0.34, 0.12, 0.2); if (b >= 8 && !brk) for (int k : {1, 3}) { clap(s.sn, s.T(b, k), 0.7, 0.18, 1200); s.st.push_back(s.T(b, k)); }
        if (b >= 16 && !brk) for (int q = 0; q < 16; q++) shaker(s.hh, s.S(b, q), q & 1 ? 0.22 : 0.32, 0.03, 0.45); if (b % 8 == 7 && !brk) for (int k = 0; k < 4; k++) tom(s.dr, s.T(b, 3) + k * s.s16, 0.4, 190 - 25 * k, -0.4 + 0.27 * k);
    }
    Patch bass; bass.nosc = 2; bass.det = 0.06; bass.sq = 0.35; bass.sine = 0.9; bass.amp = {0.004, 0.2, 0.55, 0.04}; bass.fil = {0.002, 0.13, 0.12, 0.04}; bass.fc = 150; bass.oct = 2.7; bass.q = 1.1; bass.width = 0.1; bass.drive = 0.7;
    for (int b = 8; b < 60; b++) { if (b >= 32 && b < 40) { if (b % 2 == 0) { Patch q = bass; q.amp = {0.1, 2, 0.8, 0.3}; q.fil = {0.4, 2, 0.4, 0.3}; q.oct = 1.2; voice(s.bs, s.T(b, 0), 2 * s.bar * 0.96, root[C(b)], 0.7, q); } continue; } D c = b < 16 ? 0.7 : 1.15; for (int k = 0; k < 4; k++) for (int x = 1; x < 4; x++) voice(s.bs, s.T(b, k) + x * s.s16, s.s16 * 0.82, root[C(b)] + (x == 3 && k == 3 ? 12 : 0), x == 2 ? 0.95 : 0.72, bass, 0, -1, c); }
    Patch pl; pl.nosc = 2; pl.det = 0.07; pl.sq = 0.3; pl.amp = {0.002, 0.18, 0.06, 0.14}; pl.fil = {0.001, 0.12, 0.03, 0.1}; pl.fc = 450; pl.oct = 3.4; pl.q = 1.3; pl.width = 0.45; pl.hp = 240; static const int pt[16] = {0, 3, 1, 4, 2, 5, 3, 1, 4, 2, 0, 3, 5, 4, 2, 3};
    for (int b = 4; b < 62; b++) { D c = b < 16 ? lerp(0.3, 0.9, (b - 4) / 12.0) : b < 32 ? 1.0 + 0.35 * sin(PI * (b - 16) / 16) : b < 40 ? lerp(0.6, 2.0, (b - 32) / 8.0) : b < 56 ? 1.5 : lerp(1.2, 0.35, (b - 56) / 6.0); for (int q = 0; q < 16; q++) voice(s.ar, s.S(b, q), s.s16 * 0.7, A[C(b)][pt[q]] + (b >= 40 && q % 8 == 6 ? 12 : 0), q % 4 == 0 ? 0.8 : 0.55, pl, 0.55 * sin(q * 0.9), -1, c); }
    Patch pad; pad.nosc = 7; pad.det = 0.17; pad.width = 0.95; pad.amp = {0.5, 2, 0.85, 0.9}; pad.fil = {0.9, 2.5, 0.6, 0.9}; pad.fc = 340; pad.oct = 2.1; pad.hp = 200; for (int b = 8; b < 62; b += 2) chord(s.pd, s.T(b, 0), 2 * s.bar * 0.97, V[C(b)], b >= 32 && b < 40 ? 0.85 : 0.55, pad, b < 16 ? 0.7 : b < 40 ? 1.0 : 1.35);
    Patch ld; ld.nosc = 3; ld.det = 0.1; ld.sq = 0.25; ld.amp = {0.03, 0.6, 0.75, 0.3}; ld.fil = {0.05, 0.8, 0.55, 0.3}; ld.fc = 800; ld.oct = 2.0; ld.width = 0.4; ld.vib = 0.16; ld.glide = 0.04; ld.hp = 230;
    const Line M = {{67, 3}, {70, 1}, {74, 2.5}, {72, 0.5}, {70, 1}, {72, 4}, {75, 2}, {74, 1}, {72, 1}, {70, 3}, {67, 1}, {65, 2}, {67, 2}, {62, 3}, {65, 1}, {67, 4}}; for (int p : {24, 32, 40, 48}) { D x = 0; int pr = 67; for (auto& e : M) { if (x >= 32) break; int m = e.first + (p >= 40 ? 12 : 0); voice(s.ld, s.T(p, x), e.second * s.bt * 0.95, m, p == 32 ? 0.6 : 0.8, ld, 0, p >= 40 ? pr + 12 : pr, p == 32 ? 0.7 : 1.1); pr = e.first; x += e.second; } }
    riser(s.fx, s.T(36, 0), 4 * s.bar - 0.02, 0.4, 300, 9500, 0.2); riser(s.fx, s.T(14, 0), 2 * s.bar - 0.02, 0.22, 500, 8000); for (int b : {8, 16, 24, 40, 48, 56}) crash(s.fx, s.T(b, 0), b == 40 ? 0.4 : 0.25, 1.3); crash(s.fx, s.T(40, 0), 0.26, 0.6, true); boom(s.fx, s.T(32, 0), 0.45, 95, 39, 1); wind(s.fx, s.T(30, 0), 11 * s.bar, 0.25, 300, 2200);
    duck(s.bs, s.kt, 0.72, 0.03, 0.12); duck(s.pd, s.kt, 0.6, 0.03, 0.24); duck(s.ar, s.kt, 0.35, 0.02, 0.16); duck(s.ld, s.kt, 0.2, 0.02, 0.16);
    s.echo(0.75, 0.5, 0.75, {{&s.ar, 0.5}, {&s.ld, 0.45}}); s.space(1.4, 3.6, 5600, 0.6, {{&s.pd, 0.45}, {&s.ar, 0.35}, {&s.ld, 0.7}, {&s.sn, 0.3}, {&s.fx, 0.4}, {&s.dl, 0.4}}, 220, 0.03); duck(s.rv, s.kt, 0.45, 0.03, 0.22);
    mixInto(s.mix, s.dr, db(-4.6)); mixInto(s.mix, s.hh, db(-4.5)); mixInto(s.mix, s.sn, db(-7.0)); mixInto(s.mix, s.bs, db(-7.0)); mixInto(s.mix, s.ar, db(-8.8)); mixInto(s.mix, s.pd, db(-7.8)); mixInto(s.mix, s.ld, db(-9.3)); mixInto(s.mix, s.fx, db(-9.5)); mixInto(s.mix, s.dl, db(-10)); mixInto(s.mix, s.rv, db(-7.0));
    s.finish(path, 2.6, {{70, -0.5, 0.7, 0}, {330, -1.6, 0.8, 1}, {3000, 1.2, 0.7, 1}, {8000, 2.2, 0.7, 2}});
}

// =====================================================================================================================  06  MUON
static void muon(const string& path) {
    Song s(174, 88); const int root[4] = {31, 27, 36, 38};                      // Gm9  Ebmaj9  Cm9  D7b9, two bars each
    const vector<vector<int>> V = {{58, 62, 65, 69}, {55, 58, 62, 65}, {58, 62, 63, 67}, {54, 60, 63, 69}}; auto C = [](int b) { return (b % 8) / 2; };
    Kick K; K.f0 = 230; K.f1 = 54; K.tp = 0.018; K.ta = 0.11; K.hold = 0.025; K.click = 0.45; K.drive = 1.8;
    auto beat = [&](int b, bool full) {
        s.K(s.S(b, 0), 1, K); s.K(s.S(b, 10), 0.92, K); if (full && b % 4 == 3) s.K(s.S(b, 7), 0.6, K); for (int q : {4, 12}) { snare(s.sn, s.S(b, q), 1, 0.8, 1, 0.085, 10500); s.st.push_back(s.S(b, q)); }
        if (full) { for (int q : {7, 9, 15}) snare(s.sn, s.S(b, q), 0.13 + 0.07 * rng.u(), 0.5, 0.8, 0.03, 8500); if (b % 8 == 7) for (int k = 0; k < 4; k++) snare(s.sn, s.S(b, 12 + k), 0.35 + 0.12 * k, 0.6, 0.8, 0.04, 9000); }
        for (int q = 0; q < 16; q++) hat(s.hh, s.S(b, q), (q % 4 == 2 ? 0.40 : q % 2 == 0 ? 0.26 : 0.12) * (0.85 + 0.3 * rng.u()), q % 4 == 2 ? 0.05 : 0.02, 0.25 * sin(q)); if (full) for (int k = 0; k < 4; k++) ride(s.hh, s.T(b, k), 0.16, 0.2, 0.35);
    };
    for (int b = 0; b < 88; b++) { bool brk = b >= 48 && b < 56; if (brk) { for (int q = 0; q < 16; q += 2) hat(s.hh, s.S(b, q), 0.14, 0.02, -0.2); continue; } if (b < 8) { s.K(s.S(b, 0), 0.9, K); s.K(s.S(b, 10), 0.8, K); snare(s.sn, s.S(b, 4), 0.7, 0.7, 0.9, 0.08, 9000); snare(s.sn, s.S(b, 12), 0.7, 0.7, 0.9, 0.08, 9000); for (int q = 0; q < 16; q += 2) hat(s.hh, s.S(b, q), 0.24, q % 4 == 2 ? 0.05 : 0.02, 0.2); } else beat(b, b >= 16 && b < 80); }
    static const int bs_[5] = {0, 6, 10, 14, 0}; for (int b = 16; b < 82; b++) { if (b >= 48 && b < 56) continue; int r = root[C(b)]; D f1 = b < 56 ? 520 : 900; if (b % 2 == 0) { reese(s.bs, s.S(b, 0), s.s16 * 5.6, r, 0.95, 240, f1, 0.9); reese(s.bs, s.S(b, 6), s.s16 * 3.6, r, 0.85, f1, 240, 0.9); reese(s.bs, s.S(b, 10), s.s16 * 5.5, r + 12, 0.7, 300, f1 * 1.2, 0.9); } else { reese(s.bs, s.S(b, 0), s.s16 * 3.6, r, 0.95, 260, f1, 0.9); reese(s.bs, s.S(b, 4), s.s16 * 1.7, r + 7, 0.7, 300, 500, 0.9); reese(s.bs, s.S(b, 8), s.s16 * 7.5, r, 0.9, f1, 220, 0.9); } (void)bs_; }
    Patch pad; pad.nosc = 6; pad.det = 0.16; pad.width = 1; pad.amp = {0.5, 2, 0.85, 1.1}; pad.fil = {0.9, 2.5, 0.6, 1}; pad.fc = 360; pad.oct = 2.1; pad.hp = 230; for (int b = 0; b < 86; b += 2) chord(s.pd, s.T(b, 0), 2 * s.bar * 0.97, V[C(b)], b < 16 ? 0.75 : b >= 48 && b < 56 ? 0.95 : 0.6, pad, b < 16 ? lerp(0.6, 1.2, b / 16.0) : 1.15);
    for (int b = 24; b < 84; b++) { auto& v = V[C(b)]; if (b % 2 == 0) { rhodesChord(s.ar, s.S(b, 3), s.bt * 0.5, v, 0.62); rhodesChord(s.ar, s.S(b, 9), s.bt * 0.4, v, 0.5); } else { for (int k = 0; k < 4; k++) rhodes(s.ar, s.S(b, 2 + 3 * k), s.bt * 0.4, v[3 - k] + 12, 0.5, 0.5 - 0.33 * k); } }
    { const Line M = {{74, 3}, {77, 1}, {81, 4}, {79, 3}, {77, 1}, {74, 4}, {75, 3}, {74, 1}, {70, 4}, {72, 2}, {74, 2}, {69, 4}}; for (int p : {32, 48, 56, 64, 72}) { D x = 0; for (auto& e : M) { fm(s.ld, s.T(p, x), 2.4, e.first + (p == 48 ? 0 : 12), 0.36, 2.0, 1.2, 0.8, 0.25, 0.25 * sin(x)); if (p >= 56) robot(s.ld, s.T(p, x), e.second * s.bt * 0.9, e.first - 12, 0.35, 0.3, 1.4, 0, 0.7); x += e.second; } } }
    riser(s.fx, s.T(12, 0), 4 * s.bar - 0.02, 0.35, 300, 9000); riser(s.fx, s.T(52, 0), 4 * s.bar - 0.02, 0.45, 260, 9500, 0.3); for (int b : {8, 16, 32, 56, 72}) crash(s.fx, s.T(b, 0), b == 16 || b == 56 ? 0.42 : 0.26, 1.1); crash(s.fx, s.T(16, 0), 0.26, 0.5, true); crash(s.fx, s.T(56, 0), 0.28, 0.5, true); boom(s.fx, s.T(48, 0), 0.5, 100, 40, 1); wind(s.fx, 0, 18 * s.bar, 0.28, 300, 2400); wind(s.fx, s.T(47, 0), 10 * s.bar, 0.3, 300, 2400);
    duck(s.bs, s.kt, 0.6, 0.02, 0.07); duck(s.pd, s.kt, 0.35, 0.02, 0.12); duck(s.ar, s.st, 0.25, 0.02, 0.1); drive(s.dr, 1.3);
    s.echo(0.75, 0.45, 0.7, {{&s.ar, 0.4}, {&s.ld, 0.55}}); s.space(1.4, 3.2, 5800, 0.6, {{&s.pd, 0.5}, {&s.ar, 0.4}, {&s.ld, 0.7}, {&s.sn, 0.14}, {&s.fx, 0.4}, {&s.dl, 0.4}}, 260, 0.02); duck(s.rv, s.st, 0.3, 0.02, 0.1);
    mixInto(s.mix, s.dr, db(-3.8)); mixInto(s.mix, s.hh, db(-4.5)); mixInto(s.mix, s.sn, db(-2.0)); mixInto(s.mix, s.bs, db(-8.0)); mixInto(s.mix, s.pd, db(-8.5)); mixInto(s.mix, s.ar, db(-9.5)); mixInto(s.mix, s.ld, db(-8.5)); mixInto(s.mix, s.fx, db(-9.5)); mixInto(s.mix, s.dl, db(-11)); mixInto(s.mix, s.rv, db(-7.5));
    s.finish(path, 2.6, {{65, -0.5, 0.7, 0}, {330, -1.5, 0.8, 1}, {2800, 0.8, 0.7, 1}, {8000, 1.8, 0.7, 2}});
}

// =====================================================================================================================  07  CHARM
static void charm(const string& path) {
    Song s(118, 56, 0.54); const int root[4] = {35, 28, 33, 30};               // Bm7  E9  Amaj7  F#m7
    const vector<vector<int>> V = {{57, 62, 66, 71}, {56, 62, 66, 71}, {56, 61, 64, 71}, {57, 61, 64, 69}}; auto C = [](int b) { return b % 4; };
    Kick K; K.f0 = 165; K.f1 = 50; K.tp = 0.025; K.ta = 0.16; K.hold = 0.03; K.click = 0.3; K.drive = 1.1;
    for (int b = 0; b < 56; b++) {
        bool brk = b >= 24 && b < 32; if (!brk) for (int k = 0; k < 4; k++) s.K(s.T(b, k), 0.95, K);
        if (b >= 2) for (int k = 0; k < 4; k++) hat(s.hh, s.T(b, k + 0.5), brk ? 0.25 : 0.46, 0.13, 0.15); for (int q = 0; q < 16; q++) hat(s.hh, s.S(b, q), (q % 4 == 0 ? 0.22 : q % 2 ? 0.12 : 0.05) * (0.85 + 0.3 * rng.u()), 0.02, -0.25);
        if (b >= 4 && !brk) for (int k : {1, 3}) { clap(s.sn, s.T(b, k), 0.7, 0.12, 1350); snare(s.sn, s.T(b, k), 0.42, 0.75, 0.8, 0.075, 8500); s.st.push_back(s.T(b, k)); }
        if (b >= 8) { conga(s.hh, s.S(b, 2), 0.30, 230, 0.5, true); conga(s.hh, s.S(b, 5), 0.32, 172, 0.5); conga(s.hh, s.S(b, 8), 0.24, 230, 0.5); conga(s.hh, s.S(b, 11), 0.34, 172, 0.5); conga(s.hh, s.S(b, 14), 0.30, 230, 0.5, true); }
        if (b >= 16 && !brk) for (int q : {0, 3, 6, 10, 12}) metal(s.hh, s.S(b, q), 0.12, 562, 1.504, 0.7, 0.05, -0.5);                 // cowbell
        if (b % 8 == 7) for (int k = 0; k < 6; k++) tom(s.dr, s.T(b, 2.5) + k * s.s16, 0.42, 240 - 26 * k, -0.6 + 0.24 * k);
    }
    // octave bass with a walk into the next chord
    for (int b = 4; b < 54; b++) { if (b >= 24 && b < 28) continue; int r = root[C(b)], nx = root[C(b + 1)]; for (int q = 0; q < 8; q++) { int m = r + (q & 1 ? 12 : 0); if (q == 5) m = r + 7; if (q == 7) m = nx + (nx > r ? -2 : 2); ladderBass(s.bs, s.S(b, q * 2), s.bt * (q & 1 ? 0.24 : 0.4), m, q & 1 ? 0.75 : 0.95, 240, 0.4, 2.5, 0.11, 0.8, 0.6); } if (b & 1) ladderBass(s.bs, s.S(b, 9), s.bt * 0.18, r + 12, 0.5, 260, 0.4, 2.4, 0.08, 0.6, 0.6); }
    // guitar without a guitar: short, bright, muted
    Patch g; g.nosc = 2; g.det = 0.05; g.sq = 0.5; g.amp = {0.001, 0.07, 0.0, 0.05}; g.fil = {0.001, 0.05, 0.0, 0.05}; g.fc = 900; g.oct = 2.6; g.q = 1.6; g.width = 0.3; g.hp = 420; static const int gp[9] = {0, 2, 3, 6, 7, 10, 11, 13, 14}; for (int b = 8; b < 56; b++) { if (b >= 24 && b < 28) continue; for (int q : gp) { auto& v = V[C(b)]; D a = q % 4 == 2 ? 0.75 : 0.5; for (int k = 1; k < 4; k++) voice(s.ar, s.S(b, q) + 0.004 * k, s.s16 * 0.55, v[k], a, g, -0.45, -1, 1.0); } }
    // strings
    Patch st; st.nosc = 7; st.det = 0.15; st.width = 0.9; st.amp = {0.09, 1.5, 0.85, 0.35}; st.fil = {0.15, 1.5, 0.7, 0.35}; st.fc = 900; st.oct = 1.6; st.vib = 0.1; st.hp = 320; const Line M = {{78, 3}, {76, 1}, {74, 2}, {71, 2}, {73, 3}, {71, 1}, {69, 4}, {66, 2}, {69, 1}, {71, 1}, {74, 3}, {76, 1}, {73, 6}, {0, 2}}; for (int p : {16, 24, 32, 40}) { D x = 0; for (auto& e : M) { if (e.first) { voice(s.pd, s.T(p, x), e.second * s.bt * 0.96, e.first, 0.62, st, 0.2, -1, 1.1); voice(s.pd, s.T(p, x), e.second * s.bt * 0.96, e.first - 12, 0.4, st, -0.2, -1, 0.9); } x += e.second; } }
    for (int b = 0; b < 56; b++) { auto& v = V[C(b)]; D a = b < 8 ? 0.55 : 0.6; rhodesChord(s.pd, s.S(b, 0), s.bt * 0.8, v, a); rhodesChord(s.pd, s.S(b, 7), s.bt * 0.35, v, a * 0.8); rhodesChord(s.pd, s.S(b, 10), s.bt * 1.1, v, a * 0.9); }
    // talk box
    struct W { D x, len; int n; D a, b; }; const vector<W> w = {{0, 0.7, 66, 0, 2}, {0.75, 0.6, 69, 2, 3}, {1.5, 1.2, 71, 1, 4}, {4, 0.5, 71, 3, 2}, {4.5, 0.5, 69, 2, 1}, {5, 0.5, 66, 0, 2}, {5.75, 1.5, 64, 2, 0}, {8, 0.7, 64, 0, 2}, {8.75, 0.6, 66, 2, 4}, {9.5, 1.6, 69, 1, 2}, {12, 0.5, 69, 3, 3}, {12.75, 0.5, 71, 2, 4}, {13.5, 2.0, 73, 0, 2}}; for (int p : {12, 28, 36, 40, 44}) for (auto& q : w) { robot(s.ld, s.T(p, q.x), q.len * s.bt * 0.95, q.n - 12, 0.75, q.a, q.b, -2, 0.3); robot(s.ld, s.T(p, q.x), q.len * s.bt * 0.95, q.n, 0.4, q.a, q.b, -2, 0.5); }
    riser(s.fx, s.T(30, 0), 2 * s.bar - 0.02, 0.35, 400, 9500); for (int b : {8, 16, 32, 40, 48}) crash(s.fx, s.T(b, 0), 0.28, 1.1); crash(s.fx, s.T(32, 0), 0.24, 0.5, true);
    duck(s.bs, s.kt, 0.5, 0.02, 0.1); duck(s.pd, s.kt, 0.35, 0.02, 0.18); duck(s.ld, s.kt, 0.15, 0.02, 0.12);
    s.echo(0.75, 0.38, 0.6, {{&s.ld, 0.4}, {&s.ar, 0.15}}); s.space(1.1, 1.9, 6500, 0.55, {{&s.pd, 0.35}, {&s.ld, 0.4}, {&s.ar, 0.2}, {&s.sn, 0.35}, {&s.hh, 0.05}, {&s.fx, 0.4}, {&s.dl, 0.3}}, 260);
    mixInto(s.mix, s.dr, db(-4.8)); mixInto(s.mix, s.hh, db(-4.0)); mixInto(s.mix, s.sn, db(-5.0)); mixInto(s.mix, s.bs, db(-6.5)); mixInto(s.mix, s.pd, db(-8.5)); mixInto(s.mix, s.ar, db(-9.5)); mixInto(s.mix, s.ld, db(-6.0)); mixInto(s.mix, s.fx, db(-10)); mixInto(s.mix, s.dl, db(-11)); mixInto(s.mix, s.rv, db(-8.0));
    s.finish(path, 2.8, {{70, 0.5, 0.7, 0}, {380, -1.6, 0.8, 1}, {2600, 0.6, 0.7, 1}, {8500, 1.8, 0.7, 2}});
}

// =====================================================================================================================  08  GLUON
static void gluon(const string& path) {
    Song s(96, 48, 0.60); const int root[4] = {34, 30, 27, 29};                 // Bbm9  Gbmaj7  Ebm9  F7b9
    const vector<vector<int>> V = {{53, 56, 60, 61}, {53, 58, 61, 65}, {54, 58, 61, 65}, {51, 57, 60, 66}}; auto C = [](int b) { return b % 4; };
    Kick K; K.f0 = 145; K.f1 = 44; K.tp = 0.034; K.ta = 0.24; K.hold = 0.04; K.click = 0.24; K.drive = 2.2;
    for (int b = 0; b < 48; b++) {
        bool brk = b >= 24 && b < 32, first = b < 4; if (!brk) { s.K(s.S(b, 0), 1, K); s.K(s.S(b, 7), 0.72, K); s.K(s.S(b, 10), 0.88, K); if (b % 4 == 3) s.K(s.S(b, 15), 0.6, K); for (int q : {4, 12}) { snare(s.sn, s.S(b, q), 0.95, 0.95, 0.95, 0.15, 6800); clap(s.sn, s.S(b, q) + 0.012, 0.3, 0.1, 900); s.st.push_back(s.S(b, q)); } if (!first) for (int q : {6, 9, 15}) snare(s.sn, s.S(b, q), 0.12 + 0.08 * rng.u(), 0.6, 0.7, 0.05, 5500); }
        for (int q = 0; q < 16; q++) if (!first || q % 2 == 0) hat(s.hh, s.S(b, q), (q % 4 == 0 ? 0.30 : q % 2 == 0 ? 0.24 : 0.13) * (0.8 + 0.4 * rng.u()) * (brk ? 0.5 : 1), q == 10 && !brk ? 0.12 : 0.028, 0.2); if (b % 8 == 7) for (int k = 0; k < 5; k++) tom(s.dr, s.S(b, 11 + k), 0.5, 170 - 18 * k, -0.4 + 0.2 * k);
    }
    for (int b = 4; b < 46; b++) { if (b >= 24 && b < 28) continue; int r = root[C(b)]; ladderBass(s.bs, s.S(b, 0), s.bt * 1.3, r, 1, 150, 0.45, 2.0, 0.2, 1.0, 0.9); ladderBass(s.bs, s.S(b, 7), s.bt * 0.5, r + 12, 0.7, 170, 0.45, 2.2, 0.12, 0.9, 0.9); ladderBass(s.bs, s.S(b, 10), s.bt * 0.9, r, 0.9, 160, 0.45, 2.1, 0.16, 1.0, 0.9); if (b & 1) ladderBass(s.bs, s.S(b, 14), s.bt * 0.4, root[C(b + 1)] + 1, 0.7, 180, 0.45, 2.2, 0.12, 0.9, 0.9); }
    // big chord hits: good to scratch
    Patch hitp; hitp.nosc = 7; hitp.det = 0.16; hitp.sq = 0.2; hitp.sine = 0.3; hitp.width = 0.8; hitp.amp = {0.004, 0.5, 0.25, 0.3}; hitp.fil = {0.006, 0.4, 0.2, 0.3}; hitp.fc = 420; hitp.oct = 3.1; hitp.q = 0.9; hitp.hp = 170; hitp.bend = -1.2; hitp.bendT = 0.03; for (int b = 0; b < 48; b += 2) { if (b >= 24 && b < 32) continue; chord(s.pd, s.S(b, 0), s.bt * 0.7, V[C(b)], 1.0, hitp, b < 8 ? 0.8 : 1.2); if (b % 4 == 2) chord(s.pd, s.S(b + 1, 6), s.bt * 0.4, V[C(b + 1)], 0.8, hitp, 1.0); }
    Patch ch; ch.nosc = 7; ch.det = 0.2; ch.width = 1; ch.amp = {0.6, 2, 0.85, 1.0}; ch.fil = {0.9, 2, 0.7, 1}; ch.fc = 420; ch.oct = 1.5; ch.hp = 220; for (int b = 8; b < 47; b++) chord(s.ar, s.T(b, 0), s.bar * 0.98, V[C(b)], b >= 24 && b < 32 ? 0.9 : 0.5, ch);
    { const Line A = {{77, 0.75}, {73, 0.75}, {72, 0.5}, {68, 1}, {72, 1}, {70, 0.75}, {73, 0.75}, {77, 2.5}, {78, 0.75}, {77, 0.75}, {73, 0.5}, {70, 2}, {69, 0.75}, {72, 0.75}, {75, 0.5}, {78, 1}, {77, 1}}; for (int p = 8; p < 46; p += 4) { D x = 0; for (auto& e : A) { fm(s.ld, s.T(p, x), 2.2, e.first, p >= 24 && p < 32 ? 0.42 : 0.32, 3.01, 1.6, 0.7, 0.22, 0.4 * sin(x * 1.7)); x += e.second; } } }
    { const Line A = {{65, 3}, {61, 1}, {60, 4}, {61, 3}, {58, 1}, {57, 4}}; for (int p : {16, 24, 32, 36, 40}) { D x = 0; for (auto& e : A) { robot(s.ld, s.T(p, x), e.second * s.bt * 0.93, e.first - 12, 0.42, 0.2, 1.1, 0.4, 0.8); robot(s.ld, s.T(p, x), e.second * s.bt * 0.93, e.first, 0.25, 0.1, 0.8, 0.4, 0.9); x += e.second; } } }
    // dust on the record
    { Rng d(5); long k = 0; while (k < (long)s.n) { k += (long)(-log(max(1e-9, d.u())) * SR / 14); D a = 0.05 * pow(d.u(), 3) + 0.008; for (int j = 0; j < 40 && k + j < (long)s.n; j++) { D v = a * exp(-j / 7.0) * (d.b()); s.fx.add(k + j, v, v * (0.4 + 0.6 * d.u())); } } Svf h; h.set(900, 0.7); for (long i = 0; i < (long)s.n; i++) { h.run(d.b() * 0.006); s.fx.add(i, h.hp, h.hp * 0.9); } }
    for (int b : {8, 16, 32, 40}) crash(s.fx, s.T(b, 0), 0.24, 1.4); riser(s.fx, s.T(30, 0), 2 * s.bar - 0.02, 0.3, 200, 7000, 0.2); boom(s.fx, s.T(24, 0), 0.5, 90, 38, 1.1); crash(s.fx, s.T(32, 0), 0.24, 0.7, true); zap(s.fx, s.T(15, 3), 0.25, 60, 2500, 0.5, 0.4);
    duck(s.bs, s.kt, 0.45, 0.02, 0.12); duck(s.ar, s.kt, 0.4, 0.02, 0.25); drive(s.dr, 1.6); drive(s.sn, 1.3);
    s.echo(0.75, 0.5, 0.7, {{&s.ld, 0.5}, {&s.pd, 0.18}}, 3000); s.space(1.5, 3.0, 4600, 0.6, {{&s.ar, 0.5}, {&s.ld, 0.65}, {&s.pd, 0.35}, {&s.sn, 0.25}, {&s.fx, 0.25}, {&s.dl, 0.45}}, 230, 0.03);
    mixInto(s.mix, s.dr, db(-4.3)); mixInto(s.mix, s.hh, db(-4.5)); mixInto(s.mix, s.sn, db(-3.5)); mixInto(s.mix, s.bs, db(-6.5)); mixInto(s.mix, s.pd, db(-7.0)); mixInto(s.mix, s.ar, db(-9.5)); mixInto(s.mix, s.ld, db(-7.5)); mixInto(s.mix, s.fx, db(-6)); mixInto(s.mix, s.dl, db(-10)); mixInto(s.mix, s.rv, db(-7.0));
    s.finish(path, 3.0, {{70, 0, 0.7, 0}, {350, -1.6, 0.8, 1}, {2600, 1.2, 0.7, 1}, {8000, 2.6, 0.7, 2}});
}

int main(int argc, char** argv) {
    if (argc < 2) { printf("usage: %s <output folder> [1-8]\n", argv[0]); return 1; }
    const string d = string(argv[1]) + "/"; const int only = argc > 2 ? atoi(argv[2]) : 0;
    struct { const char* name; void (*f)(const string&); } t[8] = {{"01 Hadron", hadron}, {"02 Boson", boson}, {"03 Strange Quark", quark}, {"04 Antimatter", antimatter}, {"05 Neutrino", neutrino}, {"06 Muon", muon}, {"07 Charm", charm}, {"08 Gluon", gluon}};
    for (int i = 0; i < 8; i++) if (!only || only == i + 1) { printf("%s\n", t[i].name); rng = Rng(1000 + 77 * i); t[i].f(d + t[i].name + ".wav"); }
    return 0;
}
