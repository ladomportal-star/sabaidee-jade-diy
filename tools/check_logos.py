#!/usr/bin/env python3
"""Fail the build if an embedded logo is bigger than the firmware accepts
(MAX_FLASH_PICTURE_SIZE in main/display.c) - an oversize logo crashes at boot."""
import glob, re, sys, zlib

src = open('main/display.c').read()
w, h = map(int, re.search(r'#define MAX_FLASH_PICTURE_SIZE \((\d+) \* (\d+) \* sizeof', src).groups())
limit = w * h * 2
bad = 0
for f in sorted(glob.glob('logo/*.bin.gz')):
    d = zlib.decompress(open(f, 'rb').read())
    width, size = d[0], int.from_bytes(d[1:3], 'little')
    ok = 0 < size <= limit and len(d) - 3 == size and size % (2 * width) == 0
    print(f'{"OK " if ok else "BAD"} {f}: {width}x{size // (2 * width) if width else 0} = {size} bytes (limit {limit})')
    bad += not ok
sys.exit(1 if bad else 0)
