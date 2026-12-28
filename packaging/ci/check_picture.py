#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Pavel Švec
# SPDX-License-Identifier: GPL-2.0-or-later
"""Fail unless the PNG shows a wave: many pixels must differ from the plain background."""
import struct
import sys
import zlib


def rows(data):
    assert data[:8] == b"\x89PNG\r\n\x1a\n", "not a PNG"
    pos, packed = 8, b""
    while pos < len(data):
        size, kind = struct.unpack(">I4s", data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + size]
        if kind == b"IHDR":
            width, height, depth, colour, _, _, interlace = struct.unpack(">IIBBBBB", body)
        elif kind == b"IDAT":
            packed += body
        pos += size + 12
    assert depth == 8 and colour in (2, 6) and not interlace, "unexpected PNG format"
    bpp = 4 if colour == 6 else 3
    raw, stride, previous = zlib.decompress(packed), width * bpp, bytearray(width * bpp)
    for y in range(height):
        start = y * (stride + 1)
        method, line = raw[start], bytearray(raw[start + 1:start + 1 + stride])
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            b = previous[i]
            if method == 1:
                line[i] = (line[i] + a) & 255
            elif method == 2:
                line[i] = (line[i] + b) & 255
            elif method == 3:
                line[i] = (line[i] + (a + b) // 2) & 255
            elif method == 4:
                c = previous[i - bpp] if i >= bpp else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        previous = line
        yield [tuple(line[i:i + 3]) for i in range(0, stride, bpp)]


pixels = [p for row in rows(open(sys.argv[1], "rb").read()) for p in row]
background = pixels[0]
share = sum(max(abs(a - b) for a, b in zip(p, background)) > 24 for p in pixels) / len(pixels)
print(f"background {background}, wave covers {share:.1%} of the picture")
sys.exit(0 if 0.03 < share < 0.97 else 1)
