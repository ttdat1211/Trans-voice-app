#!/usr/bin/env python3
"""Chữ in lên vật thể 3D. chu.py OUT.raw OUT.hpp : mặt nạ 8 bit và tên enum cho shot.cpp."""
import os, struct, sys
from PIL import Image, ImageDraw, ImageFont
F = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fonts', 'BeVietnamPro-%s.ttf')
B, M = 'ExtraBold', 'Medium'
T = {}                                                   # tên: (rộng, cao, [(chữ, x, y, cỡ, kiểu, neo)], khung)
def one(k, s, w, h, size, font=B, frame=0):
    n = s.split('\n'); lh = size * 1.32
    T[k] = (w, h, [(x, w / 2, h / 2 + (i - (len(n) - 1) / 2) * lh, size, font, 'mm') for i, x in enumerate(n)], frame)
one('C1', 'Tại thức khuya đấy.', 1000, 200, 86); one('C2', 'Uống trà sữa cho lắm vào.', 1200, 200, 86); one('C3', 'Tắm đêm nhiều quá mà.', 1060, 200, 86)
T['QUOTE'] = (1300, 700, [('“Chưa có đủ bằng chứng', 650, 170, 92, B, 'mm'), ('khoa học”', 650, 295, 92, B, 'mm'), ('BS CKII Tô Phước Hải, BV An Bình', 650, 480, 50, M, 'mm'), ('Tiền Phong, 13/12/2026', 650, 560, 50, M, 'mm')], 0)
for k, a, b in (('G1', 'Bệnh bạch cầu', 'từ tủy xương'), ('G2', 'U lympho', 'từ hệ bạch huyết'), ('G3', 'Đa u tủy', 'từ tương bào')):
    T[k] = (900, 330, [(a, 450, 115, 108, B, 'mm'), (b, 450, 240, 66, M, 'mm')], 0)
for k, s in (('V1', '3.754'), ('V2', '3.284'), ('V3', '725')): one(k, s, 520, 200, 150)
for k, s in (('L1', 'Bạch cầu'), ('L2', 'U lympho'), ('L3', 'Đa u tủy')): one(k, s, 520, 130, 88)
one('HS', 'QĐ. Hoàng Sa', 700, 120, 80, M); one('TS', 'QĐ. Trường Sa', 700, 120, 80, M)
one('COT1', 'LÀM TĂNG NGUY CƠ', 1300, 170, 104); one('COT2', 'ĐANG ĐIỀU TRA', 1300, 170, 104); one('COT3', 'LỜI ĐỒN', 1300, 170, 104)
for k, s in (('N1', 'Bức xạ\nliều cao'), ('N2', 'Benzen'), ('N3', 'Một số hội\nchứng di truyền'), ('N4', 'Một số thuốc\nhóa trị'), ('N5', 'Thuốc lá'), ('N6', 'X-quang, CT\nliều thấp'),
             ('N7', 'PFAS'), ('N8', 'Thuốc trừ sâu\ntrong nhà'), ('N9', 'Thức khuya'), ('N10', 'Trà sữa'), ('N11', 'Tắm đêm')): one(k, s, 640, 220, 78)
one('ST1', 'CÓ BẰNG CHỨNG', 900, 220, 84, B, 1); one('ST2', 'CHƯA CHẮC', 900, 220, 118, B, 1); one('ST3', 'CHƯA ĐỦ BẰNG CHỨNG', 1100, 220, 76, B, 1)
T['KL'] = (800, 800, [('KHÔNG', 400, 310, 162, B, 'mm'), ('LÂY', 400, 505, 190, B, 'mm')], 2)
def lst(k, head, rows):
    T[k] = (1200, 1200, [(head, 90, 120, 104, B, 'lm')] + [(('– ' + r), 90, 290 + 135 * i, 62, M, 'lm') for i, r in enumerate(rows)], 0)
lst('LS1', 'NÊN ĐI KHÁM', ['Mệt mỏi, xanh xao, chóng mặt', 'Dễ bầm tím, chảy máu cam', 'Sốt, nhiễm trùng kéo dài', 'Nổi hạch ở cổ, nách', 'Đau xương khớp', 'Sụt cân, đổ mồ hôi đêm'])
lst('LS2', 'CẤP CỨU NGAY', ['Chảy máu không cầm', 'Khó thở', 'Ngất', 'Sốt cao kèm mệt lả'])
one('END', 'Trong nhiều trường hợp,\nkhông ai có lỗi cả.', 1300, 700, 98)
for i in '123': one('D' + i, i, 300, 300, 230)
out = open(sys.argv[1], 'wb'); out.write(struct.pack('<i', len(T)))
for k, (w, h, rows, fr) in T.items():
    im = Image.new('L', (w, h)); d = ImageDraw.Draw(im)
    if fr == 1: d.rounded_rectangle((12, 12, w - 12, h - 12), 34, outline=255, width=14)
    if fr == 2: d.ellipse((10, 10, w - 10, h - 10), outline=255, width=24); d.ellipse((52, 52, w - 52, h - 52), outline=255, width=7)
    for s, x, y, size, f, anc in rows:
        ft = ImageFont.truetype(F % f, size); L = d.textlength(s, font=ft)
        if L > w - (70 if anc == 'mm' else x + 30): print(f'CHỮ TRÀN {k}: {L:.0f}/{w}', file=sys.stderr)
        d.text((x, y), s, font=ft, fill=255, anchor=anc)
    out.write(struct.pack('<ii', w, h)); out.write(im.tobytes())
open(sys.argv[2], 'w').write('#pragma once\nenum Tex{NONE=-1,' + ','.join('T_' + k for k in T) + '};\n')
