from wrapper import generate_rule, save_png

width = 256 * 10 
height = 128 * 8
result = generate_rule(90, width, height)
img_data = bytearray(width * height * 3)
for h in range(height):
    for w in range(width):
        for i in range(3):
            img_data[h * width * 3 + w * 3 + i] = result[h * width + w] * 100

save_png('sierpinski.png', width, height, img_data)