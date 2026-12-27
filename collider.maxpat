{
 "patcher": {
  "fileversion": 1,
  "appversion": {
   "major": 9,
   "minor": 1,
   "revision": 5,
   "architecture": "x64",
   "modernui": 1
  },
  "classnamespace": "box",
  "rect": [
   60.0,
   80.0,
   1280.0,
   720.0
  ],
  "gridsize": [
   15.0,
   15.0
  ],
  "boxes": [
   {
    "box": {
     "id": "obj-1",
     "maxclass": "dropfile",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      1330.0,
      108.0,
      110.0,
      34.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "presentation": 1,
     "presentation_rect": [
      0.0,
      0.0,
      1280.0,
      720.0
     ],
     "border": 0.0,
     "bordercolor": [
      0,
      0,
      0,
      0
     ],
     "ignoreclick": 1
    }
   },
   {
    "box": {
     "id": "obj-2",
     "maxclass": "jit.pwindow",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      1130.0,
      700.0,
      320.0,
      180.0
     ],
     "outlettype": [
      "jit_matrix",
      ""
     ],
     "presentation": 1,
     "presentation_rect": [
      0.0,
      0.0,
      1280.0,
      720.0
     ],
     "name": "co_view",
     "idlemouse": 1,
     "border": 0.0,
     "sync": 1
    }
   },
   {
    "box": {
     "id": "obj-3",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      24.0,
      10.0,
      300.0,
      42.36
     ],
     "text": "COLLIDER",
     "fontsize": 26.0,
     "textcolor": [
      0.72,
      1.0,
      0.16,
      1.0
     ],
     "linecount": 1,
     "fontface": 1
    }
   },
   {
    "box": {
     "id": "obj-4",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      184.0,
      12.0,
      660.0,
      39.64
     ],
     "text": "A DJ made of dice. This is the engine room.\nCmd-Alt-E (Ctrl-Alt-E on Windows) switches between this view and the player.",
     "fontsize": 12.0,
     "textcolor": [
      0.9,
      0.94,
      0.98,
      1.0
     ],
     "linecount": 2
    }
   },
   {
    "box": {
     "id": "obj-6",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      32.0,
      70.0,
      420.0,
      24.68
     ],
     "text": "1  CONTROL",
     "fontsize": 13.0,
     "textcolor": [
      0.72,
      1.0,
      0.16,
      1.0
     ],
     "linecount": 1,
     "fontface": 1
    }
   },
   {
    "box": {
     "id": "obj-7",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      40.0,
      112.0,
      74.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r collider"
    }
   },
   {
    "box": {
     "id": "obj-8",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      130.0,
      112.0,
      74.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_back"
    }
   },
   {
    "box": {
     "id": "obj-9",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 4,
     "patching_rect": [
      240.0,
      112.0,
      44.0,
      22.0
     ],
     "outlettype": [
      "int",
      "int",
      "int",
      "int"
     ],
     "text": "key"
    }
   },
   {
    "box": {
     "id": "obj-10",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      360.0,
      112.0,
      50.0,
      22.0
     ],
     "outlettype": [
      "int"
     ],
     "text": "active"
    }
   },
   {
    "box": {
     "id": "obj-11",
     "maxclass": "newobj",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      240.0,
      136.0,
      60.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "pack 0 0"
    }
   },
   {
    "box": {
     "id": "obj-12",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 1,
     "patching_rect": [
      240.0,
      158.0,
      90.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "prepend key"
    }
   },
   {
    "box": {
     "id": "obj-13",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 1,
     "patching_rect": [
      360.0,
      142.0,
      108.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "prepend active"
    }
   },
   {
    "box": {
     "id": "obj-14",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      500.0,
      106.0,
      640.0,
      39.64
     ],
     "text": "Any message to [send collider] works like a button: play, dice, next, dice scratch, chaos 0.8, run 4821 ...\n(full list at the top of collider.js). So a sensor, a MIDI controller or OSC can be the DJ.",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 2
    }
   },
   {
    "box": {
     "id": "obj-15",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1226.0,
      106.0,
      104.0,
      39.64
     ],
     "text": "files dropped on\nthe picture",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 2
    }
   },
   {
    "box": {
     "id": "obj-16",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 1,
     "patching_rect": [
      1330.0,
      146.0,
      90.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "prepend add"
    }
   },
   {
    "box": {
     "id": "obj-17",
     "maxclass": "newobj",
     "numinlets": 3,
     "numoutlets": 8,
     "patching_rect": [
      40.0,
      182.0,
      1400.0,
      22.0
     ],
     "outlettype": [
      "",
      "",
      "",
      "",
      "",
      "",
      "",
      ""
     ],
     "text": "v8 collider.js"
    }
   },
   {
    "box": {
     "id": "obj-18",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      740.0,
      148.0,
      82.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_frame"
    }
   },
   {
    "box": {
     "id": "obj-19",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      1230.0,
      148.0,
      84.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_mouse"
    }
   },
   {
    "box": {
     "id": "obj-20",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      40.0,
      208.0,
      92.0,
      22.0
     ],
     "text": "s co_buffer_a"
    }
   },
   {
    "box": {
     "id": "obj-21",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      238.57142857142858,
      208.0,
      92.0,
      22.0
     ],
     "text": "s co_buffer_b"
    }
   },
   {
    "box": {
     "id": "obj-22",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      437.14285714285717,
      208.0,
      92.0,
      22.0
     ],
     "text": "s co_scene"
    }
   },
   {
    "box": {
     "id": "obj-23",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      635.7142857142857,
      208.0,
      92.0,
      22.0
     ],
     "text": "s co_final"
    }
   },
   {
    "box": {
     "id": "obj-24",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      834.2857142857143,
      208.0,
      92.0,
      22.0
     ],
     "text": "s co_textures"
    }
   },
   {
    "box": {
     "id": "obj-25",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1032.857142857143,
      208.0,
      92.0,
      22.0
     ],
     "text": "s co_tracks"
    }
   },
   {
    "box": {
     "id": "obj-26",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1231.4285714285713,
      208.0,
      92.0,
      22.0
     ],
     "text": "s co_window"
    }
   },
   {
    "box": {
     "id": "obj-27",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1350.0,
      208.0,
      92.0,
      22.0
     ],
     "text": "s co_audio"
    }
   },
   {
    "box": {
     "id": "obj-29",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      32.0,
      262.0,
      420.0,
      24.68
     ],
     "text": "2  SOUND",
     "fontsize": 13.0,
     "textcolor": [
      0.72,
      1.0,
      0.16,
      1.0
     ],
     "linecount": 1,
     "fontface": 1
    }
   },
   {
    "box": {
     "id": "obj-30",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      40.0,
      326.0,
      130.0,
      22.0
     ],
     "outlettype": [
      "float",
      "bang"
     ],
     "text": "buffer~ co_a 1000 2"
    }
   },
   {
    "box": {
     "id": "obj-31",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      200.0,
      326.0,
      130.0,
      22.0
     ],
     "outlettype": [
      "float",
      "bang"
     ],
     "text": "buffer~ co_b 1000 2"
    }
   },
   {
    "box": {
     "id": "obj-32",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      151.0,
      356.0,
      64.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "loaded 0"
    }
   },
   {
    "box": {
     "id": "obj-33",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      311.0,
      356.0,
      64.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "loaded 1"
    }
   },
   {
    "box": {
     "id": "obj-34",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      200.0,
      388.0,
      76.0,
      22.0
     ],
     "text": "s co_back"
    }
   },
   {
    "box": {
     "id": "obj-35",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      40.0,
      298.0,
      92.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_buffer_a"
    }
   },
   {
    "box": {
     "id": "obj-36",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      200.0,
      298.0,
      92.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_buffer_b"
    }
   },
   {
    "box": {
     "id": "obj-37",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      372.0,
      298.0,
      200.0,
      39.64
     ],
     "text": "two records: one plays, the other\nis read while it waits",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 2
    }
   },
   {
    "box": {
     "id": "obj-38",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 8,
     "patching_rect": [
      40.0,
      440.0,
      240.0,
      22.0
     ],
     "outlettype": [
      "signal",
      "signal",
      "signal",
      "signal",
      "signal",
      "signal",
      "signal",
      "signal"
     ],
     "text": "gen~ @title decks",
     "patcher": {
      "fileversion": 1,
      "appversion": {
       "major": 9,
       "minor": 1,
       "revision": 5,
       "architecture": "x64",
       "modernui": 1
      },
      "classnamespace": "dsp.gen",
      "rect": [
       80.0,
       80.0,
       1170.0,
       880.0
      ],
      "gridsize": [
       15.0,
       15.0
      ],
      "boxes": [
       {
        "box": {
         "id": "obj-1",
         "maxclass": "codebox",
         "numinlets": 1,
         "numoutlets": 8,
         "patching_rect": [
          30.0,
          70.0,
          1100.0,
          700.0
         ],
         "outlettype": [
          "",
          "",
          "",
          "",
          "",
          "",
          "",
          ""
         ],
         "code": "// DECKS  -  two record players that cannot lose the beat.\n//\n// There is one clock, counted in beats. The place of the needle is a function of that clock: position = offset + (beat - start) * samples per beat.\n// So two records are always in step, whatever the tempo does. Scratches, rolls, reverse, back-spins are other functions of the same clock;\n// underneath them the record keeps running (slip mode), and when a move ends the music is where it would have been.\n//\n//   buffer~ co_a, co_b   the two records          buffer~ co_ctl   orders from collider.js (list below)          buffer~ co_tap   what the picture sees\n//\n// co_ctl, deck d at d * 40:   0 on | 1 samples per beat | 2 offset of beat 0 | 3 clock beat at which its beat 0 lies | 4 gain | 5 bass cut 0..1 | 6 filter -1 low-pass .. 1 high-pass | 7 echo send\n//    move: 8 kind | 9 start (clock beat) | 10 length | 11 argument | 12 anchor (beat of the record) | 13 changes with every new move\n//    hand on the record: 14 touch | 15 place (beat of the record)      jump: 16 new value for 3 | 17 when | 18 changes with every jump\n// co_ctl, both:   100 run | 101 tempo | 102 next tempo | 103 when | 104 id | 105-108 crossfader from, to, when, length | 109 id\n// kinds of moves: 1 roll (argument = loop in beats, 0 = getting shorter)  2 reverse  3 back-spin  4 brake  5 scratch (argument = four digits, one pattern per beat)  6 gate (argument = steps per beat)\n//\n// out1/out2 = deck A, out3/out4 = deck B (after filter and fader), out5/out6 = echo send, out7 = beat, out8 = tempo\ntri(x) { p = x - floor(x); return p < 0.5 ? 2*p : 2 - 2*p; }\nstroke(kind, x) {                                // where the hand is during a scratch, 0..1; x = beats\n\ty = 0.5 - 0.5*cos(twopi*2*x);                // 1 baby: forward, back\n\tif (kind == 2) { y = tri(2*x); }             // 2 chirp\n\tif (kind == 3) { y = 1.3*tri(x); }           // 3 transformer: a slow drag, cut up by the fader\n\tif (kind == 4) { y = tri(2*x); }             // 4 flare\n\tif (kind == 5) { y = 0.35 + 0.22*sin(twopi*7*x); }                                   // 5 scribble\n\tif (kind == 6) { q = x*2 - floor(x*2); y = q < 0.25 ? 2*q : (q < 0.375 ? 0.5 : (q < 0.625 ? 0.5 + 2*(q - 0.375) : 1 - (q - 0.625)/0.375)); }   // 6 tear: forward in two pushes\n\tif (kind == 7) { y = tri(4*x); }             // 7 double time\n\treturn y;\n}\ncuts(kind, x) {                                  // what the other hand does with the fader, 0 or 1\n\tg = 1;\n\tif (kind == 2) { q = x*4 - floor(x*4); g = q > 0.10 && q < 0.86; }\n\tif (kind == 3) { q = x*8 - floor(x*8); g = q < 0.55; }\n\tif (kind == 4) { q = x*4 - floor(x*4); g = (q > 0.30 && q < 0.38) || (q > 0.62 && q < 0.70) ? 0 : 1; }\n\tif (kind == 7) { q = x*8 - floor(x*8); g = q < 0.8; }\n\treturn g;\n}\nBuffer bufa(\"co_a\");\nBuffer bufb(\"co_b\");\nBuffer ctl(\"co_ctl\");\nBuffer tap(\"co_tap\");\nBuffer jam(\"jam_clock\");\n\nHistory beat(0); History bpm(124); History runs(0); History bpmid(0); History xid(0); History xpos(0); History xfrom(0); History xto(0); History xat(0); History xlen(1); History bpmto(124); History bpmwhen(0); History bpmwait(0);\nHistory tick(0); History clock(0); History started(0);\nData b0(2); Data jid(2); Data jwait(2); Data jto(2); Data jat(2);                       // start of the record on the clock, waiting jumps\nData fk(2); Data fat(2); Data flen(2); Data farg(2); Data fpos(2); Data fid(2); Data fnk(2); Data fnat(2); Data fnlen(2); Data fnarg(2); Data fnpos(2); Data fwait(2);   // the move that runs, the move that waits\nData hold(2); Data hp(2); Data hv(2); Data wasp(2); Data blend(2); Data oldp(2); Data oldv(2);     // hand, place of the needle, small cross-fade after a leap\nData gl(2); Data gg(2); Data lc(2); Data cf(2); Data sd(2); Data on(2);                 // smoothed controls\nData fs(2, 32); Data co(2, 12); Data env(2, 8);                                         // filters, coefficients, meters\n\nclock = clock + 1;\nk1 = 1 - exp(-1/(0.0012*samplerate)); k2 = 1 - exp(-1/(0.012*samplerate)); k3 = 1 - exp(-1/(0.030*samplerate));\n\n// ------------------------------------------------------------------------------------------------ the clock\nrun = peek(ctl, 100); runs = runs + (run - runs)*(run > runs ? 1 - exp(-1/(0.10*samplerate)) : 1 - exp(-1/(0.28*samplerate))); runs = abs(run - runs) < 0.0008 ? run : runs;\nu0 = peek(ctl, 101); if (started < 1 && u0 > 20) { bpm = u0; started = 1; }\nid = peek(ctl, 104); if (id != bpmid) { bpmid = id; bpmto = peek(ctl, 102); bpmwhen = peek(ctl, 103); bpmwait = 1; }\nif (bpmwait > 0 && beat >= bpmwhen) { bpm = bpmto; bpmwait = 0; }                       // a new tempo on the beat\ntarget = max(peek(ctl, 101), 20); if (bpmwait < 1) { bpm = bpm + clamp(target - bpm, -0.6/samplerate, 0.6/samplerate); }           // otherwise it glides, 0.6 BPM per second\nbeat = beat + runs*bpm/60/samplerate;\nid = peek(ctl, 109); if (id != xid) { xid = id; xfrom = peek(ctl, 105); xto = peek(ctl, 106); xat = peek(ctl, 107); xlen = peek(ctl, 108); }\nxx = clamp((beat - xat)/max(xlen, 0.002), 0, 1); xw = beat < xat ? xfrom : xfrom + (xto - xfrom)*xx; xpos = xpos + (xw - xpos)*k1;\n\noutal = 0; outar = 0; outbl = 0; outbr = 0; sendl = 0; sendr = 0;\ntick = tick >= 31 ? 0 : tick + 1;\nfor (d = 0; d < 2; d += 1) {\n\tb = d*40;\n\tspb = peek(ctl, b + 1); off = peek(ctl, b + 2);\n\t// orders\n\tid = peek(ctl, b + 18); was = peek(jid, d); if (id != was) { poke(jid, id, d); u = peek(ctl, b + 16); poke(jto, u, d); u = peek(ctl, b + 17); poke(jat, u, d); poke(jwait, 1, d); }\n\tid = peek(ctl, b + 13); was = peek(fid, d); if (id != was) { poke(fid, id, d); u = peek(ctl, b + 8); poke(fnk, u, d); u = peek(ctl, b + 9); poke(fnat, u, d); u = peek(ctl, b + 10); poke(fnlen, u, d); u = peek(ctl, b + 11); poke(fnarg, u, d); u = peek(ctl, b + 12); poke(fnpos, u, d); poke(fwait, 1, d); }\n\tleap = 0;\n\tjw = peek(jwait, d); ja = peek(jat, d); if (jw > 0 && beat >= ja) { u = peek(jto, d); poke(b0, u, d); poke(jwait, 0, d); leap = 1; }\n\tfw = peek(fwait, d); fa = peek(fnat, d); if (fw > 0 && beat >= fa) { u = peek(fnk, d); poke(fk, u, d); poke(fat, fa, d); u = peek(fnlen, d); poke(flen, u, d); u = peek(fnarg, d); poke(farg, u, d); u = peek(fnpos, d); poke(fpos, u, d); poke(fwait, 0, d); leap = 1; }\n\n\t// where the needle is, in beats of the record\n\tbase = beat - peek(b0, d); kind = peek(fk, d); x = beat - peek(fat, d); len = max(peek(flen, d), 0.001); arg = peek(farg, d); at0 = base - x; place = base; g = 1; edge = 100;\n\tif (kind > 0 && x >= len) { poke(fk, 0, d); if (kind == 3 || kind == 4) { poke(on, 0, d); poke(fpos, -1000, d); } kind = 0; leap = 1; }\n\tif (kind == 1) { ln = arg > 0 ? arg : (x < len*0.5 ? 0.5 : (x < len*0.75 ? 0.25 : 0.125)); m = x - floor(x/ln)*ln; place = at0 + m; edge = min(m, ln - m); }\n\tif (kind == 2) { place = at0 - x; }\n\tif (kind == 3) { m = 1 - x/len; place = at0 - arg*(1 - m*m*m); g = m > 0.25 ? 1 : m*4; }\n\tif (kind == 4) { place = at0 + x - x*x/(2*len); }\n\tsk = 0;\n\tif (kind == 5) { n = floor(x); n = n - floor(n/4)*4; sk = floor(arg/(n < 1 ? 1000 : (n < 2 ? 100 : (n < 3 ? 10 : 1)))); sk = sk - floor(sk/10)*10; place = peek(fpos, d) + 0.34*stroke(sk, x); g = cuts(sk, x); }\n\tif (kind == 6) { m = x*arg - floor(x*arg); g = m < 0.52 ? 1 : 0; }\n\n\t// a hand on the record: it follows the mouse like a heavy disc, and lets go into the music\n\ttouch = peek(ctl, b + 14); h = peek(hold, d); was = peek(wasp, d);\n\tif (touch > 0) {\n\t\tif (h < 1) { poke(hold, 1, d); poke(hp, was, d); poke(hv, runs*bpm/60, d); }\n\t\twant = peek(ctl, b + 15); p = peek(hp, d); v = peek(hv, d); w0 = 85; v = v + (w0*w0*(want - p) - 2*w0*v)/samplerate; p = p + v/samplerate; poke(hp, p, d); poke(hv, v, d); place = p; g = 1; edge = 100;\n\t} else { if (h > 0) { poke(hold, 0, d); leap = 1; } }\n\n\t// after a leap the old place fades out in 4 ms while the new one fades in\n\tif (leap > 0) { poke(oldp, was, d); u = runs*bpm/60/samplerate; poke(oldv, u, d); poke(blend, 1, d); }\n\tbl = peek(blend, d); speed = place - was; poke(wasp, place, d);\n\tpos = off + place*spb; al = 0; ar = 0;\n\tif (d < 1) { c2 = channels(bufa) > 1 ? 1 : 0; al = peek(bufa, pos, 0, interp=\"cubic\"); ar = peek(bufa, pos, c2, interp=\"cubic\"); }\n\telse { c2 = channels(bufb) > 1 ? 1 : 0; al = peek(bufb, pos, 0, interp=\"cubic\"); ar = peek(bufb, pos, c2, interp=\"cubic\"); }\n\tif (bl > 0) {\n\t\top = peek(oldp, d); ov = peek(oldv, d); op = op + ov; poke(oldp, op, d); ps = off + op*spb; qa = 0; qb = 0;\n\t\tif (d < 1) { c2 = channels(bufa) > 1 ? 1 : 0; qa = peek(bufa, ps, 0, interp=\"linear\"); qb = peek(bufa, ps, c2, interp=\"linear\"); }\n\t\telse { c2 = channels(bufb) > 1 ? 1 : 0; qa = peek(bufb, ps, 0, interp=\"linear\"); qb = peek(bufb, ps, c2, interp=\"linear\"); }\n\t\tal = al*(1 - bl) + qa*bl; ar = ar*(1 - bl) + qb*bl; bl = max(bl - 1/(0.004*samplerate), 0); poke(blend, bl, d);\n\t}\n\tew = clamp(edge*60/max(bpm, 20)/0.0025, 0, 1); al = al*ew; ar = ar*ew;             // the seams of a loop\n\n\t// gain, cuts, running or not (a record that stands still is silent)\n\tgate = peek(ctl, b); onn = peek(on, d); dead = peek(fpos, d); if (gate < 0.5) { poke(on, 0, d); if (dead < -999) { poke(fpos, 0, d); } onn = 0; } else { if (dead > -999) { poke(on, 1, d); onn = 1; } }\n\tu = peek(gg, d); u = u + (g*onn - u)*k1; poke(gg, u, d); w = peek(gl, d); q = peek(ctl, b + 4); w = w + (q - w)*k3; poke(gl, w, d); m = clamp(abs(speed)*samplerate*60/max(bpm, 20)*6, 0, 1);\n\tal = al*u*w*m; ar = ar*u*w*m;\n\n\t// bass cut and filter: 24 dB per octave, fully open they do nothing\n\tif (tick == d*8) {\n\t\tu = peek(lc, d); q = peek(ctl, b + 5); u = u + (q - u)*(1 - exp(-32/(0.02*samplerate))); poke(lc, u, d); w = peek(cf, d); q = peek(ctl, b + 6); w = w + (q - w)*(1 - exp(-32/(0.03*samplerate))); poke(cf, w, d);\n\t\tfh = max(11*pow(24, u), 11*pow(330, clamp(w, 0, 1))); fl = 20000*pow(0.0115, clamp(0 - w, 0, 1)); r1 = 1.30 - 0.75*clamp(abs(w)*4, 0, 1)*0.8;\n\t\tt = tan(pi*min(fh, 0.4*samplerate)/samplerate); a = 1/(1 + t*(t + r1)); poke(co, a, d, 0); poke(co, t*a, d, 1); poke(co, t*t*a, d, 2); poke(co, r1, d, 3);\n\t\tt = tan(pi*min(fl, 0.45*samplerate)/samplerate); a = 1/(1 + t*(t + r1)); poke(co, a, d, 4); poke(co, t*a, d, 5); poke(co, t*t*a, d, 6); poke(co, fl < 19000, d, 7);\n\t}\n\ta1 = peek(co, d, 0); a2 = peek(co, d, 1); a3 = peek(co, d, 2); r1 = peek(co, d, 3); a4 = peek(co, d, 4); a5 = peek(co, d, 5); a6 = peek(co, d, 6); lpon = peek(co, d, 7);\n\tfor (c = 0; c < 2; c += 1) {\n\t\ts = c < 1 ? al : ar; o = c*16;\n\t\ty1 = peek(fs, d, o); y2 = peek(fs, d, o + 1); u3 = s - y2; u1 = a1*y1 + a2*u3; u2 = y2 + a2*y1 + a3*u3; poke(fs, 2*u1 - y1, d, o); poke(fs, 2*u2 - y2, d, o + 1); s = s - r1*u1 - u2;\n\t\ty1 = peek(fs, d, o + 2); y2 = peek(fs, d, o + 3); u3 = s - y2; u1 = a1*y1 + a2*u3; u2 = y2 + a2*y1 + a3*u3; poke(fs, 2*u1 - y1, d, o + 2); poke(fs, 2*u2 - y2, d, o + 3); s = s - r1*u1 - u2;\n\t\ty1 = peek(fs, d, o + 4); y2 = peek(fs, d, o + 5); u3 = s - y2; u1 = a4*y1 + a5*u3; u2 = y2 + a5*y1 + a6*u3; poke(fs, 2*u1 - y1, d, o + 4); poke(fs, 2*u2 - y2, d, o + 5); q = u2;\n\t\ty1 = peek(fs, d, o + 6); y2 = peek(fs, d, o + 7); u3 = q - y2; u1 = a4*y1 + a5*u3; u2 = y2 + a5*y1 + a6*u3; poke(fs, 2*u1 - y1, d, o + 6); poke(fs, 2*u2 - y2, d, o + 7); q = u2;\n\t\tm = peek(fs, d, o + 8); m = m + (lpon - m)*k2; poke(fs, m, d, o + 8); s = s + (q - s)*m;\n\t\t// meters: low, middle, high\n\t\tlo = peek(fs, d, o + 9); lo = lo + (s - lo)*0.02; poke(fs, lo, d, o + 9); md = peek(fs, d, o + 10); md = md + (s - md)*0.30; poke(fs, md, d, o + 10);\n\t\tif (c < 1) { al = s; u = peek(env, d, 0); poke(env, max(abs(lo), u*0.99982), d, 0); u = peek(env, d, 1); poke(env, max(abs(md - lo), u*0.9997), d, 1); u = peek(env, d, 2); poke(env, max(abs(s - md), u*0.9994), d, 2); } else { ar = s; }\n\t}\n\n\t// echo send before the fader, then the fader\n\tu = peek(sd, d); q = peek(ctl, b + 7); u = u + (q - u)*k2; poke(sd, u, d); sendl = sendl + al*u; sendr = sendr + ar*u;\n\tfd = d < 1 ? cos(xpos*pi/2) : sin(xpos*pi/2); al = al*fd; ar = ar*fd;\n\tif (d < 1) { outal = al; outar = ar; } else { outbl = al; outbr = ar; }\n\tif (tick == 3) {\n\t\to = 10 + d*20; poke(tap, place, o); poke(tap, base, o + 1); poke(tap, speed*samplerate*60/max(bpm, 20), o + 2); u = peek(env, d, 0); poke(tap, u, o + 3); u = peek(env, d, 1); poke(tap, u, o + 4); u = peek(env, d, 2); poke(tap, u, o + 5); poke(tap, kind, o + 6); u = peek(gg, d); poke(tap, u*fd, o + 7); poke(tap, sk, o + 8); poke(tap, x, o + 9);\n\t}\n}\nout1 = outal; out2 = outar; out3 = outbl; out4 = outbr; out5 = sendl; out6 = sendr; out7 = beat; out8 = bpm;\nif (tick == 5) {\n\tfb = floor(beat); poke(tap, clock - floor(clock/1000000)*1000000, 0); poke(tap, fb, 1); poke(tap, beat - fb, 2); poke(tap, bpm, 3); poke(tap, runs, 4); poke(tap, xpos, 5); poke(tap, samplerate, 6);\n\tpoke(jam, clock - floor(clock/1000000)*1000000, 0); poke(jam, bpm, 1); poke(jam, beat - floor(beat/4096)*4096, 2); poke(jam, runs > 0.5, 5);\n}\n",
         "fontface": 0,
         "fontname": "<Monospaced>",
         "fontsize": 12.0
        }
       },
       {
        "box": {
         "id": "obj-2",
         "maxclass": "newobj",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          30.0,
          25.0,
          45.0,
          22.0
         ],
         "outlettype": [
          ""
         ],
         "text": "in 1"
        }
       },
       {
        "box": {
         "id": "obj-3",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          30.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 1"
        }
       },
       {
        "box": {
         "id": "obj-4",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          100.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 2"
        }
       },
       {
        "box": {
         "id": "obj-5",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          170.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 3"
        }
       },
       {
        "box": {
         "id": "obj-6",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          240.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 4"
        }
       },
       {
        "box": {
         "id": "obj-7",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          310.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 5"
        }
       },
       {
        "box": {
         "id": "obj-8",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          380.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 6"
        }
       },
       {
        "box": {
         "id": "obj-9",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          450.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 7"
        }
       },
       {
        "box": {
         "id": "obj-10",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          520.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 8"
        }
       }
      ],
      "lines": [
       {
        "patchline": {
         "source": [
          "obj-2",
          0
         ],
         "destination": [
          "obj-1",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          0
         ],
         "destination": [
          "obj-3",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          1
         ],
         "destination": [
          "obj-4",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          2
         ],
         "destination": [
          "obj-5",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          3
         ],
         "destination": [
          "obj-6",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          4
         ],
         "destination": [
          "obj-7",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          5
         ],
         "destination": [
          "obj-8",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          6
         ],
         "destination": [
          "obj-9",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          7
         ],
         "destination": [
          "obj-10",
          0
         ]
        }
       }
      ]
     }
    }
   },
   {
    "box": {
     "id": "obj-39",
     "maxclass": "newobj",
     "numinlets": 8,
     "numoutlets": 4,
     "patching_rect": [
      40.0,
      500.0,
      240.0,
      22.0
     ],
     "outlettype": [
      "signal",
      "signal",
      "signal",
      "signal"
     ],
     "text": "gen~ @title master",
     "patcher": {
      "fileversion": 1,
      "appversion": {
       "major": 9,
       "minor": 1,
       "revision": 5,
       "architecture": "x64",
       "modernui": 1
      },
      "classnamespace": "dsp.gen",
      "rect": [
       80.0,
       80.0,
       1170.0,
       880.0
      ],
      "gridsize": [
       15.0,
       15.0
      ],
      "boxes": [
       {
        "box": {
         "id": "obj-1",
         "maxclass": "codebox",
         "numinlets": 8,
         "numoutlets": 4,
         "patching_rect": [
          30.0,
          70.0,
          1100.0,
          700.0
         ],
         "outlettype": [
          "",
          "",
          "",
          ""
         ],
         "code": "// MASTER  -  the two decks come together here: echo in time with the music, space, the riser and the impact of a collision, limiter, volume.\n// in1-in4 = decks, in5/in6 = echo send, in7 = beat, in8 = tempo.   out1/out2 = speakers, out3/out4 = before the volume (recorder)\n// co_ctl:   110 volume | 111 echo time in beats | 112 echo feedback | 113 riser: when it ends (clock beat) | 114 its length in beats | 115 its level | 116 impact: when | 117 its level\nBuffer ctl(\"co_ctl\");\nBuffer tap(\"co_tap\");\nDelay pl(262144); Delay pr(262144); History dt(20000); History d1(0); History d2(0); History h1(0); History h2(0); History vol(0);\nDelay z1(8192); Delay z2(8192); Delay z3(8192); Delay z4(8192); Delay z5(8192); Delay z6(8192); Delay z7(8192); Delay z8(8192);\nHistory l1(0); History l2(0); History l3(0); History l4(0); History l5(0); History l6(0); History l7(0); History l8(0); History g1(0); History g2(0);\nHistory n1(0); History n2(0); History n3(0); History n4(0); History ph(0); History ph2(0); History ia(0); History ip(0); History il(0); History hit(0); History lasthit(-1); History rl(0);\nDelay la(512); Delay lb(512); History pk(0); History gr(1); History peak(0); History lo(0); History kick(0); History slow(0); History kw(0); History c1(0); History c2(0); History tick(0);\n\nbeat = in7; bpm = max(in8, 20);\nkv = 1 - exp(-1/(0.02*samplerate)); v = peek(ctl, 110); vol = vol + (v - vol)*kv;\nxl = in1 + in3; xr = in2 + in4;\n\n// ------------------------------------------------------------------------------------------------ echo, from side to side\nv = peek(ctl, 111); dt = dt + (clamp(max(v, 0.125)*60/bpm, 0.03, 2.6)*samplerate - dt)*0.00025;\ne1 = pl.read(dt); e2 = pr.read(dt); kl = 1 - exp(-twopi*4600/samplerate); kh = 1 - exp(-twopi*230/samplerate);\nd1 = d1 + (e1 - d1)*kl; d2 = d2 + (e2 - d2)*kl; h1 = h1 + (d1 - h1)*kh; h2 = h2 + (d2 - h2)*kh; fb = clamp(peek(ctl, 112), 0, 0.92);\npl.write(in5 + tanh((d2 - h2)*fb)); pr.write(in6*0.35 + in5*0.2 + tanh((d1 - h1)*fb));\n\n// ------------------------------------------------------------------------------------------------ riser and impact: the collision itself\nre = peek(ctl, 113); rn = max(peek(ctl, 114), 0.01); rv = peek(ctl, 115); x = (beat - re + rn)/rn; up = x > 0 && x < 1 ? x : 0;\nrl = rl + ((up > 0 ? up*up*rv : 0) - rl)*(1 - exp(-1/(0.004*samplerate)));\nf = 260*pow(2, 5*up); t = tan(pi*min(f, 0.4*samplerate)/samplerate); k = 0.45; a = 1/(1 + t*(t + k)); b = t*a; c = t*b;\nu3 = noise() - n2; u1 = a*n1 + b*u3; u2 = n2 + b*n1 + c*u3; n1 = 2*u1 - n1; n2 = 2*u2 - n2; w1 = u1*k;\nu3 = noise() - n4; u1 = a*n3 + b*u3; u2 = n4 + b*n3 + c*u3; n3 = 2*u1 - n3; n4 = 2*u2 - n4; w2 = u1*k;\nph = fract(ph + 110*pow(2, 2*up)/samplerate); ph2 = fract(ph2 + 110.7*pow(2, 2*up)/samplerate); tone = (sin(twopi*ph + 1.5*sin(twopi*ph2)))*0.10;\nsl = (w1*1.3 + tone)*rl; ss = (w2*1.3 - tone*0.7)*rl;\nhw = peek(ctl, 116); if (hw != lasthit && beat >= hw) { if (beat < hw + 1) { hit = 1; ip = 0; il = peek(ctl, 117); } lasthit = hw; }\nia = ia + 1/samplerate; if (hit > 0) { ia = 0; hit = 0; }\nip = fract(ip + (42 + 90*exp(-ia/0.05))/samplerate); be = il*exp(-ia/0.45)*clamp(ia/0.002, 0, 1); nb = il*exp(-ia/0.35)*clamp(ia/0.001, 0, 1); c1 = c1 + (noise() - c1)*0.55; c2 = c2 + (noise() - c2)*0.55;\nsub = tanh(1.6*sin(twopi*ip))*be*0.42; sl = sl + sub + c1*nb*0.20; ss = ss + sub + c2*nb*0.20;\n\n// ------------------------------------------------------------------------------------------------ space\nkd = 1 - exp(-twopi*4800/samplerate);\nl1 = l1 + (z1.read(1789*samplerate/44100) - l1)*kd; l2 = l2 + (z2.read(2143*samplerate/44100) - l2)*kd; l3 = l3 + (z3.read(2503*samplerate/44100) - l3)*kd; l4 = l4 + (z4.read(2897*samplerate/44100) - l4)*kd;\nl5 = l5 + (z5.read(3251*samplerate/44100) - l5)*kd; l6 = l6 + (z6.read(3613*samplerate/44100) - l6)*kd; l7 = l7 + (z7.read(4007*samplerate/44100) - l7)*kd; l8 = l8 + (z8.read(4447*samplerate/44100) - l8)*kd;\ns1 = l1 + l2; s2 = l1 - l2; s3 = l3 + l4; s4 = l3 - l4; s5 = l5 + l6; s6 = l5 - l6; s7 = l7 + l8; s8 = l7 - l8;\nq1 = s1 + s3; q2 = s2 + s4; q3 = s1 - s3; q4 = s2 - s4; q5 = s5 + s7; q6 = s6 + s8; q7 = s5 - s7; q8 = s6 - s8; fk = 0.353553*0.90;\ni1 = e1*0.35 + sl*0.5; i2 = e2*0.35 + ss*0.5; g1 = g1 + (i1 - g1)*kh; g2 = g2 + (i2 - g2)*kh; i1 = i1 - g1; i2 = i2 - g2;\nz1.write(i1 + fk*(q1 + q5)); z2.write(i2 + fk*(q2 + q6)); z3.write(i1 + fk*(q3 + q7)); z4.write(i2 + fk*(q4 + q8)); z5.write(fk*(q1 - q5) - i1); z6.write(fk*(q2 - q6) - i2); z7.write(fk*(q3 - q7) - i1); z8.write(fk*(q4 - q8) - i2);\nxl = xl + e1*0.85 + sl + 0.30*(l1 + l3 - l5 - l7); xr = xr + e2*0.85 + ss + 0.30*(l2 + l4 - l6 - l8);\n\n// ------------------------------------------------------------------------------------------------ limiter: it looks 1.5 ms ahead\nla.write(xl); lb.write(xr); \np = max(abs(xl), abs(xr)); \npk = p > pk ? p : pk*0.99985; if (pk < p) { pk = p; }\nwant = pk > 0.89 ? 0.89/pk : 1; gr = want < gr ? gr + (want - gr)*(1 - exp(-1/(0.00035*samplerate))) : gr + (want - gr)*(1 - exp(-1/(0.12*samplerate)));\nyl = la.read(0.0015*samplerate)*gr; yr = lb.read(0.0015*samplerate)*gr; al = abs(yl); ar = abs(yr);\nyl = al < 0.9 ? yl : sign(yl)*(0.9 + 0.08*tanh((al - 0.9)/0.08)); yr = ar < 0.9 ? yr : sign(yr)*(0.9 + 0.08*tanh((ar - 0.9)/0.08));\nout1 = yl*vol*vol; out2 = yr*vol*vol; out3 = yl; out4 = yr;\n\n// ------------------------------------------------------------------------------------------------ for the picture: level, kick\nm = 0.5*(yl + yr); lo = lo + (m - lo)*(1 - exp(-twopi*110/samplerate)); el = abs(lo); kick = max(el, kick*exp(-1/(0.05*samplerate))); slow = slow + (kick - slow)*(1 - exp(-1/(0.4*samplerate))); peak = max(max(al, ar), peak*exp(-1/(0.15*samplerate)));\nkw = kick > slow*1.4 && kick > 0.05 ? 1 : kw*exp(-1/(0.11*samplerate)); tick = tick >= 127 ? 0 : tick + 1; if (tick == 0) { poke(tap, peak, 50); poke(tap, kw, 51); poke(tap, rl, 52); poke(tap, exp(-ia/0.4)*il, 53); poke(tap, gr, 54); }\n",
         "fontface": 0,
         "fontname": "<Monospaced>",
         "fontsize": 12.0
        }
       },
       {
        "box": {
         "id": "obj-2",
         "maxclass": "newobj",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          30.0,
          25.0,
          45.0,
          22.0
         ],
         "outlettype": [
          ""
         ],
         "text": "in 1"
        }
       },
       {
        "box": {
         "id": "obj-3",
         "maxclass": "newobj",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          100.0,
          25.0,
          45.0,
          22.0
         ],
         "outlettype": [
          ""
         ],
         "text": "in 2"
        }
       },
       {
        "box": {
         "id": "obj-4",
         "maxclass": "newobj",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          170.0,
          25.0,
          45.0,
          22.0
         ],
         "outlettype": [
          ""
         ],
         "text": "in 3"
        }
       },
       {
        "box": {
         "id": "obj-5",
         "maxclass": "newobj",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          240.0,
          25.0,
          45.0,
          22.0
         ],
         "outlettype": [
          ""
         ],
         "text": "in 4"
        }
       },
       {
        "box": {
         "id": "obj-6",
         "maxclass": "newobj",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          310.0,
          25.0,
          45.0,
          22.0
         ],
         "outlettype": [
          ""
         ],
         "text": "in 5"
        }
       },
       {
        "box": {
         "id": "obj-7",
         "maxclass": "newobj",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          380.0,
          25.0,
          45.0,
          22.0
         ],
         "outlettype": [
          ""
         ],
         "text": "in 6"
        }
       },
       {
        "box": {
         "id": "obj-8",
         "maxclass": "newobj",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          450.0,
          25.0,
          45.0,
          22.0
         ],
         "outlettype": [
          ""
         ],
         "text": "in 7"
        }
       },
       {
        "box": {
         "id": "obj-9",
         "maxclass": "newobj",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          520.0,
          25.0,
          45.0,
          22.0
         ],
         "outlettype": [
          ""
         ],
         "text": "in 8"
        }
       },
       {
        "box": {
         "id": "obj-10",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          30.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 1"
        }
       },
       {
        "box": {
         "id": "obj-11",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          100.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 2"
        }
       },
       {
        "box": {
         "id": "obj-12",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          170.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 3"
        }
       },
       {
        "box": {
         "id": "obj-13",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          240.0,
          790.0,
          50.0,
          22.0
         ],
         "text": "out 4"
        }
       }
      ],
      "lines": [
       {
        "patchline": {
         "source": [
          "obj-2",
          0
         ],
         "destination": [
          "obj-1",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-3",
          0
         ],
         "destination": [
          "obj-1",
          1
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-4",
          0
         ],
         "destination": [
          "obj-1",
          2
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-5",
          0
         ],
         "destination": [
          "obj-1",
          3
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-6",
          0
         ],
         "destination": [
          "obj-1",
          4
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-7",
          0
         ],
         "destination": [
          "obj-1",
          5
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-8",
          0
         ],
         "destination": [
          "obj-1",
          6
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-9",
          0
         ],
         "destination": [
          "obj-1",
          7
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          0
         ],
         "destination": [
          "obj-10",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          1
         ],
         "destination": [
          "obj-11",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          2
         ],
         "destination": [
          "obj-12",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-1",
          3
         ],
         "destination": [
          "obj-13",
          0
         ]
        }
       }
      ]
     }
    }
   },
   {
    "box": {
     "id": "obj-40",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      300.0,
      434.0,
      275.0,
      39.64
     ],
     "text": "One clock in beats. The needle is a function of it, so\ntwo records are always in step, also during a scratch.",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 2
    }
   },
   {
    "box": {
     "id": "obj-41",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      300.0,
      502.0,
      270.0,
      23.32
     ],
     "text": "echo, riser, impact, space, limiter, volume",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 1
    }
   },
   {
    "box": {
     "id": "obj-42",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      40.0,
      548.0,
      440.0,
      55.96
     ],
     "text": "orders for the engine (co_ctl) and what the picture sees (co_tap).\nThe list is at the top of source/decks.genexpr. jam_clock: tempo and\nkey for HOLOCHORD, the keyboard, if it is open too.",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 3
    }
   },
   {
    "box": {
     "id": "obj-43",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      40.0,
      612.0,
      170.0,
      22.0
     ],
     "outlettype": [
      "float",
      "bang"
     ],
     "text": "buffer~ co_ctl @samps 128"
    }
   },
   {
    "box": {
     "id": "obj-44",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      218.0,
      612.0,
      170.0,
      22.0
     ],
     "outlettype": [
      "float",
      "bang"
     ],
     "text": "buffer~ co_tap @samps 80"
    }
   },
   {
    "box": {
     "id": "obj-45",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      396.0,
      612.0,
      170.0,
      22.0
     ],
     "outlettype": [
      "float",
      "bang"
     ],
     "text": "buffer~ jam_clock @samps 16"
    }
   },
   {
    "box": {
     "id": "obj-46",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 3,
     "patching_rect": [
      40.0,
      690.0,
      90.0,
      22.0
     ],
     "outlettype": [
      "",
      "",
      ""
     ],
     "text": "route on rec"
    }
   },
   {
    "box": {
     "id": "obj-47",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      40.0,
      722.0,
      84.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "start"
    }
   },
   {
    "box": {
     "id": "obj-48",
     "maxclass": "newobj",
     "numinlets": 2,
     "numoutlets": 0,
     "patching_rect": [
      40.0,
      790.0,
      70.0,
      22.0
     ],
     "text": "dac~ 1 2"
    }
   },
   {
    "box": {
     "id": "obj-49",
     "maxclass": "newobj",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      180.0,
      790.0,
      84.0,
      22.0
     ],
     "outlettype": [
      "signal"
     ],
     "text": "sfrecord~ 2"
    }
   },
   {
    "box": {
     "id": "obj-50",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      280.0,
      792.0,
      260.0,
      23.32
     ],
     "text": "REC writes the show to recordings/",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 1
    }
   },
   {
    "box": {
     "id": "obj-51",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      40.0,
      660.0,
      80.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_audio"
    }
   },
   {
    "box": {
     "id": "obj-53",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      612.0,
      262.0,
      420.0,
      24.68
     ],
     "text": "3  PICTURE",
     "fontsize": 13.0,
     "textcolor": [
      0.72,
      1.0,
      0.16,
      1.0
     ],
     "linecount": 1,
     "fontface": 1
    }
   },
   {
    "box": {
     "id": "obj-54",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 8,
     "patching_rect": [
      620.0,
      326.0,
      330.0,
      22.0
     ],
     "outlettype": [
      "",
      "",
      "",
      "",
      "",
      "",
      "",
      ""
     ],
     "text": "route draw mapa mapb hud panel label picture"
    }
   },
   {
    "box": {
     "id": "obj-55",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      620.0,
      296.0,
      92.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_textures"
    }
   },
   {
    "box": {
     "id": "obj-56",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      990.0,
      296.0,
      460.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "jit.gl.texture co @rectangle 0 @name co_mapa @type float32 @filter linear linear @wrap repeat clampedge"
    }
   },
   {
    "box": {
     "id": "obj-57",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      990.0,
      324.0,
      460.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "jit.gl.texture co @rectangle 0 @name co_mapb @type float32 @filter linear linear @wrap repeat clampedge"
    }
   },
   {
    "box": {
     "id": "obj-58",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      990.0,
      352.0,
      460.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "jit.gl.texture co @rectangle 0 @name co_hud @type char"
    }
   },
   {
    "box": {
     "id": "obj-59",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      990.0,
      380.0,
      460.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "jit.gl.texture co @rectangle 0 @name co_panel @type char"
    }
   },
   {
    "box": {
     "id": "obj-60",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      990.0,
      408.0,
      460.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "jit.gl.texture co @rectangle 0 @name co_label @type char"
    }
   },
   {
    "box": {
     "id": "obj-61",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 3,
     "patching_rect": [
      620.0,
      394.0,
      420.0,
      36.0
     ],
     "outlettype": [
      "",
      "",
      ""
     ],
     "text": "jit.gl.node co @name co_tracks_node @capture 1 @type float16 @adapt 0 @dim 2560 1440 @erase_color 0 0 0 0"
    }
   },
   {
    "box": {
     "id": "obj-62",
     "maxclass": "newobj",
     "numinlets": 9,
     "numoutlets": 2,
     "patching_rect": [
      620.0,
      470.0,
      420.0,
      36.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "jit.gl.mesh co_tracks_node @draw_mode tri_grid @lighting_enable 0 @blend_enable 1 @blend_mode 1 1 @depth_enable 0 @transform_reset 2 @auto_normals 0 @color 1 1 1 1"
    }
   },
   {
    "box": {
     "id": "obj-63",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 4,
     "patching_rect": [
      720.0,
      440.0,
      160.0,
      22.0
     ],
     "outlettype": [
      "",
      "",
      "",
      ""
     ],
     "text": "route size points colors"
    }
   },
   {
    "box": {
     "id": "obj-64",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      620.0,
      440.0,
      82.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_tracks"
    }
   },
   {
    "box": {
     "id": "obj-65",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1060.0,
      480.0,
      300.0,
      23.32
     ],
     "text": "collisions: particle tracks, drawn off screen",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 1
    }
   },
   {
    "box": {
     "id": "obj-66",
     "maxclass": "newobj",
     "numinlets": 2,
     "numoutlets": 2,
     "patching_rect": [
      620.0,
      530.0,
      500.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "jit.gl.slab co @file co_scene.jxs @inputs 2 @adapt 0 @dim 2560 1440 @type float16 @rectangle 0"
    }
   },
   {
    "box": {
     "id": "obj-67",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      1140.0,
      530.0,
      78.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_scene"
    }
   },
   {
    "box": {
     "id": "obj-68",
     "maxclass": "newobj",
     "numinlets": 3,
     "numoutlets": 1,
     "patching_rect": [
      760.0,
      576.0,
      70.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "p bloom",
     "patcher": {
      "fileversion": 1,
      "appversion": {
       "major": 9,
       "minor": 1,
       "revision": 5,
       "architecture": "x64",
       "modernui": 1
      },
      "classnamespace": "box",
      "rect": [
       120.0,
       120.0,
       1120.0,
       520.0
      ],
      "gridsize": [
       15.0,
       15.0
      ],
      "boxes": [
       {
        "box": {
         "id": "obj-1",
         "maxclass": "comment",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          20.0,
          8.0,
          760.0,
          23.32
         ],
         "text": "BLOOM: the bright parts of the picture are shrunk six times, then blurred and added on the way back up.",
         "fontsize": 12.0,
         "textcolor": [
          0.9,
          0.94,
          0.98,
          1.0
         ],
         "linecount": 1
        }
       },
       {
        "box": {
         "id": "obj-2",
         "maxclass": "inlet",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          30.0,
          40.0,
          30.0,
          30.0
         ],
         "outlettype": [
          ""
         ],
         "comment": "scene"
        }
       },
       {
        "box": {
         "id": "obj-3",
         "maxclass": "inlet",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          180.0,
          40.0,
          30.0,
          30.0
         ],
         "outlettype": [
          ""
         ],
         "comment": "particle tracks"
        }
       },
       {
        "box": {
         "id": "obj-4",
         "maxclass": "inlet",
         "numinlets": 0,
         "numoutlets": 1,
         "patching_rect": [
          330.0,
          40.0,
          30.0,
          30.0
         ],
         "outlettype": [
          ""
         ],
         "comment": "interface"
        }
       },
       {
        "box": {
         "id": "obj-5",
         "maxclass": "newobj",
         "numinlets": 3,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          90.0,
          560.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_down.jxs @type float16 @rectangle 0 @inputs 3 @dimscale 0.5 0.5 @param uFirst 1."
        }
       },
       {
        "box": {
         "id": "obj-6",
         "maxclass": "newobj",
         "numinlets": 2,
         "numoutlets": 2,
         "patching_rect": [
          640.0,
          118.0,
          440.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_up.jxs @type float16 @rectangle 0 @dimscale 2 2"
        }
       },
       {
        "box": {
         "id": "obj-7",
         "maxclass": "newobj",
         "numinlets": 3,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          150.0,
          560.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_down.jxs @type float16 @rectangle 0 @inputs 3 @dimscale 0.5 0.5"
        }
       },
       {
        "box": {
         "id": "obj-8",
         "maxclass": "newobj",
         "numinlets": 2,
         "numoutlets": 2,
         "patching_rect": [
          640.0,
          178.0,
          440.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_up.jxs @type float16 @rectangle 0 @dimscale 2 2"
        }
       },
       {
        "box": {
         "id": "obj-9",
         "maxclass": "newobj",
         "numinlets": 3,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          210.0,
          560.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_down.jxs @type float16 @rectangle 0 @inputs 3 @dimscale 0.5 0.5"
        }
       },
       {
        "box": {
         "id": "obj-10",
         "maxclass": "newobj",
         "numinlets": 2,
         "numoutlets": 2,
         "patching_rect": [
          640.0,
          238.0,
          440.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_up.jxs @type float16 @rectangle 0 @dimscale 2 2"
        }
       },
       {
        "box": {
         "id": "obj-11",
         "maxclass": "newobj",
         "numinlets": 3,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          270.0,
          560.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_down.jxs @type float16 @rectangle 0 @inputs 3 @dimscale 0.5 0.5"
        }
       },
       {
        "box": {
         "id": "obj-12",
         "maxclass": "newobj",
         "numinlets": 2,
         "numoutlets": 2,
         "patching_rect": [
          640.0,
          298.0,
          440.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_up.jxs @type float16 @rectangle 0 @dimscale 2 2"
        }
       },
       {
        "box": {
         "id": "obj-13",
         "maxclass": "newobj",
         "numinlets": 3,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          330.0,
          560.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_down.jxs @type float16 @rectangle 0 @inputs 3 @dimscale 0.5 0.5"
        }
       },
       {
        "box": {
         "id": "obj-14",
         "maxclass": "newobj",
         "numinlets": 2,
         "numoutlets": 2,
         "patching_rect": [
          640.0,
          358.0,
          440.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_up.jxs @type float16 @rectangle 0 @dimscale 2 2"
        }
       },
       {
        "box": {
         "id": "obj-15",
         "maxclass": "newobj",
         "numinlets": 3,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          390.0,
          560.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "jit.gl.slab co @file co_bloom_down.jxs @type float16 @rectangle 0 @inputs 3 @dimscale 0.5 0.5"
        }
       },
       {
        "box": {
         "id": "obj-16",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          118.0,
          60.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "t l l"
        }
       },
       {
        "box": {
         "id": "obj-17",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          178.0,
          60.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "t l l"
        }
       },
       {
        "box": {
         "id": "obj-18",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          238.0,
          60.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "t l l"
        }
       },
       {
        "box": {
         "id": "obj-19",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          298.0,
          60.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "t l l"
        }
       },
       {
        "box": {
         "id": "obj-20",
         "maxclass": "newobj",
         "numinlets": 1,
         "numoutlets": 2,
         "patching_rect": [
          30.0,
          358.0,
          60.0,
          22.0
         ],
         "outlettype": [
          "",
          ""
         ],
         "text": "t l l"
        }
       },
       {
        "box": {
         "id": "obj-21",
         "maxclass": "outlet",
         "numinlets": 1,
         "numoutlets": 0,
         "patching_rect": [
          640.0,
          60.0,
          30.0,
          30.0
         ],
         "comment": "glow"
        }
       }
      ],
      "lines": [
       {
        "patchline": {
         "source": [
          "obj-2",
          0
         ],
         "destination": [
          "obj-5",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-3",
          0
         ],
         "destination": [
          "obj-5",
          1
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-4",
          0
         ],
         "destination": [
          "obj-5",
          2
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-5",
          0
         ],
         "destination": [
          "obj-16",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-16",
          0
         ],
         "destination": [
          "obj-7",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-16",
          1
         ],
         "destination": [
          "obj-6",
          1
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-7",
          0
         ],
         "destination": [
          "obj-17",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-17",
          0
         ],
         "destination": [
          "obj-9",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-17",
          1
         ],
         "destination": [
          "obj-8",
          1
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-9",
          0
         ],
         "destination": [
          "obj-18",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-18",
          0
         ],
         "destination": [
          "obj-11",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-18",
          1
         ],
         "destination": [
          "obj-10",
          1
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-11",
          0
         ],
         "destination": [
          "obj-19",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-19",
          0
         ],
         "destination": [
          "obj-13",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-19",
          1
         ],
         "destination": [
          "obj-12",
          1
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-13",
          0
         ],
         "destination": [
          "obj-20",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-20",
          0
         ],
         "destination": [
          "obj-15",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-20",
          1
         ],
         "destination": [
          "obj-14",
          1
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-15",
          0
         ],
         "destination": [
          "obj-14",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-14",
          0
         ],
         "destination": [
          "obj-12",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-12",
          0
         ],
         "destination": [
          "obj-10",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-10",
          0
         ],
         "destination": [
          "obj-8",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-8",
          0
         ],
         "destination": [
          "obj-6",
          0
         ]
        }
       },
       {
        "patchline": {
         "source": [
          "obj-6",
          0
         ],
         "destination": [
          "obj-21",
          0
         ]
        }
       }
      ]
     }
    }
   },
   {
    "box": {
     "id": "obj-69",
     "maxclass": "newobj",
     "numinlets": 6,
     "numoutlets": 2,
     "patching_rect": [
      620.0,
      616.0,
      560.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "jit.gl.slab co @file co_final.jxs @inputs 6 @adapt 0 @dim 2560 1440 @type char @rectangle 0"
    }
   },
   {
    "box": {
     "id": "obj-70",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      1200.0,
      616.0,
      78.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_final"
    }
   },
   {
    "box": {
     "id": "obj-71",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      620.0,
      576.0,
      60.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "t l l"
    }
   },
   {
    "box": {
     "id": "obj-72",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1300.0,
      616.0,
      84.0,
      22.0
     ],
     "text": "s co_picture"
    }
   },
   {
    "box": {
     "id": "obj-74",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      612.0,
      676.0,
      420.0,
      24.68
     ],
     "text": "4  WINDOW",
     "fontsize": 13.0,
     "textcolor": [
      0.72,
      1.0,
      0.16,
      1.0
     ],
     "linecount": 1,
     "fontface": 1
    }
   },
   {
    "box": {
     "id": "obj-75",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      1130.0,
      676.0,
      84.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_picture"
    }
   },
   {
    "box": {
     "id": "obj-76",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1366.0,
      676.0,
      84.0,
      22.0
     ],
     "text": "s co_mouse"
    }
   },
   {
    "box": {
     "id": "obj-77",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 6,
     "patching_rect": [
      620.0,
      730.0,
      240.0,
      22.0
     ],
     "outlettype": [
      "",
      "",
      "",
      "",
      "",
      ""
     ],
     "text": "route view full open screen clean"
    }
   },
   {
    "box": {
     "id": "obj-78",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      620.0,
      702.0,
      86.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_window"
    }
   },
   {
    "box": {
     "id": "obj-79",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      620.0,
      762.0,
      112.0,
      22.0
     ],
     "text": "s co_full_window"
    }
   },
   {
    "box": {
     "id": "obj-80",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      620.0,
      792.0,
      100.0,
      22.0
     ],
     "text": "s co_view_rect"
    }
   },
   {
    "box": {
     "id": "obj-81",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      1120.0,
      106.0,
      98.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_view_rect"
    }
   },
   {
    "box": {
     "id": "obj-82",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      744.0,
      762.0,
      108.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "opendialog sound"
    }
   },
   {
    "box": {
     "id": "obj-83",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 1,
     "patching_rect": [
      744.0,
      792.0,
      84.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "prepend add"
    }
   },
   {
    "box": {
     "id": "obj-84",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      866.0,
      762.0,
      74.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "screensize"
    }
   },
   {
    "box": {
     "id": "obj-85",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 1,
     "patching_rect": [
      866.0,
      792.0,
      98.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "prepend screen"
    }
   },
   {
    "box": {
     "id": "obj-86",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      976.0,
      762.0,
      46.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "clean"
    }
   },
   {
    "box": {
     "id": "obj-87",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      976.0,
      792.0,
      80.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "thispatcher"
    }
   },
   {
    "box": {
     "id": "obj-88",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      800.0,
      822.0,
      76.0,
      22.0
     ],
     "text": "s co_back"
    }
   },
   {
    "box": {
     "id": "obj-89",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      1040.0,
      702.0,
      72.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_save"
    }
   },
   {
    "box": {
     "id": "obj-90",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      1040.0,
      730.0,
      60.0,
      22.0
     ],
     "outlettype": [
      "bang",
      ""
     ],
     "text": "t b s"
    }
   },
   {
    "box": {
     "id": "obj-91",
     "maxclass": "newobj",
     "numinlets": 2,
     "numoutlets": 2,
     "patching_rect": [
      1070.0,
      822.0,
      56.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "zl reg"
    }
   },
   {
    "box": {
     "id": "obj-92",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1190.0,
      576.0,
      72.0,
      22.0
     ],
     "text": "s co_save"
    }
   },
   {
    "box": {
     "id": "obj-93",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      1066.0,
      762.0,
      50.0,
      22.0
     ],
     "outlettype": [
      "bang",
      "int"
     ],
     "text": "t b 1"
    }
   },
   {
    "box": {
     "id": "obj-94",
     "maxclass": "newobj",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      1066.0,
      792.0,
      60.0,
      22.0
     ],
     "outlettype": [
      "bang"
     ],
     "text": "delay 200"
    }
   },
   {
    "box": {
     "id": "obj-95",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      1000.0,
      822.0,
      60.0,
      22.0
     ],
     "outlettype": [
      "bang",
      "int"
     ],
     "text": "t b 0"
    }
   },
   {
    "box": {
     "id": "obj-96",
     "maxclass": "newobj",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      910.0,
      850.0,
      60.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "gate"
    }
   },
   {
    "box": {
     "id": "obj-97",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      810.0,
      850.0,
      84.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_picture"
    }
   },
   {
    "box": {
     "id": "obj-98",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      990.0,
      850.0,
      130.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "exportimage $1 png"
    }
   },
   {
    "box": {
     "id": "obj-99",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      620.0,
      866.0,
      180.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "jit.matrix 4 char 1280 720 @adapt 1"
    }
   },
   {
    "box": {
     "id": "obj-101",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      32.0,
      916.0,
      420.0,
      24.68
     ],
     "text": "5  3D ENGINE AND FULL SCREEN",
     "fontsize": 13.0,
     "textcolor": [
      0.72,
      1.0,
      0.16,
      1.0
     ],
     "linecount": 1,
     "fontface": 1
    }
   },
   {
    "box": {
     "id": "obj-102",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 3,
     "patching_rect": [
      40.0,
      948.0,
      440.0,
      22.0
     ],
     "outlettype": [
      "",
      "",
      ""
     ],
     "text": "jit.world co @enable 1 @visible 0 @displaylink 1 @sync 1 @erase_color 0 0 0 1"
    }
   },
   {
    "box": {
     "id": "obj-103",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      253.0,
      984.0,
      82.0,
      22.0
     ],
     "text": "s co_frame"
    }
   },
   {
    "box": {
     "id": "obj-104",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      345.0,
      976.0,
      210.0,
      39.64
     ],
     "text": "draws off screen and sends one\nbang before every frame",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 2
    }
   },
   {
    "box": {
     "id": "obj-105",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      620.0,
      948.0,
      110.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_full_window"
    }
   },
   {
    "box": {
     "id": "obj-106",
     "maxclass": "newobj",
     "numinlets": 0,
     "numoutlets": 1,
     "patching_rect": [
      830.0,
      948.0,
      84.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "r co_picture"
    }
   },
   {
    "box": {
     "id": "obj-107",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 2,
     "patching_rect": [
      740.0,
      948.0,
      80.0,
      22.0
     ],
     "outlettype": [
      "",
      ""
     ],
     "text": "route visible"
    }
   },
   {
    "box": {
     "id": "obj-108",
     "maxclass": "newobj",
     "numinlets": 2,
     "numoutlets": 1,
     "patching_rect": [
      740.0,
      984.0,
      109.0,
      22.0
     ],
     "outlettype": [
      ""
     ],
     "text": "gate"
    }
   },
   {
    "box": {
     "id": "obj-109",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 3,
     "patching_rect": [
      930.0,
      984.0,
      510.0,
      22.0
     ],
     "outlettype": [
      "",
      "",
      ""
     ],
     "text": "jit.world co_full @enable 0 @visible 0 @fsmenubar 0 @esc_fullscreen 0 @size 640 360"
    }
   },
   {
    "box": {
     "id": "obj-110",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1356.0,
      948.0,
      84.0,
      22.0
     ],
     "text": "s co_mouse"
    }
   },
   {
    "box": {
     "id": "obj-111",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      930.0,
      950.0,
      230.0,
      23.32
     ],
     "text": "full screen has a window of its own",
     "fontsize": 12.0,
     "textcolor": [
      0.62,
      0.65,
      0.68,
      1.0
     ],
     "linecount": 1
    }
   },
   {
    "box": {
     "id": "obj-5",
     "maxclass": "panel",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      20.0,
      62.0,
      1440.0,
      178.0
     ],
     "bgcolor": [
      0.105,
      0.112,
      0.12,
      1.0
     ],
     "border": 1,
     "bordercolor": [
      0.23,
      0.26,
      0.25,
      1.0
     ],
     "rounded": 8,
     "mode": 0,
     "background": 1
    }
   },
   {
    "box": {
     "id": "obj-28",
     "maxclass": "panel",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      20.0,
      254.0,
      560.0,
      640.0
     ],
     "bgcolor": [
      0.105,
      0.112,
      0.12,
      1.0
     ],
     "border": 1,
     "bordercolor": [
      0.23,
      0.26,
      0.25,
      1.0
     ],
     "rounded": 8,
     "mode": 0,
     "background": 1
    }
   },
   {
    "box": {
     "id": "obj-52",
     "maxclass": "panel",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      600.0,
      254.0,
      860.0,
      400.0
     ],
     "bgcolor": [
      0.105,
      0.112,
      0.12,
      1.0
     ],
     "border": 1,
     "bordercolor": [
      0.23,
      0.26,
      0.25,
      1.0
     ],
     "rounded": 8,
     "mode": 0,
     "background": 1
    }
   },
   {
    "box": {
     "id": "obj-73",
     "maxclass": "panel",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      600.0,
      668.0,
      860.0,
      226.0
     ],
     "bgcolor": [
      0.105,
      0.112,
      0.12,
      1.0
     ],
     "border": 1,
     "bordercolor": [
      0.23,
      0.26,
      0.25,
      1.0
     ],
     "rounded": 8,
     "mode": 0,
     "background": 1
    }
   },
   {
    "box": {
     "id": "obj-100",
     "maxclass": "panel",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      20.0,
      908.0,
      1440.0,
      116.0
     ],
     "bgcolor": [
      0.105,
      0.112,
      0.12,
      1.0
     ],
     "border": 1,
     "bordercolor": [
      0.23,
      0.26,
      0.25,
      1.0
     ],
     "rounded": 8,
     "mode": 0,
     "background": 1
    }
   }
  ],
  "lines": [
   {
    "patchline": {
     "source": [
      "obj-9",
      0
     ],
     "destination": [
      "obj-11",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-9",
      1
     ],
     "destination": [
      "obj-11",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-11",
      0
     ],
     "destination": [
      "obj-12",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-10",
      0
     ],
     "destination": [
      "obj-13",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-1",
      0
     ],
     "destination": [
      "obj-16",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-7",
      0
     ],
     "destination": [
      "obj-17",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-8",
      0
     ],
     "destination": [
      "obj-17",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-12",
      0
     ],
     "destination": [
      "obj-17",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-13",
      0
     ],
     "destination": [
      "obj-17",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-16",
      0
     ],
     "destination": [
      "obj-17",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-18",
      0
     ],
     "destination": [
      "obj-17",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-19",
      0
     ],
     "destination": [
      "obj-17",
      2
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-17",
      0
     ],
     "destination": [
      "obj-20",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-17",
      1
     ],
     "destination": [
      "obj-21",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-17",
      2
     ],
     "destination": [
      "obj-22",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-17",
      3
     ],
     "destination": [
      "obj-23",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-17",
      4
     ],
     "destination": [
      "obj-24",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-17",
      5
     ],
     "destination": [
      "obj-25",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-17",
      6
     ],
     "destination": [
      "obj-26",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-17",
      7
     ],
     "destination": [
      "obj-27",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-35",
      0
     ],
     "destination": [
      "obj-30",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-36",
      0
     ],
     "destination": [
      "obj-31",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-30",
      1
     ],
     "destination": [
      "obj-32",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-32",
      0
     ],
     "destination": [
      "obj-34",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-31",
      1
     ],
     "destination": [
      "obj-33",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-33",
      0
     ],
     "destination": [
      "obj-34",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-38",
      0
     ],
     "destination": [
      "obj-39",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-38",
      1
     ],
     "destination": [
      "obj-39",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-38",
      2
     ],
     "destination": [
      "obj-39",
      2
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-38",
      3
     ],
     "destination": [
      "obj-39",
      3
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-38",
      4
     ],
     "destination": [
      "obj-39",
      4
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-38",
      5
     ],
     "destination": [
      "obj-39",
      5
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-38",
      6
     ],
     "destination": [
      "obj-39",
      6
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-38",
      7
     ],
     "destination": [
      "obj-39",
      7
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-51",
      0
     ],
     "destination": [
      "obj-46",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-46",
      0
     ],
     "destination": [
      "obj-47",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-46",
      1
     ],
     "destination": [
      "obj-49",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-47",
      0
     ],
     "destination": [
      "obj-48",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-39",
      0
     ],
     "destination": [
      "obj-48",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-39",
      1
     ],
     "destination": [
      "obj-48",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-39",
      2
     ],
     "destination": [
      "obj-49",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-39",
      3
     ],
     "destination": [
      "obj-49",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-55",
      0
     ],
     "destination": [
      "obj-54",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-54",
      1
     ],
     "destination": [
      "obj-56",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-54",
      2
     ],
     "destination": [
      "obj-57",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-54",
      3
     ],
     "destination": [
      "obj-58",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-54",
      4
     ],
     "destination": [
      "obj-59",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-54",
      5
     ],
     "destination": [
      "obj-60",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-64",
      0
     ],
     "destination": [
      "obj-63",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-63",
      0
     ],
     "destination": [
      "obj-61",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-63",
      1
     ],
     "destination": [
      "obj-62",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-63",
      2
     ],
     "destination": [
      "obj-62",
      3
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-67",
      0
     ],
     "destination": [
      "obj-66",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-70",
      0
     ],
     "destination": [
      "obj-69",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-54",
      0
     ],
     "destination": [
      "obj-66",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-57",
      0
     ],
     "destination": [
      "obj-66",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-61",
      0
     ],
     "destination": [
      "obj-68",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-61",
      0
     ],
     "destination": [
      "obj-69",
      2
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-58",
      0
     ],
     "destination": [
      "obj-68",
      2
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-58",
      0
     ],
     "destination": [
      "obj-69",
      3
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-59",
      0
     ],
     "destination": [
      "obj-69",
      4
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-60",
      0
     ],
     "destination": [
      "obj-69",
      5
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-66",
      0
     ],
     "destination": [
      "obj-71",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-71",
      1
     ],
     "destination": [
      "obj-69",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-71",
      0
     ],
     "destination": [
      "obj-68",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-68",
      0
     ],
     "destination": [
      "obj-69",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-69",
      0
     ],
     "destination": [
      "obj-72",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-75",
      0
     ],
     "destination": [
      "obj-2",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-2",
      1
     ],
     "destination": [
      "obj-76",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-78",
      0
     ],
     "destination": [
      "obj-77",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-77",
      0
     ],
     "destination": [
      "obj-2",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-77",
      0
     ],
     "destination": [
      "obj-80",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-81",
      0
     ],
     "destination": [
      "obj-1",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-77",
      1
     ],
     "destination": [
      "obj-79",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-77",
      2
     ],
     "destination": [
      "obj-82",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-77",
      3
     ],
     "destination": [
      "obj-84",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-77",
      4
     ],
     "destination": [
      "obj-86",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-86",
      0
     ],
     "destination": [
      "obj-87",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-82",
      0
     ],
     "destination": [
      "obj-83",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-83",
      0
     ],
     "destination": [
      "obj-88",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-84",
      0
     ],
     "destination": [
      "obj-85",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-85",
      0
     ],
     "destination": [
      "obj-88",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-54",
      6
     ],
     "destination": [
      "obj-92",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-89",
      0
     ],
     "destination": [
      "obj-90",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-90",
      1
     ],
     "destination": [
      "obj-91",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-90",
      0
     ],
     "destination": [
      "obj-93",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-93",
      1
     ],
     "destination": [
      "obj-96",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-93",
      0
     ],
     "destination": [
      "obj-94",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-94",
      0
     ],
     "destination": [
      "obj-95",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-95",
      1
     ],
     "destination": [
      "obj-96",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-95",
      0
     ],
     "destination": [
      "obj-91",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-91",
      0
     ],
     "destination": [
      "obj-98",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-98",
      0
     ],
     "destination": [
      "obj-99",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-97",
      0
     ],
     "destination": [
      "obj-96",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-96",
      0
     ],
     "destination": [
      "obj-99",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-102",
      1
     ],
     "destination": [
      "obj-103",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-105",
      0
     ],
     "destination": [
      "obj-107",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-105",
      0
     ],
     "destination": [
      "obj-109",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-107",
      0
     ],
     "destination": [
      "obj-108",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-106",
      0
     ],
     "destination": [
      "obj-108",
      1
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-108",
      0
     ],
     "destination": [
      "obj-109",
      0
     ]
    }
   },
   {
    "patchline": {
     "source": [
      "obj-109",
      2
     ],
     "destination": [
      "obj-110",
      0
     ]
    }
   }
  ],
  "openinpresentation": 1,
  "toolbarvisible": 0,
  "enablehscroll": 1,
  "enablevscroll": 1,
  "statusbarvisible": 0,
  "default_fontsize": 12.0,
  "title": "COLLIDER",
  "bgcolor": [
   0.0,
   0.0,
   0.0,
   1.0
  ],
  "editing_bgcolor": [
   0.055,
   0.06,
   0.065,
   1.0
  ],
  "locked_bgcolor": [
   0.0,
   0.0,
   0.0,
   1.0
  ],
  "description": "COLLIDER - a random DJ",
  "digest": "A DJ made of dice: random records, random mixes, always on the beat"
 }
}