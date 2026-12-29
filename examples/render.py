#!/usr/bin/env python3
import ctypes as C
from pathlib import Path
import os, sys, zlib, struct

root = Path(__file__).resolve().parents[1]
render = C.CDLL(os.environ.get('GBA_VFX_LIBRARY', str(root / 'build/libgba_vfx.so'))).gba_vfx_render
render.argtypes = [C.c_int, C.c_float, C.c_float, C.c_float, C.c_float, C.c_uint, C.c_void_p, C.c_size_t]
render.restype = C.c_int
w, h = 320, 180
move = int(sys.argv[1]) if len(sys.argv) > 1 else 202
time = float(sys.argv[2]) if len(sys.argv) > 2 else .3
buf = (C.c_ubyte * (w*h*8))()
if render(move, time, .08, .5, max(0, time-.5) if time >= .5 else -1, 0, buf, len(buf)):
    raise SystemExit('Invalid effect or time')
def chunk(kind, data):
    return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
for i, name in enumerate(('back','front')):
    layer=bytes(buf[i*w*h*4:(i+1)*w*h*4])
    scan=b''.join(b'\0'+layer[y*w*4:(y+1)*w*4] for y in range(h))
    data=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',w,h,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(scan))+chunk(b'IEND',b'')
    Path(f'{name}.png').write_bytes(data)
