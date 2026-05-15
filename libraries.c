// =============================================================
// Q2 - SET A: Static Library for Complex Number Add & Multiply
// =============================================================

// ------------------------------
// FILE 1 : complex.c
// ------------------------------

#include <stdio.h>

// structure for complex number
typedef struct {
    float real;
    float imag;
} Complex;

// function to add complex numbers
Complex add_complex(Complex a, Complex b) {
    Complex result;

    result.real = a.real + b.real;   // add real parts
    result.imag = a.imag + b.imag;   // add imaginary parts

    return result;
}

// function to multiply complex numbers
Complex mul_complex(Complex a, Complex b) {
    Complex result;

    // (a+bi)(c+di) = (ac-bd) + (ad+bc)i
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;

    return result;
}



/*
=============================================================
HOW TO RUN (STATIC LIBRARY)
=============================================================

STEP 1:
Open terminal in the folder where complex.c exists.

EXAMPLE:
cd Desktop/library_programs

STEP 2:
Compile source file into object file

COMMAND:
gcc -c complex.c -o complex.o

WHAT HAPPENS?
- gcc compiles the file
- -c means "only compile"
- output becomes complex.o

-------------------------------------------------------------

STEP 3:
Create static library

COMMAND:
ar rcs libcomplex.a complex.o

WHAT HAPPENS?
- ar = archive tool
- r = replace
- c = create
- s = create index
- libcomplex.a = static library file

-------------------------------------------------------------

STEP 4:
Create test program file separately
(test_complex.c)

-------------------------------------------------------------

STEP 5:
Compile test program and link library

COMMAND:
gcc test_complex.c -L. -lcomplex -o test

WHAT HAPPENS?
- -L.  -> search library in current folder
- -lcomplex -> link libcomplex.a
- -o test -> executable name

-------------------------------------------------------------

STEP 6:
Run executable

COMMAND:
./test

OUTPUT:
Add:      4.0 + 6.0i
Multiply: -5.0 + 10.0i

=============================================================
*/



// ------------------------------
// FILE 2 : test_complex.c
// ------------------------------

#include <stdio.h>

// same structure declaration
typedef struct {
    float real;
    float imag;
} Complex;

// function declarations
Complex add_complex(Complex a, Complex b);
Complex mul_complex(Complex a, Complex b);

int main() {

    Complex a = {3.0, 4.0};
    Complex b = {1.0, 2.0};

    // function calls
    Complex sum  = add_complex(a, b);
    Complex prod = mul_complex(a, b);

    printf("Add:      %.1f + %.1fi\n", sum.real, sum.imag);
    printf("Multiply: %.1f + %.1fi\n", prod.real, prod.imag);

    return 0;
}






// =============================================================
// Q2 - SET B: Shared (.so) Library for Abs & Power
// =============================================================


// ------------------------------
// FILE 1 : math.c
// ------------------------------

#include <math.h>

// structure
typedef struct {
    float real;
    float imag;
} Cnum;

// magnitude
float abs_complex(Cnum a) {

    // sqrt(a² + b²)
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// power
float power_complex(Cnum a) {

    // a² + b²
    return a.real * a.real + a.imag * a.imag;
}



/*
=============================================================
HOW TO RUN (SHARED LIBRARY)
=============================================================

STEP 1:
Open terminal inside folder containing math.c

EXAMPLE:
cd Desktop/library_programs

-------------------------------------------------------------

STEP 2:
Create shared library

COMMAND:
gcc -fPIC -shared -o libmath.so math.c -lm

WHAT HAPPENS?
- -fPIC -> Position Independent Code
- needed for shared libraries
- -shared -> create .so file
- -lm -> link math library
- output = libmath.so

-------------------------------------------------------------

STEP 3:
Create test file separately
(test_math.c)

-------------------------------------------------------------

STEP 4:
Compile test file and link shared library

COMMAND:
gcc test_math.c -L. -lmath -Wl,-rpath,. -o test

WHAT HAPPENS?
- -L. -> search library in current folder
- -lmath -> link libmath.so
- -Wl,-rpath,. -> runtime path = current folder

-------------------------------------------------------------

STEP 5:
Run executable

COMMAND:
./test

OUTPUT:
Absolute value: 5.00
Power (sq mag): 25.00

=============================================================
*/



// ------------------------------
// FILE 2 : test_math.c
// ------------------------------

#include <stdio.h>

// structure
typedef struct {
    float real;
    float imag;
} Cnum;

// function declarations
float abs_complex(Cnum a);
float power_complex(Cnum a);

int main() {

    Cnum c = {3.0, 4.0};

    printf("Absolute value: %.2f\n", abs_complex(c));
    printf("Power (sq mag): %.2f\n", power_complex(c));

    return 0;
}






// =============================================================
// Q2 - SET C: Static + Dynamic Library for Magnitude & Phase
// =============================================================


// ------------------------------
// FILE 1 : geometry.c
// ------------------------------

#include <math.h>

// structure
typedef struct {
    float real;
    float imag;
} Vec;

// magnitude
float magnitude(Vec v) {

    // sqrt(a²+b²)
    return sqrt(v.real * v.real + v.imag * v.imag);
}

// phase angle
float phase(Vec v) {

    // atan2(y,x)
    return atan2(v.imag, v.real);
}



/*
=============================================================
HOW TO RUN STATIC VERSION
=============================================================

STEP 1:
Compile object file

COMMAND:
gcc -c geometry.c -o geometry.o

-------------------------------------------------------------

STEP 2:
Create static library

COMMAND:
ar rcs libgeometry.a geometry.o

-------------------------------------------------------------

STEP 3:
Compile main file with static library

COMMAND:
gcc main.c -L. -lgeometry -lm -o test_static

-------------------------------------------------------------

STEP 4:
Run program

COMMAND:
./test_static

OUTPUT:
Magnitude: 1.4142
Phase:     0.7854

=============================================================
HOW TO RUN DYNAMIC VERSION
=============================================================

STEP 1:
Create shared library

COMMAND:
gcc -fPIC -shared -o libgeometry.so geometry.c -lm

-------------------------------------------------------------

STEP 2:
Compile main file with shared library

COMMAND:
gcc main.c -L. -lgeometry -Wl,-rpath,. -lm -o test_dynamic

-------------------------------------------------------------

STEP 3:
Run program

COMMAND:
./test_dynamic

OUTPUT:
Magnitude: 1.4142
Phase:     0.7854

=============================================================
*/



// ------------------------------
// FILE 2 : main.c
// ------------------------------

#include <stdio.h>

// structure
typedef struct {
    float real;
    float imag;
} Vec;

// function declarations
float magnitude(Vec v);
float phase(Vec v);

int main() {

    Vec v = {1.0, 1.0};

    printf("Magnitude: %.4f\n", magnitude(v));
    printf("Phase:     %.4f\n", phase(v));

    return 0;
}






// =============================================================
// FINAL THEORY / VIVA EXPLANATION
// =============================================================

/*

=========================
STATIC LIBRARY (.a)
=========================

A static library gets copied INTO the executable during linking.

FLOW:
source.c -> object.o -> library.a -> executable

ADVANTAGES:
- executable works independently
- no external .so needed

DISADVANTAGES:
- executable size becomes larger
- changing library requires recompilation

-------------------------------------------------------------

=========================
SHARED LIBRARY (.so)
=========================

A shared library is loaded DURING RUNTIME.

FLOW:
source.c -> library.so
               |
               v
          loaded at runtime

ADVANTAGES:
- executable size smaller
- many programs can share same library

DISADVANTAGES:
- .so file must exist at runtime
- missing .so causes runtime error

-------------------------------------------------------------

=========================
IMPORTANT COMMANDS
=========================

gcc -c file.c
-> compile only

ar rcs libname.a file.o
-> create static library

gcc -fPIC -shared
-> create shared library

-L.
-> search current folder for libraries

-lname
-> link library named libname

-Wl,-rpath,.
-> runtime search path for .so

-lm
-> link math library

-------------------------------------------------------------

=========================
COMPLEX NUMBER FORMULAS
=========================

Addition:
(a+bi) + (c+di)
= (a+c) + (b+d)i

Multiplication:
(a+bi)(c+di)
= (ac-bd) + (ad+bc)i

Magnitude:
sqrt(a²+b²)

Phase:
atan2(b,a)

=============================================================
*/