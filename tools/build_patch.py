"""Builds collider.maxpat (Max 9) from the sound modules in ../source.

Run:  python3 tools/build_patch.py          (Python 3, no packages)
Note: this OVERWRITES ../collider.maxpat. If you have edited the patch in Max, save it under another name first.
"""
import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
APP = {"major": 9, "minor": 1, "revision": 5, "architecture": "x64", "modernui": 1}
INK, DIM, ACC = [0.90, 0.94, 0.98, 1.0], [0.62, 0.65, 0.68, 1.0], [0.72, 1.0, 0.16, 1.0]


class Patch:
    def __init__(self):
        self.boxes, self.lines, self.n = [], [], 0

    def box(self, maxclass, text, x, y, w, h=22, ins=1, outs=0, types=None, **kw):
        self.n += 1
        b = {"id": f"obj-{self.n}", "maxclass": maxclass, "numinlets": ins, "numoutlets": outs, "patching_rect": [float(x), float(y), float(w), float(h)]}
        if outs:
            b["outlettype"] = types or [""] * outs
        if text is not None:
            b["text"] = text
        b.update(kw)
        self.boxes.append({"box": b})
        return b["id"]

    def obj(self, text, x, y, w=None, ins=1, outs=1, types=None, **kw):
        return self.box("newobj", text, x, y, w or max(44, 6.6 * len(text) + 16), 22, ins, outs, types, **kw)

    def msg(self, text, x, y, w=None):
        return self.box("message", text, x, y, w or max(32, 6.6 * len(text) + 14), 22, 2, 1)

    def note(self, text, x, y, w, size=12.0, color=DIM, bold=False):
        n = text.count("\n") + 1
        return self.box("comment", text, x, y, w, n * size * 1.36 + 7, 1, 0, fontsize=size, textcolor=color, linecount=n, **({"fontface": 1} if bold else {}))

    def area(self, x, y, w, h, title):
        self.box("panel", None, x, y, w, h, 1, 0, bgcolor=[0.105, 0.112, 0.120, 1.0], border=1, bordercolor=[0.23, 0.26, 0.25, 1.0], rounded=8, mode=0, background=1)
        self.note(title, x + 12, y + 8, 420, 13.0, ACC, True)

    def con(self, a, o, b, i=0):
        self.lines.append({"patchline": {"source": [a, o], "destination": [b, i]}})

    def patcher(self, rect, cls="box", **kw):
        return dict({"fileversion": 1, "appversion": APP, "classnamespace": cls, "rect": rect, "gridsize": [15.0, 15.0], "boxes": self.boxes, "lines": self.lines}, **kw)

    def gen(self, name, nin, nout, x, y, w):
        code = open(os.path.join(ROOT, "source", name + ".genexpr"), encoding="utf-8").read()
        s = Patch()
        cb = s.box("codebox", None, 30, 70, 1100, 700, nin, nout, code=code, fontface=0, fontname="<Monospaced>", fontsize=12.0)
        for k in range(nin):
            s.con(s.obj(f"in {k + 1}", 30 + k * 70, 25, 45, 0, 1), 0, cb, k)
        for k in range(nout):
            s.con(cb, k, s.obj(f"out {k + 1}", 30 + k * 70, 790, 50, 1, 0), 0)
        return self.obj(f"gen~ @title {name}", x, y, w, nin, nout, ["signal"] * nout, patcher=s.patcher([80.0, 80.0, 1170.0, 880.0], "dsp.gen"))


SLAB = "@type float16 @rectangle 0"


def bloom():
    """Six halvings of the picture and back up again: a wide, soft glow."""
    s = Patch()
    s.note("BLOOM: the bright parts of the picture are shrunk six times, then blurred and added on the way back up.", 20, 8, 760, color=INK)
    ins = [s.box("inlet", None, 30 + 150 * i, 40, 30, 30, 0, 1, comment=c) for i, c in enumerate(("scene", "particle tracks", "interface"))]
    down, up = [], []
    for i in range(6):
        down.append(s.obj(f"jit.gl.slab co @file co_bloom_down.jxs {SLAB} @inputs 3 @dimscale 0.5 0.5" + (" @param uFirst 1." if i == 0 else ""), 30, 90 + i * 60, 560, 3, 2))
        if i < 5:
            up.append(s.obj(f"jit.gl.slab co @file co_bloom_up.jxs {SLAB} @dimscale 2 2", 640, 90 + i * 60 + 28, 440, 2, 2))
    for i in range(3):
        s.con(ins[i], 0, down[0], i)
    for i in range(5):
        t = s.obj("t l l", 30, 90 + i * 60 + 28, 60, 1, 2)
        s.con(down[i], 0, t)
        s.con(t, 0, down[i + 1], 0)
        s.con(t, 1, up[i], 1)
    s.con(down[5], 0, up[4], 0)
    for i in range(4, 0, -1):
        s.con(up[i], 0, up[i - 1], 0)
    o = s.box("outlet", None, 640, 60, 30, 30, 1, 0, comment="glow")
    s.con(up[0], 0, o)
    return s.patcher([120.0, 120.0, 1120.0, 520.0])


def build():
    p = Patch()
    # ------------------------------------------------------------------ player (presentation mode): a drop area and the picture
    full_rect = [0.0, 0.0, 1280.0, 720.0]
    drop = p.box("dropfile", None, 1330, 108, 110, 34, 1, 2, ["", ""], presentation=1, presentation_rect=full_rect, border=0.0, bordercolor=[0, 0, 0, 0], ignoreclick=1)
    view = p.box("jit.pwindow", None, 1130, 700, 320, 180, 1, 2, ["jit_matrix", ""], presentation=1, presentation_rect=full_rect, name="co_view", idlemouse=1, border=0.0, sync=1)
    p.note("COLLIDER", 24, 10, 300, 26.0, ACC, True)
    p.note("A DJ made of dice. This is the engine room.\nCmd-Alt-E (Ctrl-Alt-E on Windows) switches between this view and the player.", 184, 12, 660, 12.0, INK)

    # ------------------------------------------------------------------ 1 control
    p.area(20, 62, 1440, 178, "1  CONTROL")
    r, rb = p.obj("r collider", 40, 112, 74, 0, 1), p.obj("r co_back", 130, 112, 74, 0, 1)
    ky, ac = p.obj("key", 240, 112, 44, 0, 4, ["int"] * 4), p.obj("active", 360, 112, 50, 0, 1, ["int"])
    q1, k1, k3 = p.obj("pack 0 0", 240, 136, 60, 2, 1), p.obj("prepend key", 240, 158, 90), p.obj("prepend active", 360, 142, 108)      # character and place of the key
    p.note("Any message to [send collider] works like a button: play, dice, next, dice scratch, chaos 0.8, run 4821 ...\n(full list at the top of collider.js). So a sensor, a MIDI controller or OSC can be the DJ.", 500, 106, 640)
    p.note("files dropped on\nthe picture", 1226, 106, 104)
    ad = p.obj("prepend add", 1330, 146, 90)
    js = p.obj("v8 collider.js", 40, 182, 1400, 3, 8)
    rf, rm = p.obj("r co_frame", 740, 148, 82, 0, 1), p.obj("r co_mouse", 1230, 148, 84, 0, 1)
    p.con(ky, 0, q1, 0)
    p.con(ky, 1, q1, 1)
    for a, b in ((q1, k1), (ac, k3), (drop, ad)):
        p.con(a, 0, b)
    for a in (r, rb, k1, k3, ad):
        p.con(a, 0, js, 0)
    p.con(rf, 0, js, 1)
    p.con(rm, 0, js, 2)
    for k, n in enumerate(("buffer_a", "buffer_b", "scene", "final", "textures", "tracks", "window", "audio")):
        p.con(js, k, p.obj(f"s co_{n}", min(40 + k * 1390 / 7.0, 1350), 208, 92, 1, 0))

    # ------------------------------------------------------------------ 2 sound
    p.area(20, 254, 560, 640, "2  SOUND")
    ba, bb = p.obj("buffer~ co_a 1000 2", 40, 326, 130, 1, 2, ["float", "bang"]), p.obj("buffer~ co_b 1000 2", 200, 326, 130, 1, 2, ["float", "bang"])
    m0, m1, sb = p.msg("loaded 0", 151, 356, 64), p.msg("loaded 1", 311, 356, 64), p.obj("s co_back", 200, 388, 76, 1, 0)
    p.con(p.obj("r co_buffer_a", 40, 298, 92, 0, 1), 0, ba)
    p.con(p.obj("r co_buffer_b", 200, 298, 92, 0, 1), 0, bb)
    for a, b in ((ba, m0), (bb, m1)):
        p.con(a, 1, b)
        p.con(b, 0, sb)
    p.note("two records: one plays, the other\nis read while it waits", 372, 298, 200)
    decks, master = p.gen("decks", 1, 8, 40, 440, 240), p.gen("master", 8, 4, 40, 500, 240)
    for k in range(8):
        p.con(decks, k, master, k)
    p.note("One clock in beats. The needle is a function of it, so\ntwo records are always in step, also during a scratch.", 300, 434, 275)
    p.note("echo, riser, impact, space, limiter, volume", 300, 502, 270)
    p.note("orders for the engine (co_ctl) and what the picture sees (co_tap).\nThe list is at the top of source/decks.genexpr. jam_clock: tempo and\nkey for HOLOCHORD, the keyboard, if it is open too.", 40, 548, 440)
    for k, (n, size) in enumerate((("co_ctl", 128), ("co_tap", 80), ("jam_clock", 16))):
        p.obj(f"buffer~ {n} @samps {size}", 40 + 178 * k, 612, 170, 1, 2, ["float", "bang"])
    ra, on = p.obj("route on rec", 40, 690, 90, 1, 3), p.msg("start", 40, 722, 84)
    dac, rec = p.obj("dac~ 1 2", 40, 790, 70, 2, 0), p.obj("sfrecord~ 2", 180, 790, 84, 2, 1, ["signal"])
    p.note("REC writes the show to recordings/", 280, 792, 260)
    p.con(p.obj("r co_audio", 40, 660, 80, 0, 1), 0, ra)
    p.con(ra, 0, on)
    p.con(ra, 1, rec)
    p.con(on, 0, dac)
    for a, o, b, i in ((master, 0, dac, 0), (master, 1, dac, 1), (master, 2, rec, 0), (master, 3, rec, 1)):
        p.con(a, o, b, i)

    # ------------------------------------------------------------------ 3 picture
    p.area(600, 254, 860, 400, "3  PICTURE")
    tx = p.obj("route draw mapa mapb hud panel label picture", 620, 326, 330, 1, 8)
    p.con(p.obj("r co_textures", 620, 296, 92, 0, 1), 0, tx)
    T = "jit.gl.texture co @rectangle 0"
    ta, tb, th, tp_, tl = [p.obj(f"{T} @name co_{n} {a}", 990, 296 + 28 * k, 460, 1, 2) for k, (n, a) in enumerate((("mapa", "@type float32 @filter linear linear @wrap repeat clampedge"), ("mapb", "@type float32 @filter linear linear @wrap repeat clampedge"), ("hud", "@type char"), ("panel", "@type char"), ("label", "@type char")))]
    for k, t in enumerate((ta, tb, th, tp_, tl)):
        p.con(tx, k + 1, t)
    node = p.obj("jit.gl.node co @name co_tracks_node @capture 1 @type float16 @adapt 0 @dim 2560 1440 @erase_color 0 0 0 0", 620, 394, 420, 1, 3)
    p.boxes[-1]["box"]["patching_rect"][3] = 36.0
    mesh = p.obj("jit.gl.mesh co_tracks_node @draw_mode tri_grid @lighting_enable 0 @blend_enable 1 @blend_mode 1 1 @depth_enable 0 @transform_reset 2 @auto_normals 0 @color 1 1 1 1", 620, 470, 420, 9, 2)
    p.boxes[-1]["box"]["patching_rect"][3] = 36.0
    rk = p.obj("route size points colors", 720, 440, 160, 1, 4)
    p.con(p.obj("r co_tracks", 620, 440, 82, 0, 1), 0, rk)
    p.con(rk, 0, node)
    p.con(rk, 1, mesh, 0)
    p.con(rk, 2, mesh, 3)
    p.note("collisions: particle tracks, drawn off screen", 1060, 480, 300)
    scene = p.obj(f"jit.gl.slab co @file co_scene.jxs @inputs 2 @adapt 0 @dim 2560 1440 {SLAB}", 620, 530, 500, 2, 2)
    p.con(p.obj("r co_scene", 1140, 530, 78, 0, 1), 0, scene)
    bl = p.obj("p bloom", 760, 576, 70, 3, 1, patcher=bloom())
    fin = p.obj("jit.gl.slab co @file co_final.jxs @inputs 6 @adapt 0 @dim 2560 1440 @type char @rectangle 0", 620, 616, 560, 6, 2)
    p.con(p.obj("r co_final", 1200, 616, 78, 0, 1), 0, fin)
    ts, out = p.obj("t l l", 620, 576, 60, 1, 2), p.obj("s co_picture", 1300, 616, 84, 1, 0)
    for a, o, b, i in ((tx, 0, scene, 0), (tb, 0, scene, 1), (node, 0, bl, 1), (node, 0, fin, 2), (th, 0, bl, 2), (th, 0, fin, 3), (tp_, 0, fin, 4), (tl, 0, fin, 5), (scene, 0, ts, 0), (ts, 1, fin, 1), (ts, 0, bl, 0), (bl, 0, fin, 0), (fin, 0, out, 0)):
        p.con(a, o, b, i)

    # ------------------------------------------------------------------ 4 window
    p.area(600, 668, 860, 226, "4  WINDOW")
    p.con(p.obj("r co_picture", 1130, 676, 84, 0, 1), 0, view)
    p.con(view, 1, p.obj("s co_mouse", 1366, 676, 84, 1, 0))
    rv = p.obj("route view full open screen clean", 620, 730, 240, 1, 6)
    p.con(p.obj("r co_window", 620, 702, 86, 0, 1), 0, rv)
    sfu, svr = p.obj("s co_full_window", 620, 762, 112, 1, 0), p.obj("s co_view_rect", 620, 792, 100, 1, 0)
    p.con(rv, 0, view)
    p.con(rv, 0, svr)
    p.con(p.obj("r co_view_rect", 1120, 106, 98, 0, 1), 0, drop)
    od, po = p.obj("opendialog sound", 744, 762, 108, 1, 2), p.obj("prepend add", 744, 792, 84)
    ss, ps = p.obj("screensize", 866, 762, 74, 1, 2), p.obj("prepend screen", 866, 792, 98)
    cl, tp = p.msg("clean", 976, 762, 46), p.obj("thispatcher", 976, 792, 80, 1, 2)
    sb2 = p.obj("s co_back", 800, 822, 76, 1, 0)
    for a, o, b, i in ((rv, 1, sfu, 0), (rv, 2, od, 0), (rv, 3, ss, 0), (rv, 4, cl, 0), (cl, 0, tp, 0), (od, 0, po, 0), (po, 0, sb2, 0), (ss, 0, ps, 0), (ps, 0, sb2, 0)):
        p.con(a, o, b, i)
    # save a picture: let one frame through to a matrix, then write it to disk
    rps, reg, zl = p.obj("r co_save", 1040, 702, 72, 0, 1), p.obj("t b s", 1040, 730, 60, 1, 2, ["bang", ""]), p.obj("zl reg", 1070, 822, 56, 2, 2)
    p.con(tx, 6, p.obj("s co_save", 1190, 576, 72, 1, 0))
    tb2, dl, tz = p.obj("t b 1", 1066, 762, 50, 1, 2, ["bang", "int"]), p.obj("delay 200", 1066, 792, 60, 2, 1, ["bang"]), p.obj("t b 0", 1000, 822, 60, 1, 2, ["bang", "int"])
    pg, rp = p.obj("gate", 910, 850, 60, 2, 1), p.obj("r co_picture", 810, 850, 84, 0, 1)
    ex, pm = p.msg("exportimage $1 png", 990, 850, 130), p.obj("jit.matrix 4 char 1280 720 @adapt 1", 620, 866, 180, 1, 2)
    for a, o, b, i in ((rps, 0, reg, 0), (reg, 1, zl, 1), (reg, 0, tb2, 0), (tb2, 1, pg, 0), (tb2, 0, dl, 0), (dl, 0, tz, 0), (tz, 1, pg, 0), (tz, 0, zl, 0), (zl, 0, ex, 0), (ex, 0, pm, 0), (rp, 0, pg, 1), (pg, 0, pm, 0)):
        p.con(a, o, b, i)

    # ------------------------------------------------------------------ 5 3D engine, full screen
    p.area(20, 908, 1440, 116, "5  3D ENGINE AND FULL SCREEN")
    world = p.obj("jit.world co @enable 1 @visible 0 @displaylink 1 @sync 1 @erase_color 0 0 0 1", 40, 948, 440, 1, 3)
    p.con(world, 1, p.obj("s co_frame", 253, 984, 82, 1, 0))
    p.note("draws off screen and sends one\nbang before every frame", 345, 976, 210)
    rfu, rfp = p.obj("r co_full_window", 620, 948, 110, 0, 1), p.obj("r co_picture", 830, 948, 84, 0, 1)
    rfw, fg = p.obj("route visible", 740, 948, 80, 1, 2), p.obj("gate", 740, 984, 109, 2, 1)
    full = p.obj("jit.world co_full @enable 0 @visible 0 @fsmenubar 0 @esc_fullscreen 0 @size 640 360", 930, 984, 510, 1, 3)
    for a, o, b, i in ((rfu, 0, rfw, 0), (rfu, 0, full, 0), (rfw, 0, fg, 0), (rfp, 0, fg, 1), (fg, 0, full, 0)):
        p.con(a, o, b, i)
    p.con(full, 2, p.obj("s co_mouse", 1356, 948, 84, 1, 0))
    p.note("full screen has a window of its own", 930, 950, 230)

    p.boxes = [q for q in p.boxes if q["box"]["maxclass"] != "panel"] + [q for q in p.boxes if q["box"]["maxclass"] == "panel"]      # panels behind everything
    top = p.patcher([60.0, 80.0, 1280.0, 720.0], openinpresentation=1, toolbarvisible=0, enablehscroll=1, enablevscroll=1, statusbarvisible=0,
                    default_fontsize=12.0, title="COLLIDER", bgcolor=[0.0, 0.0, 0.0, 1.0], editing_bgcolor=[0.055, 0.06, 0.065, 1.0], locked_bgcolor=[0.0, 0.0, 0.0, 1.0],
                    description="COLLIDER - a random DJ", digest="A DJ made of dice: random records, random mixes, always on the beat")
    path = os.path.join(ROOT, "collider.maxpat")
    json.dump({"patcher": top}, open(path, "w", encoding="utf-8"), indent=1, ensure_ascii=False)
    print("wrote", path, len(p.boxes), "objects")


if __name__ == "__main__":
    build()
