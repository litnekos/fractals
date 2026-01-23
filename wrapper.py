import ctypes

_fractals_lib = ctypes.CDLL('./fractals.dll')

_fractals_lib.generate_mandelbrot.argtypes = (ctypes.c_int, ctypes.c_int)
_fractals_lib.generate_mandelbrot.restype = ctypes.POINTER(ctypes.c_char)

def generate_mandelbrot(width: int, height: int) -> bytes:
    p = _fractals_lib.generate_mandelbrot(width, height)
    res = bytes(ctypes.cast(p, ctypes.POINTER(ctypes.c_char * (width * height * 3))).contents)
    _fractals_lib.free_memory(p)
    return res

_fractals_lib.generate_rule.argtypes = [ctypes.c_int, ctypes.c_int, ctypes.c_int]
_fractals_lib.generate_rule.restype = ctypes.POINTER(ctypes.c_char)

def generate_rule(rule_number: int, width: int, height: int) -> bytes:
    p = _fractals_lib.generate_rule(rule_number, width, height)
    s = ctypes.cast(p, ctypes.c_char_p).value
    _fractals_lib.free_memory(p)
    if s == None:
        return bytes()
    return s


import zlib
import struct

def _make_chunk(name: bytes, data: bytes = b''):
    return struct.pack('>I', len(data)) + name + data + struct.pack('>I', zlib.crc32(name + data))

def save_png(filename: str, width: int, height: int, data: bytes):
    signature = b'\x89PNG\r\n\x1A\n'

    img_data = bytearray()
    for i in range(height):
        img_data += b'\x00'
        img_data += data[i * width * 3 : (i + 1) * width * 3]

    ihdr = _make_chunk(b'IHDR', struct.pack('>2I5B', width, height, 8, 2, 0, 0, 0))
    idat = _make_chunk(b'IDAT', zlib.compress(img_data))
    iend = _make_chunk(b'IEND')
    with open(filename, 'wb') as img:
        img.write(signature)
        img.write(ihdr)
        img.write(idat)
        img.write(iend)