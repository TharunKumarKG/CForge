#ifndef CFORGE_ALGEBRA_H
#define CFORGE_ALGEBRA_H

typedef struct { double re, im; } cf_root;

/* Each returns the number of roots written (with multiplicity), 0 if a == 0. */
int solveQuadratic(double a, double b, double c, cf_root out[2]);
int solveCubic(double a, double b, double c, double d, cf_root out[3]);

#endif
