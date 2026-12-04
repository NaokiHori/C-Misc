#include <float.h>
#include <stdlib.h>
#include <stdio.h>
#include "./gradient-descent.h"

static int compute_squared_norm(
    const size_t ndims,
    const double * const values,
    double * const squared_norm
) {
  *squared_norm = 0.;
  for (size_t i = 0; i < ndims; i++) {
    const double value = values[i];
    *squared_norm += value * value;
  }
  return 0;
}

int gradient_descent(
    int (* const f)(
        const size_t ndims,
        const double * const xs,
        double * const y
    ),
    int (* const grad_f)(
        const size_t ndims,
        const double * const xs,
        double * const ys
    ),
    const size_t ndims,
    double * const xs
) {
  int return_value = 0;
  double * const next_xs = malloc(ndims * sizeof(double));
  double * const grads = malloc(ndims * sizeof(double));
  const size_t max_steps = 1000;
  const double squared_tolerance = 1e-8;
  for (size_t step = 0; ; step++) {
    if (max_steps < step) {
      return_value = 1;
      goto abort;
    }
    grad_f(ndims, xs, grads);
    double squared_norm = 0.;
    compute_squared_norm(ndims, grads, &squared_norm);
    if (squared_norm < squared_tolerance) {
      break;
    }
    {
      double f_current = 0.;
      f(ndims, xs, &f_current);
      const double min_step_size = DBL_EPSILON;
      const double ratio = 0.5;
      for (double step_size = 1.e+0; ; step_size *= ratio) {
        for (size_t i = 0; i < ndims; i++) {
          next_xs[i] = xs[i] - step_size * grads[i];
        }
        double f_next = 0.;
        f(ndims, next_xs, &f_next);
        // TODO: ad hoc number
        const double factor = 1e-4;
        if (f_next <= f_current - factor * step_size * squared_norm) {
          break;
        }
        if (step_size < min_step_size) {
          // too small step size to proceed
          return_value = 1;
          goto abort;
        }
      }
    }
    for (size_t i = 0; i < ndims; i++) {
      xs[i] = next_xs[i];
    }
    double y = 0.;
    f(ndims, xs, &y);
    printf("%zu (% .4e, % .4e) % .4e\n", step, xs[0], xs[1], y);
  }
abort:
  free(next_xs);
  free(grads);
  return return_value;
}

