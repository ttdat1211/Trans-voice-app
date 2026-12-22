#!/usr/bin/env python3
"""Âm thanh tổng hợp: nhạc nền + hiệu ứng tại các mốc trong CUES.
Usage: python3 sound.py out.wav DURATION_SECONDS"""
import sys, wave
import numpy as np

SR = 48000
DUR = float(sys.argv[2])
t = np.arange(int(SR * DUR)) / SR
out = np.zeros_like(t)

# Mốc hiệu ứng (giây, cao độ Hz, độ lớn). Đồng bộ với hằng số trong shot.cpp.
CUES = [(2.0, 880, .5), (10.0, 660, .4)]

def ease(a, b, x):
    u = np.clip((x - a) / (b - a), 0, 1)
    return u * u * (3 - 2 * u)

def tone(hz, amp):
    return np.sin(2 * np.pi * hz * (1 + .002 * np.sin(2 * np.pi * .23 * t)) * t) * amp

# Nhạc nền: hợp âm Đô trưởng nhẹ, ấm dần.
grow = ease(0, DUR * .7, t)
out += tone(130.81, .09) + tone(196.0, .07) + tone(261.63, .05 * grow) + tone(329.63, .04 * grow)

# Hiệu ứng: tiếng chuông ngắn.
for s, hz, amp in CUES:
    x = t - s
    env = np.exp(-np.clip(x, 0, None) / .4) * (x >= 0)
    out += (np.sin(2 * np.pi * hz * x) + .3 * np.sin(2 * np.pi * hz * 2.01 * x)) * env * amp * .3

out *= ease(0, 2, t) * (1 - ease(DUR - 2, DUR, t))
room = out.copy()
for d, a in [(.037, .3), (.071, .2), (.113, .12), (.17, .08)]:
    n = int(d * SR); room[n:] += out[:-n] * a
room /= max(1e-9, np.max(np.abs(room))) / .8
pcm = (room * 32767).astype(np.int16)
with wave.open(sys.argv[1], 'wb') as w:
    w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR)
    w.writeframes(np.stack([pcm, pcm], 1).tobytes())
