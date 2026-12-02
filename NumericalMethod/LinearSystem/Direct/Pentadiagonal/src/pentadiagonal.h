#if !defined(PENTADIAGONAL_H)
#define PENTADIAGONAL_H

#include <stddef.h>

typedef struct pentadiagonal_t pentadiagonal_t;

extern int pentadiagonal_initialize(
    const size_t nitems,
    const double * const outer_lower_diagonals,
    const double * const inner_lower_diagonals,
    const double * const main_diagonals,
    const double * const inner_upper_diagonals,
    const double * const outer_upper_diagonals,
    pentadiagonal_t ** const pentadiagonal
);

extern int pentadiagonal_finalize(
    pentadiagonal_t ** const pentadiagonal
);

extern int pentadiagonal_solve(
    const pentadiagonal_t * const pentadiagonal,
    double * const inouts
);

#endif // PENTADIAGONAL_H
