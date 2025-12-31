from PIL import Image
import ctypes, time

lib = ctypes.CDLL('./mylib.dll')
lib.generate_rule.argtypes = [ctypes.c_int, ctypes.c_int, ctypes.c_int]
lib.generate_rule.restype = ctypes.POINTER(ctypes.c_char)

def generate_rule(rule_number: int, width: int, height: int) -> bytes:
    p = lib.generate_rule(rule_number, width, height)
    s = ctypes.cast(p, ctypes.c_char_p).value
    if s == None:
        return bytes()
    lib.free_memory_char(p)
    return s

width = 256 * 10 * 2
height = 128 * 8 * 2
result = generate_rule(90, width, height)
img_data = bytearray(width * height * 3)
for h in range(height):
    for w in range(width):
        for i in range(3):
            img_data[h * width * 3 + w * 3 + i] = result[h * width + w] * 100

img = Image.frombytes('RGB', (width, height), img_data)
img.save('sierpinski.png')