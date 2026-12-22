"""Âm thanh giấy dùng chung cho loạt video: tổng hợp bằng code, không dùng mẫu ngoài."""
import wave
import numpy as np
SR = 48000
rng = np.random.default_rng(7)
def ease(a, b, x):
    u = np.clip((x - a) / (b - a), 0, 1); return u * u * (3 - 2 * u)
def midi(n): return 440 * 2**((n - 69) / 12)
def band(n, lo, hi):
    f = np.fft.rfft(rng.standard_normal(n)); hz = np.fft.rfftfreq(n, 1 / SR)
    x = np.fft.irfft(f * np.exp(-(lo / np.maximum(hz, 1))**4) * np.exp(-(hz / hi)**4), n); return x / np.std(x)
def pluck(hz, dur=2.6, soft=1.):
    x = np.arange(int(SR * dur)) / SR
    s = sum(a * np.sin(2 * np.pi * hz * k * x) * np.exp(-x * (1.5 + 1.3 * k) * soft) for k, a in ((1, 1), (2, .32), (3, .12), (4.02, .05)))
    return s * np.minimum(1, x / .006) * np.minimum(1, (dur - x) / .1)
def rustle(dur, lo=900, hi=6500):
    n = int(SR * dur); x = np.arange(n) / n; g = np.zeros(n)
    for _ in range(int(dur * 45)):
        i = rng.integers(0, n); m = int(SR * rng.uniform(.004, .03)); g[i:i + m] += (np.exp(-np.arange(m) / (m / 4)) * rng.uniform(.2, 1))[:n - i]
    return band(n, lo, hi) * (g + .12) * np.sin(np.pi * x)**.7
def tap(hz=190, bright=.25, dur=.12):
    x = np.arange(int(SR * dur)) / SR
    return np.sin(2 * np.pi * hz * x * (1 - .8 * x)) * np.exp(-x * 45) + bright * band(len(x), 700, 4000) * np.exp(-x * 130)
def whoosh(dur, lo=250, hi=1600):
    n = int(SR * dur); x = np.arange(n) / n; return band(n, lo, hi) * np.sin(np.pi * x)**2
class Mix:
    def __init__(s, dur):
        s.dur, s.n = dur, int(SR * dur); s.t = np.arange(s.n) / SR; s.L, s.R = np.zeros(s.n), np.zeros(s.n)
    def add(s, sig, at, pan=0., gain=1.):
        i = int(at * SR)
        if 0 <= i < s.n:
            x = sig[:s.n - i] * gain; s.L[i:i + len(x)] += x * np.sqrt(.5 * (1 - pan)); s.R[i:i + len(x)] += x * np.sqrt(.5 * (1 + pan))
    def save(s, path):
        def room(x, ds):
            y = x.copy()
            for d, a in ds: k = int(d * SR); y[k:] += x[:-k] * a
            return y
        L = room(s.L, [(.023, .2), (.047, .14), (.089, .1), (.151, .06)]); R = room(s.R, [(.029, .2), (.053, .14), (.097, .1), (.163, .06)])
        m = np.stack([L, R], 1) * (ease(0, .03, s.t) * (1 - ease(s.dur - .8, s.dur, s.t)))[:, None]
        m = np.tanh(m / np.percentile(np.abs(m), 99.9) * .9) * .8
        with wave.open(path, 'wb') as w:
            w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR); w.writeframes((m * 32767).astype('<i2').tobytes())
