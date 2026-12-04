#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include "./gradient-descent.h"

static const double rosenbrock_a = 1.;
static const double rosenbrock_b = 100.;

static int f(
    const size_t ndims,
    const double * const xs,
    double * const y
) {
  (void)ndims;
  *y =
    + pow(rosenbrock_a - xs[0], 2.)
    + rosenbrock_b * pow(xs[1] - pow(xs[0], 2.), 2.);
  return 0;
}

static int grad_f(
    const size_t ndims,
    const double * const xs,
    double * const ys
) {
  (void)ndims;
  ys[0] =
    - 2. * (rosenbrock_a - xs[0])
    - 4. * rosenbrock_b * xs[0] * (xs[1] - pow(xs[0], 2.));
  ys[1] =
    + 2. * rosenbrock_b * (xs[1] - pow(xs[0], 2.));
  return 0;
}

int main(
    void
) {
  const size_t ndims = 2;
  double * const xs = malloc(ndims * sizeof(double));
  xs[0] = - 1.2;
  xs[1] = 1.;
  gradient_descent(f, grad_f, ndims, xs);
  free(xs);
  return 0;
}

