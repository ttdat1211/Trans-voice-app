#!/usr/bin/env python3
"""Âm thanh L1: nhạc nền và tiếng giấy tổng hợp bằng code, đặt dưới giọng trong giong/01..08*.wav.
sound.py OUT.wav   (cần đủ 8 file giọng).  Giọng -16 LUFS, nền -26 LUFS; mức tổng chỉnh ở build.sh."""
import glob, os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(HERE, '..', 'chung')]
import numpy as np
from amthanh import *
import moc
SEC = moc.sections(); DUR = SEC[-1][0] + SEC[-1][1]; m = Mix(DUR); add = m.add
P = lambda i, k, o=0.: SEC[i - 1][0] + SEC[i - 1][2][k] + o
A = lambda i: SEC[i - 1][0]
def lufs(path):
    r = subprocess.run(['ffmpeg', '-hide_banner', '-nostats', '-i', path, '-af', 'ebur128', '-f', 'null', '-'], capture_output=True, text=True).stderr
    return float(re.findall(r'I:\s+(-?[\d.]+) LUFS', r)[-1])
def read(path):
    r = subprocess.run(['ffmpeg', '-loglevel', 'error', '-i', path, '-ac', '1', '-ar', str(SR), '-f', 'f32le', '-'], capture_output=True, check=True)
    return np.frombuffer(r.stdout, '<f4').astype(float)
# --- Nhạc: mỗi phần một vòng hòa âm và độ dày riêng ---
G = {'C': (48, 64, 67, 72), 'Am': (45, 60, 64, 69), 'F': (41, 60, 65, 69), 'G': (43, 59, 62, 67), 'Em': (40, 59, 64, 67), 'Dm': (38, 57, 62, 65)}
MOOD = [('Am Em F G', 3.2, 3), ('C Am F G', 2.8, 5), ('F C Dm G', 2.4, 6), ('Am Dm Em Am', 3.0, 4), ('F Am Dm C', 4.0, 3), ('C F Am G', 2.8, 5), ('Am F C G', 3.0, 4), ('F G C C', 3.4, 4)]
for (a, d, _), (seq, bar, dens) in zip(SEC, MOOD):
    seq = seq.split(); n = int((d - 1.5) / bar)
    for b in range(n):
        lo, *u = G[seq[b % 4]]; at = a + .3 + b * bar; g = .75 + .25 * np.sin(b * .8)
        add(pluck(midi(lo), min(3.4, bar), 1.3), at, -.1, .17 * g)
        for k in range(1, dens): add(pluck(midi(u[(k * 2 + b) % 3] + (12 if (b // 4) % 3 == 2 and k == dens - 1 else 0)), 1.9, 1.4), at + bar * k / dens, .35 * (-1)**k, .085 * g)
# --- Tiếng giấy: cùng mốc với shot.cpp ---
def stamp(t, g=.5):
    x = np.arange(int(SR * .45)) / SR; add(whoosh(.4), t - .4, .2, .04 * g)
    add(np.sin(2 * np.pi * (78 * x - 8 * np.exp(-x * 30))) * np.exp(-x * 12) + .4 * band(len(x), 300, 2200) * np.exp(-x * 75), t - .03, 0, .5 * g)
def paper(t, pan=0., g=.08): add(rustle(.35, 900, 6500), t - .3, pan, g); add(tap(210, .3), t, pan, g * 2)
for a, d, _ in SEC[1:]: add(whoosh(.9, 200, 1300), a - .5, 0, .05); add(rustle(.5, 600, 5000), a - .3, 0, .06)
for i in range(3): paper(A(1) + .15 + 1.55 * i, -.3, .1)
for i in range(5): paper(P(1, 1, .4 + 1.3 * i), -.4, .05)
paper(P(1, 3, .4), -.2, .12); add(tap(110, .2, .25), P(1, 4, 1.2), -.2, .3)
for i in range(3): paper(P(2, 1 + i, .3), .4 * (i - 1), .09)
for t0 in (P(2, 6, 3), P(2, 7, .3), P(2, 7, 4)):
    for k in range(9): add(tap(240 + 22 * k, .4, .06), t0 + .14 * k, .4, .06)
for i, n in enumerate((67, 71, 74)):
    for k in range(4): add(tap(260 + 60 * i, .1, .1), P(3, 3 + i, .33 + .65 * k), .2, .12)
    add(pluck(midi(n), 1.6, 1), P(3, 3 + i, .1), .2, .09)
A3, B3 = P(3, 9), P(3, 11)
for i in range(1, 22): add(tap(170 - 3 * i, .15, .12), A3 + (B3 + 6 - A3) * np.log2(i + 1) / np.log2(23), .5 * np.sin(i * 2.1), .13)
x0, x1 = P(3, 0), P(3, 10); t = x0
while t < x1: add(tap(95, .35, .05), t, 0, .03); t += .588                           # băng chuyền
for i in range(11):
    w = P(4, 2 + i, .5) if i < 5 else P(4, 7, 3.8 + 3.2 * (i - 5)) if i < 8 else P(4, 8, .5 + .9 * (i - 8)); pan = -.3 if i < 5 else .3
    paper(w, pan, .08); stamp(w + 2.2 if i < 5 else w + 1.6 if i < 8 else P(4, 8, 5.2 + .5 * (i - 8)), .8 if i < 8 else .55)
add(pluck(midi(76), 2.4, .8), P(5, 2, 3), 0, .1); add(pluck(midi(75), 2.4, .8), P(5, 2, 3.25), .1, .08)
for k in range(3): add(tap(620, .15, .07), P(5, 4, 8.4 + 1.2 * k), .4, .09)
each = (P(6, 4) - P(6, 3)) / 4
for i in range(4): h = P(6, 3, each * i + 1.6); stamp(h, 1.); add(pluck(midi((72, 74, 76, 79)[i]), 1.8, 1), h + .1, 0, .12)
for a, b in ((P(7, 1, -.5), P(7, 2, -1.5)), (P(7, 3), P(7, 4, -.8))):
    for t in np.arange(a, b, .42): add(rustle(.28, 2400, 7500), t, -.1, .022)
for i in range(6): add(rustle(.6, 700, 7000), P(8, 1, 1.6 + .35 * i), .5 * (-1)**i, .07)
paper(P(8, 2, 2.4), 0, .12)
for i in range(3): add(tap(130, .3, .2), P(8, 4, 1 + 1.1 * i), .4 * (i - 1), .16); add(pluck(midi((67, 72, 76)[i]), 2.6, .7), P(8, 4, 1.2 + 1.1 * i), .3 * (i - 1), .12)
# --- Trộn với giọng ---
voice = np.zeros(m.n)
for i, (a, d, _) in enumerate(SEC, 1):
    v = glob.glob(os.path.join(HERE, 'giong', f'{i:02d}*.wav'))
    if not v: sys.exit(f'Thiếu giong/{i:02d}.wav')
    x = read(v[0]) * 10**((-16 - lufs(v[0])) / 20); k = int(a * SR); x = x[:m.n - k]; voice[k:k + len(x)] += x
with tempfile.TemporaryDirectory() as T:
    p = os.path.join(T, 'nen.wav'); m.save(p); raw = subprocess.run(['ffmpeg', '-loglevel', 'error', '-i', p, '-f', 'f32le', '-'], capture_output=True, check=True).stdout
    bed = np.frombuffer(raw, '<f4').reshape(-1, 2).astype(float)[:m.n] * 10**((-26 - lufs(p)) / 20)
e = np.convolve(np.abs(voice[::480]), np.hanning(60) / 30, 'same'); talk = np.interp(np.arange(m.n), np.arange(len(e)) * 480, np.clip(e / .02, 0, 1))
out = bed * (1.6 - .6 * talk)[:, None] + voice[:, None] * .93                         # giữa các câu nền nhỉnh lên 4 dB
with wave.open(sys.argv[1], 'wb') as w:
    w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR); w.writeframes((np.tanh(out * .7) / .7 * 32767 * .7).astype('<i2').tobytes())
