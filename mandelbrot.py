from wrapper import generate_mandelbrot, save_png

width = 256 * 10
height = 128 * 10
img_data = generate_mandelbrot(width, height)
save_png('mandelbrot.png', width, height, img_data)