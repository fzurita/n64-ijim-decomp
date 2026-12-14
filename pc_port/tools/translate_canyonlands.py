#!/usr/bin/env python3
"""Translate LP-2 gold canyonlands_l00.input (ares VI-frame script) into an
IJIM_PAD_SCRIPT value for pc_port boot_main.c padPresent seam.

Gold format:  <start_vi> <end_vi> <Button1+Button2|None> <stick_x> <stick_y>
  stick axes are ares s16 [-32767,32767] fed to Gamepad::read() (ares
  n64/controller/gamepad/gamepad.cpp), which scales them through the Axis
  pipeline (ares/ares/node/input/axis.hpp): setOperatingRange to
  saturationRadius (~100.697, derived from innerDeadzone=7, diagonalMax=69),
  deadzone+response curve, radial revise, octagonal gate (cardinalMax=85,
  diagonalMax=69), clamp to +/-85, output byte0=s8(-ay), byte1=s8(+ax).
  This translator replicates that pipeline exactly (double precision,
  truncation toward zero on the s8 cast), so translated stick values are
  the same N64 signed bytes the gold run sampled.

Buttons map to libultra OSContPad u16 (os.h): A 0x8000 B 0x4000 Z 0x2000
Start 0x1000 D-Up 0x0800 D-Down 0x0400 D-Left 0x0200 D-Right 0x0100
L 0x0020 R 0x0010 C-Up 0x0008 C-Down 0x0004 C-Left 0x0002 C-Right 0x0001.
Note: in IJIM_PAD_SCRIPT a field = one VI field (virtual_tick/ticks_per_field
in virtual mode), so gold VI frame numbers carry over 1:1 as field numbers
modulo pc_port's own boot-prefix skew (class ARCH-BOOT-PREFIX; witnesses
must be re-anchored empirically, see ws4Gameplay FINDINGS).

Usage: translate_canyonlands.py <input> [--offset N]
Prints IJIM_PAD_SCRIPT value to stdout; table to stderr.
"""
import math, sys

BTN = {"A":0x8000,"B":0x4000,"Z":0x2000,"Start":0x1000,"U":0x0800,"D":0x0400,
       "L-Dpad":0x0200,"R-Dpad":0x0100,"L":0x0020,"R":0x0010,
       "C-Up":0x0008,"C-Down":0x0004,"C-Left":0x0002,"C-Right":0x0001,
       "Up":0x0800,"Down":0x0400,"Left":0x0200,"Right":0x0100}
CARD, DIAG, INNER = 85.0, 69.0, 7.0
SAT = (INNER+DIAG+math.sqrt((INNER+DIAG)**2-2*math.sqrt(2)*DIAG*INNER))/math.sqrt(2)

def curve(pos):  # processDeadzoneAndResponseCurve, offset=0
    la = abs(pos)
    if la <= INNER: return 0.0
    return pos * ((la-INNER)*SAT/(SAT-INNER)/la)

def ares_xy(x, y):
    ax = curve(x*SAT/32767.0); ay = curve(y*SAT/32767.0)
    ln = math.hypot(ax, ay)
    if ln > SAT: ax *= SAT/ln; ay *= SAT/ln
    # applyGateBoundaries
    if ax != 0 and ay != 0:
        slope = ay/ax
        edgex = math.copysign(CARD/(abs(slope)+(CARD-DIAG)/DIAG), ax)
        edgey = math.copysign(min(abs(edgex*slope), CARD/(1.0/abs(slope)+(CARD-DIAG)/DIAG)), ay)
        edgex = edgey/slope
        if math.hypot(ax,ay) > math.hypot(edgex,edgey): ax, ay = edgex, edgey
    ax = max(-CARD, min(CARD, ax)); ay = max(-CARD, min(CARD, ay))
    return int(ax), int(-ay)  # s8 truncation; byte0=-ay, byte1=+ax

def main():
    path = sys.argv[1]; offset = 0
    if "--offset" in sys.argv: offset = int(sys.argv[sys.argv.index("--offset")+1])
    entries, rows = [], []
    for ln in open(path):
        ln = ln.split("#")[0].strip()
        if not ln: continue
        s, e, btns, sx, sy = ln.split()
        mask = 0
        if btns != "None":
            for b in btns.split("+"): mask |= BTN[b]
        nx, ny = ares_xy(int(sx), int(sy))
        s2, e2 = int(s)+offset, int(e)+offset
        entries.append(f"{s2}-{e2}=0x{mask:04x},{nx},{ny}")
        rows.append((s2,e2,btns,int(sx),int(sy),mask,nx,ny))
    for r in rows:
        print(f"{r[0]:5d}-{r[1]:5d} {r[2]:10s} ares=({r[3]:6d},{r[4]:6d}) -> 0x{r[5]:04x} stick=({r[6]:4d},{r[7]:4d})", file=sys.stderr)
    print(";".join(entries))

if __name__ == "__main__": main()
