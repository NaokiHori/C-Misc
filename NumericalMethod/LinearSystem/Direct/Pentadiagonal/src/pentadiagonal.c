#include <math.h>
#include <stdlib.h>
#include "./pentadiagonal.h"

struct pentadiagonal_t {
  size_t nitems;
  double * outer_lower_diagonals;
  double * inner_lower_diagonals;
  double * main_diagonals;
  double * inner_upper_diagonals;
  double * outer_upper_diagonals;
};

int pentadiagonal_initialize(
    const size_t nitems,
    const double * const outer_lower_diagonals,
    const double * const inner_lower_diagonals,
    const double * const main_diagonals,
    const double * const inner_upper_diagonals,
    const double * const outer_upper_diagonals,
    pentadiagonal_t ** const pentadiagonal
) {
  if (nitems < 2) {
    return 1;
  }
  *pentadiagonal = malloc(sizeof(pentadiagonal_t));
  (*pentadiagonal)->nitems = nitems;
  double ** const prop_outer_lower_diagonals = &(*pentadiagonal)->outer_lower_diagonals;
  double ** const prop_inner_lower_diagonals = &(*pentadiagonal)->inner_lower_diagonals;
  double ** const prop_main_diagonals = &(*pentadiagonal)->main_diagonals;
  double ** const prop_inner_upper_diagonals = &(*pentadiagonal)->inner_upper_diagonals;
  double ** const prop_outer_upper_diagonals = &(*pentadiagonal)->outer_upper_diagonals;
  *prop_outer_lower_diagonals = malloc(nitems * sizeof(double));
  *prop_inner_lower_diagonals = malloc(nitems * sizeof(double));
  *prop_main_diagonals = malloc(nitems * sizeof(double));
  *prop_inner_upper_diagonals = malloc(nitems * sizeof(double));
  *prop_outer_upper_diagonals = malloc(nitems * sizeof(double));
  for (size_t i = 0; i < nitems; i++) {
    // outer-lower
    (*prop_outer_lower_diagonals)[i] = outer_lower_diagonals[i];
    // inner-lower
    if (0 == i) {
      (*prop_inner_lower_diagonals)[i] = nan("");
    } else if(1 == i) {
      (*prop_inner_lower_diagonals)[i] = inner_lower_diagonals[i];
    } else {
      (*prop_inner_lower_diagonals)[i] =
        inner_lower_diagonals[i]
        -
        outer_lower_diagonals[i] * (*prop_inner_upper_diagonals)[i - 2];
    }
    // main
    if (0 == i) {
      (*prop_main_diagonals)[i] = 1. / main_diagonals[i];
    } else if (1 == i) {
      (*prop_main_diagonals)[i] = 1. / (
          main_diagonals[i]
          -
          (*prop_inner_lower_diagonals)[i] * (*prop_inner_upper_diagonals)[i - 1]
      );
    } else {
      (*prop_main_diagonals)[i] = 1. / (
          main_diagonals[i]
          -
          (*prop_inner_lower_diagonals)[i] * (*prop_inner_upper_diagonals)[i - 1]
          -
          outer_lower_diagonals[i] * (*prop_outer_upper_diagonals)[i - 2]
      );
    }
    // inner-upper
    if (0 == i) {
      (*prop_inner_upper_diagonals)[i] =
        (*prop_main_diagonals)[i] * inner_upper_diagonals[i];
    } else {
      (*prop_inner_upper_diagonals)[i] = (*prop_main_diagonals)[i] * (
          inner_upper_diagonals[i]
          -
          (*prop_inner_lower_diagonals)[i] * (*prop_outer_upper_diagonals)[i - 1]
      );
    }
    // outer-upper
    (*prop_outer_upper_diagonals)[i] =
      (*prop_main_diagonals)[i] * outer_upper_diagonals[i];
  }
  return 0;
}

int pentadiagonal_finalize(
    pentadiagonal_t ** const pentadiagonal
) {
  if (NULL == *pentadiagonal) {
    return 0;
  }
  free((*pentadiagonal)->outer_lower_diagonals);
  free((*pentadiagonal)->inner_lower_diagonals);
  free((*pentadiagonal)->main_diagonals);
  free((*pentadiagonal)->inner_upper_diagonals);
  free((*pentadiagonal)->outer_upper_diagonals);
  free(*pentadiagonal);
  return 0;
}

int pentadiagonal_solve(
    const pentadiagonal_t * const pentadiagonal,
    double * const inouts
) {
  if (NULL == pentadiagonal) {
    return 1;
  }
  const size_t nitems = pentadiagonal->nitems;
  const double * const outer_lower_diagonals = pentadiagonal->outer_lower_diagonals;
  const double * const inner_lower_diagonals = pentadiagonal->inner_lower_diagonals;
  const double * const main_diagonals = pentadiagonal->main_diagonals;
  const double * const inner_upper_diagonals = pentadiagonal->inner_upper_diagonals;
  const double * const outer_upper_diagonals = pentadiagonal->outer_upper_diagonals;
  // forward sweep
  {
    const size_t i = 0;
    inouts[i] = main_diagonals[i] * inouts[i];
  }
  {
    const size_t i = 1;
    inouts[i] = main_diagonals[i] * (
        inouts[i]
        -
        inner_lower_diagonals[i] * inouts[i - 1]
    );
  }
  for (size_t i = 2; i < nitems; i++) {
    inouts[i] = main_diagonals[i] * (
        inouts[i]
        -
        inner_lower_diagonals[i] * inouts[i - 1]
        -
        outer_lower_diagonals[i] * inouts[i - 2]
    );
  }
  // backward substitution
  {
    const size_t i = nitems - 2;
    inouts[i] -= inner_upper_diagonals[i] * inouts[i + 1];
  }
  for (size_t j = 0; j < nitems - 2; j++) {
    const size_t i = nitems - j - 3;
    inouts[i] -=
      + inner_upper_diagonals[i] * inouts[i + 1]
      + outer_upper_diagonals[i] * inouts[i + 2];
  }
  return 0;
}

