#!/usr/bin/env python3
"""Dấu tròn KHÔNG LÂY: stamp.raw 800x800, 8 bit, đọc bởi shot.cpp."""
import sys
from PIL import Image, ImageDraw, ImageFont
W = 800
im = Image.new('L', (W, W)); d = ImageDraw.Draw(im)
d.ellipse((10, 10, W - 10, W - 10), outline=255, width=24)
d.ellipse((52, 52, W - 52, W - 52), outline=255, width=7)
for text, y, size in (('KHÔNG', 310, 162), ('LÂY', 505, 190)):
    d.text((W / 2, y), text, font=ImageFont.truetype('fonts/BeVietnamPro-ExtraBold.ttf', size), fill=255, anchor='mm')
open(sys.argv[1], 'wb').write(im.tobytes())
