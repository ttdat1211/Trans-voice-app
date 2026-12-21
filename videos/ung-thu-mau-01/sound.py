#!/usr/bin/env python3
"""45 s mix for cells.cpp: soft pulse of circulation, one chime per abnormal division,
a pad that darkens while the crowd grows and resolves warm at the end.
Usage: python3 sound.py out.wav"""
import sys, wave
import numpy as np

SR, DUR, FPS = 48000, 45.0, 24
t = np.arange(int(SR * DUR)) / SR
out = np.zeros_like(t)

def ease(a, b, x):
    u = np.clip((x - a) / (b - a), 0, 1)
    return u * u * (3 - 2 * u)

def tone(hz, amp):
    return np.sin(2 * np.pi * hz * (1 + .002 * np.sin(2 * np.pi * .23 * t)) * t) * amp

# Same beats as cells.cpp (frames -> seconds)
SPLIT0, GAP, GENS = 372 / FPS, 34 / FPS, 6
crowd = ease(440 / FPS, 720 / FPS, t)
soft = ease(744 / FPS, 800 / FPS, t)
warm = ease(880 / FPS, 980 / FPS, t)

# Pad: A minor colour that thins as the crowd grows, then C major warmth.
calm = 1 - .55 * crowd
pad = (tone(110.0, .09) + tone(164.81, .06) + tone(220.0, .05) * calm + tone(261.63, .04) * calm) * (1 - warm)
pad += (tone(130.81, .09) + tone(196.0, .07) + tone(261.63, .06) + tone(329.63, .045) + tone(392.0, .03)) * warm
out += pad * (.75 + .25 * (1 - soft) + .3 * warm)

# Circulation pulse: soft low thump every ~1.1 s, fading out with the healthy cells.
period = 1.1
for k in range(int(DUR / period)):
    s = .4 + k * period
    x = t - s
    m = (x >= 0) & (x < .5)
    amp = .22 * (1 - .8 * crowd[min(int(s * SR), len(t) - 1)]) * (1 - warm[min(int(s * SR), len(t) - 1)])
    out[m] += np.sin(2 * np.pi * 55 * x[m] * (1 - .3 * x[m])) * np.exp(-x[m] / .09) * amp

# A soft glassy chime for every division, each a little lower.
for g in range(GENS):
    s = SPLIT0 + g * GAP
    x = t - s
    m = x >= 0
    hz = 880 * (0.94 ** g)
    env = np.exp(-np.clip(x, 0, None) / .55) * m
    out += (np.sin(2 * np.pi * hz * x) + .35 * np.sin(2 * np.pi * hz * 2.01 * x)) * env * .12

# Small rise into the closing message.
x = t - 38.0
m = x >= 0
out += np.sin(2 * np.pi * 523.25 * x) * np.exp(-np.clip(x, 0, None) / 1.8) * m * .08

fade = ease(0, 2.5, t) * (1 - ease(DUR - 2.5, DUR, t))
out *= fade
room = out.copy()
for d, a in [(.037, .3), (.071, .22), (.113, .15), (.17, .1), (.26, .06)]:
    n = int(d * SR)
    room[n:] += out[:-n] * a
room /= np.max(np.abs(room)) / .8
pcm = (room * 32767).astype(np.int16)
with wave.open(sys.argv[1], 'wb') as w:
    w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR)
    w.writeframes(np.stack([pcm, pcm], 1).tobytes())
