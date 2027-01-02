#include <float.h>
#include <math.h>
#include "cforge/distributions.h"

static const double PI = 3.14159265358979323846;
#define TINY 1e-300
#define ITERATIONS 100000

/* regularised incomplete gamma: lower P if upper == 0, else Q */
static double gammaReg(double a, double x, int upper) {
    if (x <= 0) return upper ? 1 : 0;
    if (isinf(x)) return upper ? 0 : 1;
    double front = exp(a * log(x) - x - lgamma(a));
    if (x < a + 1) {                       /* series */
        double term = 1 / a, sum = term;
        for (int i = 1; i < ITERATIONS && fabs(term) > fabs(sum) * DBL_EPSILON; i++)
            sum += term *= x / (a + i);
        double p = front * sum;
        return upper ? 1 - p : p;
    }
    double b = x + 1 - a, c = 1 / TINY, d = 1 / b, h = d;   /* continued fraction */
    for (int i = 1; i < ITERATIONS; i++) {
        double an = -i * (i - a);
        b += 2;
        d = an * d + b; if (fabs(d) < TINY) d = TINY;
        c = b + an / c; if (fabs(c) < TINY) c = TINY;
        d = 1 / d;
        h *= d * c;
        if (fabs(d * c - 1) < DBL_EPSILON) break;
    }
    return upper ? front * h : 1 - front * h;
}

static double betaFraction(double a, double b, double x) {
    double c = 1, d = 1 - (a + b) * x / (a + 1);
    if (fabs(d) < TINY) d = TINY;
    d = 1 / d;
    double h = d;
    for (int m = 1; m < ITERATIONS; m++) {
        double del = 1;
        for (int step = 0; step < 2; step++) {
            double n = step == 0
                ? m * (b - m) * x / ((a + 2 * m - 1) * (a + 2 * m))
                : -(a + m) * (a + b + m) * x / ((a + 2 * m) * (a + 2 * m + 1));
            d = 1 + n * d; if (fabs(d) < TINY) d = TINY;
            c = 1 + n / c; if (fabs(c) < TINY) c = TINY;
            d = 1 / d;
            del = d * c;
            h *= del;
        }
        if (fabs(del - 1) < DBL_EPSILON) break;
    }
    return h;
}

/* regularised incomplete beta I_x(a, b) */
static double betaReg(double a, double b, double x) {
    if (x <= 0) return 0;
    if (x >= 1) return 1;
    double front = exp(lgamma(a + b) - lgamma(a) - lgamma(b) + a * log(x) + b * log1p(-x));
    if (x < (a + 1) / (a + b + 2)) return front * betaFraction(a, b, x) / a;
    return 1 - front * betaFraction(b, a, 1 - x) / b;
}

double distNormalPdf(double x, double mean, double sd) {
    if (!(sd > 0)) return NAN;
    double z = (x - mean) / sd;
    return exp(-z * z / 2) / (sd * sqrt(2 * PI));
}

double distNormalCdf(double x, double mean, double sd) {
    if (!(sd > 0)) return NAN;
    return 0.5 * erfc(-(x - mean) / (sd * sqrt(2.0)));
}

double distBinomialPmf(unsigned k, unsigned n, double p) {
    if (!(p >= 0 && p <= 1)) return NAN;
    if (k > n) return 0;
    if (p == 0) return k == 0;
    if (p == 1) return k == n;
    return exp(lgamma(n + 1.0) - lgamma(k + 1.0) - lgamma(n - k + 1.0)
               + k * log(p) + (n - k) * log1p(-p));
}

double distBinomialCdf(unsigned k, unsigned n, double p) {
    if (!(p >= 0 && p <= 1)) return NAN;
    if (k >= n) return 1;
    return betaReg(n - k, k + 1.0, 1 - p);
}

double distPoissonPmf(unsigned k, double lambda) {
    if (!(lambda >= 0)) return NAN;
    if (lambda == 0) return k == 0;
    return exp(k * log(lambda) - lambda - lgamma(k + 1.0));
}

double distPoissonCdf(unsigned k, double lambda) {
    if (!(lambda >= 0)) return NAN;
    return gammaReg(k + 1.0, lambda, 1);
}

double distChiSquareCdf(double x, double df) {
    return df > 0 && !isnan(x) ? gammaReg(df / 2, x / 2, 0) : NAN;
}

double distChiSquareSf(double x, double df) {
    return df > 0 && !isnan(x) ? gammaReg(df / 2, x / 2, 1) : NAN;
}

double distTCdf(double t, double df) {
    if (!(df > 0) || isnan(t)) return NAN;
    double tail = 0.5 * betaReg(df / 2, 0.5, df / (df + t * t));
    return t > 0 ? 1 - tail : tail;
}

double distFSf(double f, double df1, double df2) {
    if (!(df1 > 0 && df2 > 0) || isnan(f)) return NAN;
    if (f <= 0) return 1;
    return betaReg(df2 / 2, df1 / 2, df2 / (df2 + df1 * f));
}

double distFCdf(double f, double df1, double df2) {
    if (!(df1 > 0 && df2 > 0) || isnan(f)) return NAN;
    if (f <= 0) return 0;
    return betaReg(df1 / 2, df2 / 2, df1 * f / (df1 * f + df2));
}
