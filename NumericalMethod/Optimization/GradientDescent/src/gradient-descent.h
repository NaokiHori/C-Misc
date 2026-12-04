#if !defined(OPTIMIZE_H)
#define OPTIMIZE_H

#include <stddef.h>

extern int gradient_descent(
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
);

#endif // OPTIMIZE_H
