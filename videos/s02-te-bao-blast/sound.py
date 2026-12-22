#!/usr/bin/env python3
"""Âm thanh S2, tổng hợp hoàn toàn bằng code: đàn gảy nhẹ, máy giấy, tiếng giấy.
Mốc trùng với hằng số đầu shot.cpp.  Usage: python3 sound.py out.wav DURATION"""
import sys, wave
import numpy as np
SR = 48000; DUR = float(sys.argv[2]); N = int(SR * DUR)
t = np.arange(N) / SR
rng = np.random.default_rng(7)
L, R = np.zeros(N), np.zeros(N)
BUD, KIT, SPLIT, SPLIT_K = (.3, 2.2), (8, 10.7, 13.4), 16.5, 3.
SLOW_A, SLOW_B, WARM_A, CARD_A = 24., 32., 32.5, 39.9
SPACE, GATE = .76, 2.75

def ease(a, b, x):
    u = np.clip((x - a) / (b - a), 0, 1); return u * u * (3 - 2 * u)
def travel(x):
    d = SLOW_B - SLOW_A; u = np.clip((x - SLOW_A) / d, 0, 1)
    return np.where(x < SLOW_A, x, SLOW_A + d * (u - u**3 + .5 * u**4))
def add(sig, at, pan=0., gain=1.):
    i = int(at * SR)
    if i >= N or i < 0: return
    s = sig[:N - i] * gain
    L[i:i + len(s)] += s * np.sqrt(.5 * (1 - pan)); R[i:i + len(s)] += s * np.sqrt(.5 * (1 + pan))
def band(n, lo, hi):
    f = np.fft.rfft(rng.standard_normal(n)); hz = np.fft.rfftfreq(n, 1 / SR)
    f *= np.exp(-(lo / np.maximum(hz, 1))**4) * np.exp(-(hz / hi)**4)
    x = np.fft.irfft(f, n); return x / np.std(x)
def pluck(hz, dur=2.6, soft=1.):
    x = np.arange(int(SR * dur)) / SR
    s = sum(a * np.sin(2 * np.pi * hz * k * x) * np.exp(-x * (1.5 + 1.3 * k) * soft) for k, a in ((1, 1), (2, .32), (3, .12), (4.02, .05)))
    return s * np.minimum(1, x / .006) * np.minimum(1, (dur - x) / .1)
def rustle(dur, lo=900, hi=6500):                     # giấy sột soạt: nhiều hạt nhỏ không đều
    n = int(SR * dur); x = np.arange(n) / n
    grains = np.zeros(n)
    for _ in range(int(dur * 45)):
        i = rng.integers(0, n); m = int(SR * rng.uniform(.004, .03)); e = np.exp(-np.arange(m) / (m / 4)) * rng.uniform(.2, 1)
        grains[i:i + m] += e[:n - i]
    return band(n, lo, hi) * (grains + .12) * np.sin(np.pi * x)**.7
def tap(hz=190, bright=.25, dur=.12):                 # bìa cứng chạm nhẹ
    x = np.arange(int(SR * dur)) / SR
    return np.sin(2 * np.pi * hz * x * (1 - .8 * x)) * np.exp(-x * 45) + bright * band(len(x), 700, 4000) * np.exp(-x * 130)
def pop(hz):                                          # blast tách đôi: tiếng "bóp" trầm mềm
    x = np.arange(int(SR * .32)) / SR
    return np.sin(2 * np.pi * (hz * x + 70 * x * x)) * np.exp(-x * 13) * np.minimum(1, x / .012)

# --- Nhạc: đàn gảy, 3 đoạn (tò mò / nặng dần / ấm áp) ---
m = lambda n: 440 * 2**((n - 69) / 12)
bar = 2.4
A = [(57, 64, 69, 72), (53, 60, 69, 72), (48, 64, 67, 72), (55, 62, 67, 71)]
B = [(57, 64, 69, 72), (52, 59, 64, 67), (53, 57, 65, 69), (52, 59, 62, 68)]
C = [(53, 60, 65, 69), (48, 60, 64, 67), (55, 62, 67, 71), (48, 60, 64, 72)]
i = 0
while i * bar < 38:
    at = .15 + i * bar
    ch = (A if at < 16 else B if at < 31 else C)[i % 4]
    order, step = ([0, 2, 1, 3, 2, 1], bar / 6) if at < 24 else ([0, 1, 2, 3], bar / 4) if at < 31 else ([0, 2, 3], bar / 3)
    for j, k in enumerate(order):
        add(pluck(m(ch[k]), soft=.8), at + j * step + rng.uniform(-.008, .008), .5 * (k - 1.5) / 1.5, .15 if j else .2)
    i += 1
for f in (48, 60, 64, 67, 72): add(pluck(m(f), 4.4, .45), DUR - 4.4, 0, .15)
for f, g in ((41, .05), (48, .045), (60, .025), (64, .02)):  # đệm ấm khi máy dừng
    s = np.sin(2 * np.pi * m(f) * t + .3 * np.sin(2 * np.pi * .3 * t)) * ease(WARM_A, 36, t) * (1 - ease(DUR - 3, DUR, t)) * g
    L += s; R += s
drone = np.sin(2 * np.pi * m(40) * t) * .055 * ease(20, 30, t) * (1 - ease(31.5, 34, t)); L += drone; R += drone

# --- Máy giấy: nhịp bánh răng theo đúng quãng băng chạy, chậm dần rồi dừng ---
fine = np.linspace(0, DUR, 40000); run = travel(fine)
for k in range(1, int(run[-1] / .38) + 1):
    at = np.interp(k * .38, run, fine)
    if at < CARD_A: add(tap(150 + 12 * (k % 2), .5, .09), at, .3 * (-1)**k, .06)
v = np.gradient(travel(t), 1 / SR)
hum = band(N, 60, 240) * .012 * np.clip(v, 0, 1); L += hum; R += hum
for at in (SLOW_B - .1, SLOW_B + .22): add(tap(85, .2, .3), at, 0, .3)   # máy khựng lại
# Đi qua cổng tốt nghiệp: tiếng dập giấy nhỏ
for k in range(-6, 26):
    d = GATE + k * SPACE
    if 3.8 < d < 21: add(tap(420, .3, .08), d, .25, .07)
# --- Sự kiện ---
add(rustle(BUD[1] - BUD[0]), BUD[0], 0, .1)
for j, kt in enumerate(KIT):
    for h in range(4): add(tap((210, 165, 330)[j], .25), kt + .65 * (h + 1) - .02, (-.2, 0, .2)[j], .17 * .8**h)
for n in range(1, 16):
    at = SPLIT + SPLIT_K * np.log2(n + 1)
    add(pop(150 + 11 * (n * 5 % 7)), at - .12, .5 * np.sin(n * 2.1), .26 / (1 + n * .05))
    add(rustle(.35), at - .3, .5 * np.sin(n * 2.1), .035)
sw = rustle(.75, 500, 5000); add(sw, CARD_A - .1, 0, .13); add(tap(120, .3, .2), 40.4, 0, .22)
for a in (4.1, *KIT, 16.1, 19.2, 24, 28.5, 33.2): add(rustle(.25), a, 0, .045)   # nhãn chữ dán vào

# --- Phòng nhỏ + xuất ---
def room(x, ds):
    y = x.copy()
    for d, a in ds: k = int(d * SR); y[k:] += x[:-k] * a
    return y
L = room(L, [(.023, .2), (.047, .14), (.089, .1), (.151, .06)]); R = room(R, [(.029, .2), (.053, .14), (.097, .1), (.163, .06)])
fade = ease(0, .04, t) * (1 - ease(DUR - .8, DUR, t))
mix = np.stack([L, R], 1) * fade[:, None]
mix = np.tanh(mix / np.percentile(np.abs(mix), 99.9) * .9) * .8
with wave.open(sys.argv[1], 'wb') as w:
    w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR); w.writeframes((mix * 32767).astype('<i2').tobytes())
