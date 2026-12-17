# SPDX-License-Identifier: GPL-3.0-only
"""The launcher's icon, drawn from the shapes below: a cut-corner tile of deep water with a porthole on it.

Nothing of the game is in it. The drawing method (flat shapes sampled on a 4 by 4 grid, written as a
Windows .ico) is that of Command Mission Recomp's launcher (github.com/desmou/MMXCMRecomp,
GPL-3.0-only), by the same maintainer, as Mega Man 8 Recomp's launcher has it.
"""
import math
import struct
import zlib

CENTRE = (31, 35)  # the porthole's


def circle(cx, cy, r, sides=32):
    """A circle, as a polygon of many sides."""
    return [(cx + r * math.cos(2 * math.pi * i / sides), cy + r * math.sin(2 * math.pi * i / sides)) for i in range(sides)]


def arc(cx, cy, r_out, r_in, start, end, steps=12):
    """A band of a ring, from one angle to another (degrees, clockwise from the right)."""
    out = [(cx + r_out * math.cos(math.radians(start + (end - start) * i / steps)),
            cy + r_out * math.sin(math.radians(start + (end - start) * i / steps))) for i in range(steps + 1)]
    inner = [(cx + r_in * math.cos(math.radians(end - (end - start) * i / steps)),
              cy + r_in * math.sin(math.radians(end - (end - start) * i / steps))) for i in range(steps + 1)]
    return out + inner


def bolts():
    """The ring's eight bolts."""
    return [((196, 214, 216), circle(CENTRE[0] + 19.5 * math.cos(math.pi / 4 * i + math.pi / 8),
                                     CENTRE[1] + 19.5 * math.sin(math.pi / 4 * i + math.pi / 8), 1.9, 10)) for i in range(8)]


# Coordinates on a 64-unit square, drawn in this order. Each shape has one flat, fully opaque colour.
SHAPES = [
    ((7, 22, 28), [(3, 0), (63, 0), (63, 53), (53, 63), (0, 63), (0, 4)]),     # the tile, and its lit corner
    ((13, 44, 54), [(3, 0), (51, 0), (0, 52), (0, 4)]),
    ((255, 146, 72), [(47, 4), (59, 4), (56, 7), (44, 7)]),                    # a lamp's line, as the launcher has
    ((52, 74, 80), circle(*CENTRE, 24)),                                       # the ring of steel
    ((112, 142, 148), arc(*CENTRE, 24, 16, 160, 290)),                         # lit on its upper left
    ((18, 32, 38), circle(*CENTRE, 16)),                                       # the groove, and the glass in it
    ((10, 58, 72), circle(*CENTRE, 14.5)),
    ((24, 104, 120), arc(*CENTRE, 12.5, 9, 195, 265)),                         # the glass's shine
    *bolts(),
    ((178, 236, 232), circle(36, 30, 2.6, 12)),                                # bubbles behind the glass
    ((178, 236, 232), circle(39, 24, 1.7, 10)),
    ((255, 146, 72), circle(50, 15, 3.4, 16)),                                 # the warning lamp
]


def rgba(size):
    """Sample each pixel on a 4×4 grid and retain transparency at the tile edges."""
    side = size * 4
    canvas = bytearray(side * side * 4)
    for color, points in SHAPES:
        scaled = [(x * side / 64, y * side / 64) for x, y in points]
        edges = list(zip(scaled, scaled[1:] + scaled[:1]))
        pixel = bytes((*color, 255))
        for row in range(side):
            y = row + 0.5
            xs = sorted(x1 + (y-y1) * (x2-x1) / (y2-y1)
                        for (x1, y1), (x2, y2) in edges if min(y1, y2) <= y < max(y1, y2))
            for first, last in zip(xs[::2], xs[1::2]):
                start, end = max(0, math.ceil(first - 0.5)), min(side, math.ceil(last - 0.5))
                if end > start:
                    offset = 4 * (row * side + start)
                    canvas[offset:offset + (end-start)*4] = pixel * (end-start)
    result = bytearray(size * size * 4)
    for y in range(size):
        for x in range(size):
            offset = (4*y*side + 4*x) * 4
            samples = b''.join(canvas[i:i+16] for i in range(offset, offset+4*side*4, side*4))
            count = sum(samples[3::4]) // 255
            if count:
                color = [sum(samples[channel::4]) // count for channel in range(3)]
                i = 4 * (y * size + x)
                result[i:i+4] = bytes((*color, (255 * count + 8) // 16))
    return bytes(result)


def icon_image(size, pixels):
    row_size = size * 4
    xor = bytearray()
    mask = bytearray()
    for y in reversed(range(size)):
        row = pixels[y*row_size:(y+1)*row_size]
        bgra = bytearray(row)
        bgra[0::4], bgra[2::4] = row[2::4], row[0::4]
        xor.extend(bgra)
        bits = bytearray(4 * ((size + 31) // 32))
        for x, alpha in enumerate(row[3::4]):
            if alpha == 0:
                bits[x // 8] |= 128 >> (x % 8)
        mask.extend(bits)
    return struct.pack('<IiiHHIIiiII', 40, size, 2*size, 1, 32, 0, len(xor), 0, 0, 0, 0) + xor + mask


def windows_icon(render=rgba):
    """Return the .ico file and the expected PE resources in directory order."""
    images = {size: icon_image(size, render(size)) for size in (16, 24, 32, 48, 64, 128, 256)}
    header = bytearray(struct.pack('<HHH', 0, 1, len(images)))
    position = len(header) + 16 * len(images)
    for size, image in images.items():
        dim = size % 256
        header.extend(struct.pack('<BBBBHHII', dim, dim, 0, 0, 1, 32, len(image), position))
        position += len(image)
    return bytes(header) + b''.join(images.values()), images


def png(size, render=rgba):
    """The icon as a PNG file (for the Linux launcher: its window, and its entry in the applications menu)."""
    pixels = render(size)
    rows = b"".join(b"\0" + pixels[y * size * 4:(y + 1) * size * 4] for y in range(size))

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0)) +
            chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b""))
