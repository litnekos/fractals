#include <cmath>

#ifdef _WIN32
#define FRACTALS_API __declspec(dllexport)
#else
#define FRACTALS_API
#endif

class Complex
{
public:
    double real;
    double imaginary;

    Complex(double real, double imaginary);
    Complex();
    Complex operator-() const;
    Complex operator+(const Complex &other) const;
    Complex operator-(const Complex &other) const;
    Complex operator*(const Complex &other) const;
};

#ifdef __cplusplus
extern "C"
{
#endif

    FRACTALS_API char *generate_rule(int rule_number, int width, int height);
    FRACTALS_API unsigned char *generate_mandelbrot(int width, int height);
    FRACTALS_API void free_memory(char *ptr);

#ifdef __cplusplus
}
#endif

// z(n+1) = z(n) ** 2 + c
Complex mandelbrot_equation(int n, Complex c);
inline bool match_rule(int rule_number, bool prev, bool cur, bool next);