#!/usr/bin/env python3
"""Âm thanh S1. Mốc trùng với hằng số đầu shot.cpp.  Usage: python3 sound.py out.wav DURATION"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'chung'))
import numpy as np
from amthanh import *
DUR = float(sys.argv[2]); m = Mix(DUR); add = m.add
FIRST, EACH, HIT, OUT_A, OUT_B, CARD_A = 3.4, 4., 1.9, 27.3, 28.5, 31.3
hit = lambda i: FIRST + EACH * i + HIT
# --- Nhạc: gảy kiểu "điều tra", nhịp 0,5 s, khớp chu kỳ 4 s mỗi món; ấm lên ở đoạn kết ---
bass = [(45, 52), (41, 48), (43, 50), (40, 47), (41, 48), (43, 50)]
lead = [(69, 72, 76), (69, 72, 77), (67, 71, 74), (68, 71, 76), (69, 72, 77), (67, 71, 74)]
def bar(at, b, l, g=1.):
    for k in range(8):
        t0 = at + k * .5
        if k % 2 == 0: add(pluck(midi(b[(k // 2) % 2]), .7, 2.6), t0, -.15, .2 * g)
        if k in (1, 3, 5, 6): add(pluck(midi(l[(k * 2) % 3]), .8, 2.2), t0, .3, .12 * g)
bar(0, bass[0], lead[0], .9)
for i in range(6): bar(FIRST + i * EACH, bass[i], lead[i])
for j, ch in enumerate([(41, 60, 65, 69), (43, 62, 67, 71)]):
    for k, n in enumerate(ch): add(pluck(midi(n), 2.6, .7), OUT_A + .1 + 2.0 * j + k * .22, .2 * (k - 1.5), .17)
for n in (48, 60, 64, 67, 72): add(pluck(midi(n), 3.6, .5), CARD_A + .1, 0, .16)
# --- Con dấu: gió lướt, đập, bật ra ---
for i in range(6):
    h = hit(i); x = np.arange(int(SR * .45)) / SR
    add(whoosh(.5), h - .5, .4, .05)
    thud = np.sin(2 * np.pi * (72 * x + 9 * np.exp(-x * 30) * -1)) * np.exp(-x * 11) + .55 * band(len(x), 300, 2600) * np.exp(-x * 70)
    add(thud, h - .03, 0, .75); add(tap(240, .5, .15), h - .03, 0, .3)
    add(tap(180, .3), h + .35, 0, .16); add(tap(180, .3), h + .68, 0, .07)      # đồ vật rơi lại
    add(rustle(.18, 600, 3500), h + .15, .2, .05)                                # nhấc dấu khỏi giấy
    add(whoosh(.55, 200, 1100), FIRST + i * EACH - .3, 0, .04)                   # chuyển ô
    add(rustle(.25), FIRST + i * EACH + .1, 0, .05)
# --- Tiếng riêng từng món (rất khẽ, trước cú đập) ---
s = lambda i: FIRST + EACH * i
for k in range(4):
    add(tap(1500 if k % 2 else 1150, .5, .05), s(0) + .4 + .37 * k, 0, .16)      # tích tắc
for t0 in (.45, .75, 1.1):                                                       # sủi trà sữa
    x = np.arange(int(SR * .13)) / SR; add(np.sin(2 * np.pi * (260 * x + 1500 * x * x)) * np.sin(np.pi * x / .13), s(1) + t0, .1, .12)
n = int(SR * 3.4); u = np.arange(n) / n; add(band(n, 1800, 7000) * np.sin(np.pi * u)**.5, s(2) + .2, 0, .022)  # vòi sen
for k in range(22): 
    x = np.arange(int(SR * .05)) / SR; add(np.sin(2 * np.pi * rng.uniform(900, 1900) * x) * np.exp(-x * 90), s(2) + .3 + rng.uniform(0, 3.1), rng.uniform(-.5, .5), .05)
for t0 in (.4, .62):                                                             # điện thoại rung
    x = np.arange(int(SR * .16)) / SR; add(np.sign(np.sin(2 * np.pi * 150 * x)) * .3 * np.sin(np.pi * x / .16), s(3) + t0, 0, .16)
add(pluck(midi(88), .5, 3), s(3) + .95, 0, .08); add(pluck(midi(93), .5, 3), s(3) + 1.05, 0, .08)
for t0 in (.5, .95, 1.25):                                                       # giọt nước
    x = np.arange(int(SR * .12)) / SR; add(np.sin(2 * np.pi * (620 * x + 2600 * x * x)) * np.exp(-x * 28), s(4) + t0, .1, .15)
for k in range(9): add(pluck(midi(57 + k % 3), .22, 6), s(5) + .35 + .13 * k, .2 * (-1)**k, .06 + .008 * k)     # dây căng
# --- Mở đầu và kết: đồ vật nảy lần lượt ---
for i in range(6):
    p = (-.3, .3)[(i % 2) ^ (i // 2 % 2)]
    for j in (1, 2): add(tap((210, 170, 320, 240, 190, 150)[i], .3), .12 * i + .4 * j, p, .22 / j)
    for j in (1, 2): add(tap((210, 170, 320, 240, 190, 150)[i], .3), OUT_B + .12 * i + .42 * j, p, .17 / j)
add(rustle(.3), 27.7, 0, .05); add(rustle(.75, 500, 5000), CARD_A - .1, 0, .13); add(tap(120, .3, .2), CARD_A + .5, 0, .22)
m.save(sys.argv[1])
