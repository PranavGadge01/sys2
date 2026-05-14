// =============================================================
// Q2 - SET A: Static Library for Complex Number Add & Multiply
// =============================================================

// --- complex.c (the library source) ---

#include <stdio.h>

// struct holds real + imaginary
typedef struct {
    float real;
    float imag;
} Complex;

// add two complex numbers
Complex add_complex(Complex a, Complex b) {
    Complex result;
    result.real = a.real + b.real;   // add real parts
    result.imag = a.imag + b.imag;   // add imaginary parts
    return result;
}

// multiply two complex numbers
Complex mul_complex(Complex a, Complex b) {
    Complex result;
    result.real = a.real * b.real - a.imag * b.imag;   // real part formula
    result.imag = a.real * b.imag + a.imag * b.real;   // imaginary part formula
    return result;
}

// --- test_complex.c (the test program that uses the library) ---
/*
    To build and run:
      gcc -c complex.c -o complex.o         <- compile to object
      ar rcs libcomplex.a complex.o         <- create static library
      gcc test_complex.c -L. -lcomplex -o test   <- link test with library
      ./test                                <- run
*/

int main_setA_Q2() {                        // rename to main() when running
    Complex a = {3.0, 4.0};                 // first complex number
    Complex b = {1.0, 2.0};                 // second complex number

    Complex sum  = add_complex(a, b);       // call add function
    Complex prod = mul_complex(a, b);       // call multiply function

    printf("Add:      %.1f + %.1fi\n", sum.real,  sum.imag);   // print sum
    printf("Multiply: %.1f + %.1fi\n", prod.real, prod.imag);  // print product

    return 0;
}




// =============================================================
// Q2 - SET B: Shared (.so) Library for Complex Number Abs & Power
// =============================================================

// --- math.c (the shared library source) ---

#include <math.h>

typedef struct {
    float real;
    float imag;
} Cnum;

// absolute value (magnitude) of complex number
float abs_complex(Cnum a) {
    return sqrt(a.real * a.real + a.imag * a.imag);   // sqrt(a^2 + b^2)
}

// square of magnitude (power of 2)
float power_complex(Cnum a) {
    return a.real * a.real + a.imag * a.imag;          // a^2 + b^2
}

// --- test_math.c (test program for shared library) ---
/*
    To build and run:
      gcc -fPIC -shared -o libmath.so math.c -lm          <- build shared lib
      gcc test_math.c -L. -lmath -Wl,-rpath,. -o test     <- link with rpath
      ./test                                               <- run
*/

int main_setB_Q2() {                        // rename to main() when running
    Cnum c = {3.0, 4.0};                    // complex number 3 + 4i

    printf("Absolute value: %.2f\n",  abs_complex(c));    // expected: 5.0
    printf("Power (sq mag): %.2f\n",  power_complex(c));  // expected: 25.0

    return 0;
}




// =============================================================
// Q2 - SET C: Static AND Dynamic Library for Magnitude & Phase
// =============================================================

// --- geometry.c (works for both static and shared library) ---

#include <math.h>

typedef struct {
    float real;
    float imag;
} Vec;

// magnitude: sqrt(a^2 + b^2)
float magnitude(Vec v) {
    return sqrt(v.real * v.real + v.imag * v.imag);   // euclidean length
}

// phase angle in radians
float phase(Vec v) {
    return atan2(v.imag, v.real);   // angle from x-axis
}

// --- main.c (same file works with both static and dynamic) ---
/*
    Static build:
      gcc -c geometry.c -o geometry.o
      ar rcs libgeometry.a geometry.o
      gcc main.c -L. -lgeometry -lm -o test_static
      ./test_static

    Dynamic build:
      gcc -fPIC -shared -o libgeometry.so geometry.c -lm
      gcc main.c -L. -lgeometry -Wl,-rpath,. -lm -o test_dynamic
      ./test_dynamic
*/

int main_setC_Q2() {                        // rename to main() when running
    Vec v = {1.0, 1.0};                     // vector 1 + 1i

    printf("Magnitude: %.4f\n", magnitude(v));   // expected: 1.4142
    printf("Phase:     %.4f\n", phase(v));        // expected: 0.7854 (pi/4)

    return 0;
}




// =============================================================
// EXPLANATION
// =============================================================
/*
SET A - Static Library (libcomplex.a):
  A static library is compiled INTO the final executable at link time.
  Steps: compile source to .o → archive with 'ar rcs' → link with -lname.
  add_complex() adds real and imaginary parts separately.
  mul_complex() uses the formula: (a+bi)(c+di) = (ac-bd) + (ad+bc)i.

SET B - Shared Library (libmath.so):
  A shared library is loaded at runtime, not baked into the executable.
  -fPIC means Position Independent Code, needed for shared libs.
  -Wl,-rpath,. tells the linker where to look for the .so at runtime.
  abs_complex() computes magnitude using Pythagoras theorem.

SET C - Both Versions:
  Same geometry.c source is used to build both static (.a) and shared (.so).
  magnitude() uses sqrt(a^2 + b^2) — standard Euclidean distance.
  phase() uses atan2(imag, real) — gives angle in radians (-pi to pi).
  The key difference: static = bigger exe, no .so needed at runtime.
                      shared = smaller exe, .so must be present at runtime.
*/
