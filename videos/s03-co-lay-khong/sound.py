#!/usr/bin/env python3
"""Âm thanh S3. Mốc trùng với hằng số đầu shot.cpp.  Usage: python3 sound.py out.wav DURATION"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'chung'))
import numpy as np
from amthanh import *
DUR = float(sys.argv[2]); m = Mix(DUR); add = m.add
FIRST, EACH, HIT, WHY, MEET, CLOSE, GONE, OUT_A, OUT_B, CARD_A = 4.2, 4.2, 1.9, 16.8, 18.6, 20.2, 21.9, 23.3, 24.6, 26.6
s = lambda i: FIRST + EACH * i
hit = lambda i: s(i) + HIT
def tone(f0, f1, dur, decay=0.):
    x = np.arange(int(SR * dur)) / SR
    return np.sin(2 * np.pi * (f0 * x + (f1 - f0) * x * x / (2 * dur))) * np.sin(np.pi * x / dur)**.6 * np.exp(-x * decay)
# --- Nhạc: ấm, nhịp ba; 6 nốt mỗi 2,1 s nên hai ô nhịp vừa một trạm 4,2 s ---
G = {'C': (48, 64, 67, 72), 'Am': (45, 60, 64, 69), 'F': (41, 60, 65, 69), 'G': (43, 59, 62, 67), 'Em': (40, 59, 64, 67), 'Dm': (38, 57, 62, 65)}
def bar(at, name, g=1.):
    b, *u = G[name]
    add(pluck(midi(b), 2.2, 1.6), at, -.1, .2 * g)
    for k, n in enumerate((0, 1, 2, 1, 2)): add(pluck(midi(u[n]), 1.4, 1.7), at + .35 * (k + 1), .3 * (-1)**k, .105 * g)
bar(0, 'Am', .9); bar(2.1, 'Em', .9)                                             # câu hỏi: hơi lo
for i, p in enumerate((('F', 'C'), ('Dm', 'Am'), ('F', 'G'))): bar(s(i), p[0]); bar(s(i) + 2.1, p[1])
bar(WHY, 'Am', .8); bar(WHY + 2.1, 'Dm', .8); bar(WHY + 4.2, 'G', .9)
bar(OUT_A - .2, 'F', 1.1); bar(OUT_A + 1.7, 'G', 1.1)
for k, n in enumerate((48, 55, 64, 67, 72, 76)): add(pluck(midi(n), 3.3, .5), CARD_A + .1 + .06 * k, .1 * (k - 2.5), .15)
# --- Lá thư: rút giấy, bút viết, dấu hỏi bật ---
add(rustle(1.1, 700, 5500), 0, 0, .12)
for k in range(5): add(rustle(.34, 2200, 7500), .12 + .24 * k, -.2 + .1 * k, .035)
add(tone(420, 980, .16), .5, .3, .16); add(tap(520, .2, .08), .66, .3, .18)
# --- Chuyển trạm và con dấu ---
for i in range(4):
    add(whoosh(.75, 200, 1100), s(i) - .4, 0, .05); add(rustle(.25), s(i) + .15, 0, .04)
for i in range(3):
    h = hit(i); x = np.arange(int(SR * .45)) / SR
    add(whoosh(.5), h - .5, .4, .045)
    add(np.sin(2 * np.pi * (78 * x - 8 * np.exp(-x * 30))) * np.exp(-x * 12) + .4 * band(len(x), 300, 2200) * np.exp(-x * 75), h - .03, 0, .62)
    add(tap(230, .4, .15), h - .03, 0, .25); add(rustle(.18, 600, 3500), h + .15, .2, .045)
    add(pluck(midi((72, 74, 76)[i]), 1.4, 1.2), h + .06, 0, .12); add(pluck(midi((76, 77, 79)[i]), 1.4, 1.2), h + .16, .1, .1)   # nốt "không sao đâu"
# --- Bữa cơm: đũa chạm bát theo nhịp gắp; giường: vải; túi máu: giọt và dấu tích ---
for j in range(2):
    for k in range(6):                                                           # ph = .42 t + .5 j
        for ph, f, g in ((.1, 1900, .05), (.45, 2350, .06)):
            t0 = (k + ph - .5 * j) / .42
            if s(0) + .3 < t0 < s(1) - .4:
                x = np.arange(int(SR * .3)) / SR
                add(np.sin(2 * np.pi * f * x) * np.exp(-x * 26) + .5 * np.sin(2 * np.pi * f * 2.71 * x) * np.exp(-x * 40), t0, .5 * (2 * j - 1), g)
                add(tap(900, .5, .04), t0, .5 * (2 * j - 1), .07)
for t0 in (.3, 1.2, 2.9): add(rustle(.8, 250, 1500), s(1) + t0, 0, .05)
for t0 in (.45, 1.1, 1.75, 2.6, 3.2): add(tone(430, 760, .1, 8), s(2) + t0, .3, .09)
ck = hit(2) - 1.05
add(rustle(.16, 2500, 7500), ck + .05, -.1, .06); add(rustle(.24, 2500, 7500), ck + .35, .1, .07)
# --- Khay tế bào: tế bào lạ lăn vào, bạch cầu tụ lại, tan thành vụn giấy ---
for k in range(6): add(tap(150 + 12 * k, .2, .1), WHY + .6 + .22 * k, -.6 + .11 * k, .14)
add(tone(300, 210, .3), MEET, 0, .1)
for k in range(5): add(tone(520 + 60 * k, 640 + 70 * k, .13), MEET + .35 + .26 * k, .5 * np.sin(k * 2.2), .08)
add(rustle(.9, 900, 6500), CLOSE + .55, 0, .11); add(whoosh(.9, 400, 2400), CLOSE + .6, 0, .04)
for k, n in enumerate((67, 71, 74, 79)): add(pluck(midi(n), 1.6, 1), GONE - .1 + .11 * k, .15 * (k - 1.5), .1)
# --- Kết ---
add(whoosh(1.2, 180, 900), OUT_A, 0, .05)
for i in range(3):
    for j in (1, 2): add(tap((820, 170, 260)[i], .3), OUT_B + .14 * i + .42 * j, (-.3, .3, .3)[i], .13 / j)
add(rustle(.7, 500, 5000), CARD_A - .1, 0, .12); add(tap(120, .3, .2), CARD_A + .5, 0, .2)
m.save(sys.argv[1])
