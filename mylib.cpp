#include <cmath>
#include <stdio.h>

inline bool match_rule(int rule_number, bool prev, bool cur, bool next)
{
    return (rule_number >> ((prev << 2) + (cur << 1) + next)) & 1;
}

struct Complex
{
    double real;
    double imaginary;
};

extern "C"
{
    char *generate_rule(int rule_number, int width, int height)
    {
        char *res = new char[width * height];
        // for (int i = 0; i < width; ++i)
        // {
        //     res[i] = 0;
        // }
        res[width / 2] = 1;
        for (int i = 1; i < height; ++i)
        {
            int first_element_index = (i - 1) * width;
            int last_element_index = (i - 1) * width + width - 1;
            res[first_element_index] = match_rule(rule_number, res[last_element_index], res[first_element_index], res[first_element_index + 1]);
            for (int j = 1; j < width - 1; ++j)
            {
                int cur = (i - 1) * width + j;
                res[i * width + j] = match_rule(rule_number, res[cur - 1], res[cur], res[cur + 1]);
            }
            res[last_element_index] = match_rule(rule_number, res[last_element_index - 1], res[last_element_index], res[first_element_index]);
        }
        for (int i = 0; i < width * height; ++i)
        {
            res[i] += 1;
        }
        return res;
    }
    // z = a + bi
    // z(n+1) = z(n) ** 2 + c
    // z(0) = 0
    Complex mandelbrot_equation(int n, Complex c)
    {
        Complex res{0, 0};
        double old_real;
        double old_imaginary;
        for (int i = 0; i < n; ++i)
        {
            old_real = res.real;
            old_imaginary = res.imaginary;
            res.real = old_real * old_real - old_imaginary * old_imaginary + c.real;
            res.imaginary = old_real * old_imaginary * 2 + c.imaginary;
        }
        return res;
    }

    double sigmoid(double x)
    {
        return 1.0 / (1.0 + std::exp(-x));
    }

    unsigned char *gen_mandelbrot(int width, int height)
    {

        const auto n = 50;
        const auto NUM_OF_COLORS = 3;
        double x, y;
        auto fill_color = 0;
        auto img = new unsigned char[width * height * NUM_OF_COLORS];
        for (int h = 0; h < height; ++h)
        {
            for (int w = 0; w < width; ++w)
            {
                x = w / (double)width * 3 - 2;
                y = h / (double)height * 2 - 1;

                Complex z{0, 0};
                double old_real;
                double old_imaginary;
                int iteration = 0;
                for (iteration = 0; iteration < n; ++iteration)
                {
                    if (z.real * z.real + z.imaginary * z.imaginary > 4) break;
                    old_real = z.real;
                    old_imaginary = z.imaginary;
                    z.real = old_real * old_real - old_imaginary * old_imaginary + x;
                    z.imaginary = old_real * old_imaginary * 2 + y;
                }

                auto res = z.real * z.real + z.imaginary * z.imaginary;
                if (res > 4 )
                    fill_color = ((float)iteration / n) * 255;
                else
                    fill_color = 0;
                img[h * width * NUM_OF_COLORS + w * NUM_OF_COLORS + 0] = fill_color;
                img[h * width * NUM_OF_COLORS + w * NUM_OF_COLORS + 1] = fill_color;
                img[h * width * NUM_OF_COLORS + w * NUM_OF_COLORS + 2] = fill_color;
            }
        }
        return img;
    }

    void free_memory_char(char *ptr)
    {
        delete[] ptr;
    }
}