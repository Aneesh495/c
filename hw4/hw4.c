#include "hw4.h"
#include <math.h>

/*
 * Adds 2 complex varibales.
 */

complex_t add_complex(complex_t one, complex_t two) {
  complex_t add = {0.0, 0.0};
  add.x = one.x + two.x;
  add.y = one.y + two.y;
  return add;
} /* add_complex() */

/*
 * Returnss the negation of a complex.
 */

complex_t neg_complex(complex_t one) {
  complex_t negation = {0.0, 0.0};
  negation.x = -one.x;
  negation.y = -one.y;
  return negation;
} /* neg_complex() */

/*
 * Subtracts two complex variables.
 */

complex_t sub_complex(complex_t one, complex_t two) {
  return add_complex(one, neg_complex(two));
} /* sub_complex() */

/*
 * Returns the dot product of two complexes.
 */

double dot_complex(complex_t one, complex_t two) {
  return one.x * two.x + one.y * two.y;
} /* dot_complex() */

/*
 * Returns the inverse of a complex.
 */

complex_t inv_complex(complex_t one) {
  double reciprocal = one.x * one.x + one.y * one.y;
  complex_t inverse = {0.0, 0.0};
  inverse.x = (one.x / reciprocal);
  inverse.y = (-one.y / reciprocal);
  return inverse;
} /* inv_complex() */

/*
 * Returns the multiplication of two complexes.
 */

complex_t mul_complex(complex_t one, complex_t two) {
  complex_t multiply = {0.0, 0.0};
  multiply.x = one.x * two.x - one.y * two.y;
  multiply.y = one.x * two.y + one.y * two.x;
  return multiply;
} /* mul_complex() */

/*
 * Returns the division of two complexes.
 */

complex_t div_complex(complex_t one, complex_t two) {
  return mul_complex(one, inv_complex(two));
} /* div_complex() */

/*
 * Computes a complex exponential function.
 */

complex_t exp_complex(complex_t one) {
  double expo = exp(one.x);
  complex_t exponent = {0.0, 0.0};
  exponent.x = (expo * cos(one.y));
  exponent.y = (expo * sin(one.y));
  return exponent;
} /* exp_complex() */

/*
 * Computes Z operations specified in the handout.
 */

int mandelbrot(complex_t one) {
  complex_t mandel = {0.0, 0.0};
  for (int a = 0; a < MAX_MANDELBROT; a++) {
    complex_t mandel2 = mul_complex(mandel, mandel);
    complex_t mandel3 = add_complex(mandel2, one);
    if (dot_complex(mandel3, mandel3) >= 4.0) {
      return a + 1;
    }
    mandel = mandel3;
  }
  return MAX_MANDELBROT;
} /* mandelbrot() */
