#!/usr/bin/env python3
"""Chữ kiểu nhãn giấy dán. Tạo PNG trong suốt cho từng dòng của timeline.json và in ra
filter_complex của ffmpeg.  captions.py OUTDIR SCALE [GIÂY]
Có GIÂY: ghép tĩnh cho ảnh thử, in danh sách PNG đang hiện. Không có: in filter."""
import json, os, random, sys
from PIL import Image, ImageDraw, ImageFilter, ImageFont
out, scale = sys.argv[1], float(sys.argv[2])
at = float(sys.argv[3]) if len(sys.argv) > 3 else None
here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, here); import moc
d = json.load(open(os.path.join(here, 'timeline.json'), encoding='utf-8'))
SEC = moc.sections(); d['frames'] = int((SEC[-1][0] + SEC[-1][1]) * d['fps'])
def tg(v):                      # [phần, đoạn, lệch giây]; đoạn -1 = hết phần
    i, p, off = v; a, dur, ps = SEC[i - 1]; return round(a + (dur - .4 if p < 0 else ps[p]) + off, 3)
for c in d['captions']: c['start'], c['end'] = tg(c['tu']), tg(c['den'])
W, H = d['width'], d['height']
SAFE = 90                       # lề an toàn khung ngang
def font(style, size):
    name = 'Medium' if style == 'small' or size < 40 else 'ExtraBold'
    return ImageFont.truetype(os.path.join(here, 'fonts', f'BeVietnamPro-{name}.ttf'), size)
def label(i, c):
    style, size = c.get('style', 'label'), c['size']
    f, gap = font(style, size), int(size * .3)
    probe = ImageDraw.Draw(Image.new('L', (4, 4)))
    box = probe.multiline_textbbox((0, 0), c['text'], font=f, spacing=gap, align='center')
    tw, th = box[2] - box[0], box[3] - box[1]
    if tw > W - 2 * SAFE: print(f'CHỮ TRÀN {tw}px: {c["text"]!r}', file=sys.stderr)
    px, py = (18, 10) if style == 'small' else (40, 28)
    w, h = int(tw + 2 * px), int(th + 2 * py)
    im = Image.new('RGBA', (w + 60, h + 60))
    if style != 'card':
        rnd = random.Random(i)
        j = lambda: rnd.uniform(-2.5, 2.5)
        n = max(4, w // 26); m = max(3, h // 26)
        pts = [(30 + w * k / n, 30 + j()) for k in range(n)] + [(30 + w + j(), 30 + h * k / m) for k in range(m)] \
            + [(30 + w - w * k / n, 30 + h + j()) for k in range(n)] + [(30 + j(), 30 + h - h * k / m) for k in range(m)]
        sh = Image.new('L', im.size); ImageDraw.Draw(sh).polygon([(x + 5, y + 9) for x, y in pts], fill=110)
        im.paste((40, 25, 20, 255), (0, 0), sh.filter(ImageFilter.GaussianBlur(7)))
        ImageDraw.Draw(im).polygon(pts, fill=(255, 251, 242, 255 if style == 'label' else 225))
    ImageDraw.Draw(im).multiline_text((30 + px - box[0], 30 + py - box[1]), c['text'], font=f, spacing=gap,
                                      align='center', fill=c.get('color', '#1F1F1F'))
    if style == 'label': im = im.rotate((-1.2, .9)[i % 2], Image.BICUBIC, expand=True)
    x, y = (W - im.width) // 2 if c.get('x') is None else c['x'] - 30, c.get('y', 60) - 30
    if at is not None or scale != 1: im = im.resize((round(im.width * scale), round(im.height * scale)), Image.LANCZOS)
    p = os.path.join(out, f'cap{i}.png'); im.save(p)
    return p, round(x * scale), round(y * scale)
items = [(c, *label(i, c)) for i, c in enumerate(d['captions'])]
if at is not None:
    base = Image.open(os.path.join(out, 'frame.png')).convert('RGBA')
    for c, p, x, y in items:
        if c['start'] <= at < c['end']: base.alpha_composite(Image.open(p), (x, y))
    base.convert('RGB').save(os.path.join(out, 'frame.png')); sys.exit()
# Nhãn trượt nhẹ vào chỗ trong 0,2 s (đầu phim hiện ngay để làm hook).
chain, last = [], '0:v'
for n, (c, p, x, y) in enumerate(items):
    a, b = c['start'], c['end']
    q = p.replace('\\', '/').replace(':', '\\:')          # ổ đĩa Windows
    chain.append(f"movie='{q}'[c{n}]")
    slide = f"{y}" if a == 0 or c.get('style') == 'small' else f"{y}-40*pow(1-min((t-{a})/0.2\\,1)\\,2)"
    chain.append(f"[{last}][c{n}]overlay=x={x}:y='{slide}':eof_action=repeat:enable='gte(t,{a})*lt(t,{b})'[v{n}]")
    last = f'v{n}'
print(';'.join(chain) + f';[{last}]format=yuv420p[out]')
