#include <stdio.h>
#include <stdlib.h>
#include "./pentadiagonal.h"

int main(
    void
) {
  const size_t nitems = 8;
  double * const outer_lower_diagonals = malloc(nitems * sizeof(double));
  double * const inner_lower_diagonals = malloc(nitems * sizeof(double));
  double * const main_diagonals = malloc(nitems * sizeof(double));
  double * const inner_upper_diagonals = malloc(nitems * sizeof(double));
  double * const outer_upper_diagonals = malloc(nitems * sizeof(double));
  double * const inouts = malloc(nitems * sizeof(double));
  for (size_t i = 0; i < nitems; i++) {
    outer_lower_diagonals[i] = 1.;
    inner_lower_diagonals[i] = - 4.;
    main_diagonals[i] = 6.;
    inner_upper_diagonals[i] = - 4.;
    outer_upper_diagonals[i] = 1.;
  }
  for (size_t i = 0; i < nitems; i++) {
    inouts[i] = 1.;
  }
  pentadiagonal_t * pentadiagonal = NULL;
  if (0 != pentadiagonal_initialize(
      nitems,
      outer_lower_diagonals,
      inner_lower_diagonals,
      main_diagonals,
      inner_upper_diagonals,
      outer_upper_diagonals,
      &pentadiagonal
  )) {
    return 1;
  }
  free(outer_lower_diagonals);
  free(inner_lower_diagonals);
  free(main_diagonals);
  free(inner_upper_diagonals);
  free(outer_upper_diagonals);
  pentadiagonal_solve(
      pentadiagonal,
      inouts
  );
  for (size_t i = 0; i < nitems; i++) {
    printf("%zu % .7e\n", i, inouts[i]);
  }
  free(inouts);
  pentadiagonal_finalize(&pentadiagonal);
  return 0;
}

