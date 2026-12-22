#!/usr/bin/env python3
"""Mặt dấu mộc (A05): stamp.raw 1100x500, 8 bit, đọc bởi shot.cpp."""
import sys
from PIL import Image, ImageDraw, ImageFont
W, H = 1100, 500
im = Image.new('L', (W, H)); d = ImageDraw.Draw(im)
d.rounded_rectangle((14, 14, W - 14, H - 14), 46, outline=255, width=20)
d.rounded_rectangle((48, 48, W - 48, H - 48), 28, outline=255, width=6)
for text, y, size in (('CHƯA ĐỦ', 158, 136), ('BẰNG CHỨNG', 330, 124)):
    f = ImageFont.truetype('fonts/BeVietnamPro-ExtraBold.ttf', size)
    d.text((W / 2, y), text, font=f, fill=255, anchor='mm')
open(sys.argv[1], 'wb').write(im.tobytes())
