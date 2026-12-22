#!/usr/bin/env python3
"""Mốc thời gian L1. Có giong/NN*.wav thì dùng độ dài thật và khoảng lặng thật; chưa có thì ước tính.
moc.py OUT.txt  -> mỗi dòng một phần: bắt đầu, độ dài, rồi giây bắt đầu của từng đoạn văn (tính trong phần)."""
import glob, os, re, subprocess, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); GAP = 1.0
def silences(path):
    sr = 16000                                            # đọc qua ffmpeg nên nhận mọi kiểu WAV
    raw = subprocess.run(['ffmpeg', '-loglevel', 'error', '-i', path, '-ac', '1', '-ar', str(sr), '-f', 'f32le', '-'], capture_output=True, check=True).stdout
    x = np.frombuffer(raw, '<f4'); n = len(x)
    k = sr // 50; e = np.sqrt((x[:len(x) // k * k].reshape(-1, k)**2).mean(1)); q = e < max(.004, np.percentile(e, 90) * .05)
    out, a = [], None
    for i, s in enumerate(np.append(q, False)):
        if s and a is None: a = i
        if not s and a is not None:
            if i - a >= 12: out.append(i * .02)          # điểm bắt đầu nói lại
            a = None
    return n / sr, out
def sections():
    t, res = 0., []
    for p in sorted(glob.glob(os.path.join(HERE, 'loi-doc', '*.txt'))):
        paras = open(p, encoding='utf-8').read().strip().split('\n\n')
        d = [len(re.findall(r'[\wÀ-ỹ]+', x)) * .3 + .6 for x in paras]
        st = np.concatenate([[0], np.cumsum(d)]); dur = st[-1] - .6; st = st[:-1]
        v = glob.glob(os.path.join(HERE, 'giong', os.path.basename(p)[:2] + '*.wav'))
        if v:
            real, sil = silences(v[0]); st = st * real / dur; dur = real
            for i in range(1, len(st)):
                near = [s for s in sil if abs(s - st[i]) < 3 and s > st[i - 1] + .5]
                if near: st[i] = min(near, key=lambda s: abs(s - st[i]))
        res.append((t, dur + GAP, [round(float(s), 3) for s in st])); t += dur + GAP
    return res
if __name__ == '__main__':
    r = sections(); open(sys.argv[1], 'w').write('\n'.join(' '.join(f'{x:.3f}' for x in (a, d, *p)) for a, d, p in r) + '\n')
    print(f'{r[-1][0] + r[-1][1]:.1f} giây')
