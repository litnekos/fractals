import ctypes
import math
from PIL import Image

lib = ctypes.CDLL('./mylib.dll')
lib.gen_mandelbrot.argtypes = (ctypes.c_int, ctypes.c_int)
lib.gen_mandelbrot.restype = ctypes.POINTER(ctypes.c_char)
def generate_mandelbrot(width: int, height: int) -> bytes:
    p = lib.gen_mandelbrot(width, height)
    res = bytes(ctypes.cast(p, ctypes.POINTER(ctypes.c_char * (width * height * 3))).contents)
    lib.free_memory_char(p)
    return res

width = 256 * 10
height = 128 * 10
img_data = generate_mandelbrot(width, height)
img = Image.frombytes('RGB', (width, height), img_data)
img.save('mandelbrot.png')