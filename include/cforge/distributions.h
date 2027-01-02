#ifndef CFORGE_DISTRIBUTIONS_H
#define CFORGE_DISTRIBUTIONS_H

#include <stddef.h>

/* Invalid arguments give NAN. cdf = P(X <= x). */
double distNormalPdf(double x, double mean, double sd);
double distNormalCdf(double x, double mean, double sd);
double distBinomialPmf(unsigned k, unsigned n, double p);
double distBinomialCdf(unsigned k, unsigned n, double p);
double distPoissonPmf(unsigned k, double lambda);
double distPoissonCdf(unsigned k, double lambda);
double distChiSquareCdf(double x, double df);
double distTCdf(double t, double df);
double distFCdf(double f, double df1, double df2);
/* upper tails, accurate for small p-values */
double distChiSquareSf(double x, double df);
double distFSf(double f, double df1, double df2);

#endif
