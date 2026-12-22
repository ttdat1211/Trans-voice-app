#!/usr/bin/env python3
"""Phụ đề .srt từ lời đọc và mốc từng đoạn.  phude.py OUT.srt"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); import moc
def cut(s):                           # chia câu dài thành các phần gần bằng nhau, ưu tiên ngắt ở dấu phẩy
    if len(s) <= 80: return [s]
    n = -(-len(s) // 76); aim = len(s) / n
    k = min((i for i, x in enumerate(s) if x == ' '), key=lambda i: abs(i - aim) - (14 if s[i - 1] in ',;' else 0) + (99 if i > 82 else 0))
    return [s[:k]] + cut(s[k + 1:])
def cues(text):                       # ngắt ở dấu câu, mỗi phụ đề tối đa 2 dòng, câu ngắn thì gộp
    res = []
    for s in re.sub(r'([.?!:]["”]?)\s+', '\\1\n', text.replace('\n', ' ')).split('\n'):
        for c in cut(s.strip()):
            if res and len(res[-1]) + len(c) < 80 and min(len(res[-1]), len(c)) < 26: res[-1] += ' ' + c
            else: res.append(c)
    return res
def wrap(c):
    if len(c) <= 42: return c
    k = min((i for i, x in enumerate(c) if x == ' '), key=lambda i: abs(i - len(c) / 2)); return c[:k] + '\n' + c[k + 1:]
ts = lambda t: f'{int(t//3600):02d}:{int(t//60)%60:02d}:{int(t)%60:02d},{int(t*1000)%1000:03d}'
n, o = 0, []
for f, (a, d, ps) in zip(sorted(glob.glob(os.path.join(HERE, 'loi-doc', '*.txt'))), moc.sections()):
    paras = open(f, encoding='utf-8').read().strip().split('\n\n')
    for p, s, e in zip(paras, ps, ps[1:] + [d - moc.GAP + .5]):
        cs = cues(p); w = [len(c.split()) + 1 for c in cs]; t, u = a + s, (e - s - .5) / sum(w)
        for c, k in zip(cs, w): n += 1; o.append(f'{n}\n{ts(t)} --> {ts(t + k*u - .04)}\n{wrap(c)}\n'); t += k * u
open(sys.argv[1], 'w', encoding='utf-8').write('\n'.join(o)); print(n, 'phụ đề')
