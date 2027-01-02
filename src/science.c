#include <float.h>
#include <math.h>
#include "cforge/science.h"

int sciBisect(cf_func f, double lo, double hi, double *root) {
    double flo = f(lo), fhi = f(hi);
    if (flo == 0) { *root = lo; return 1; }
    if (fhi == 0) { *root = hi; return 1; }
    if (!(lo < hi) || isnan(flo) || isnan(fhi) || (flo < 0) == (fhi < 0)) return 0;
    for (int i = 0; i < 200; i++) {
        double mid = lo + (hi - lo) / 2, v = f(mid);
        if (v == 0) { lo = hi = mid; break; }
        if ((v < 0) == (flo < 0)) lo = mid; else hi = mid;
    }
    *root = lo + (hi - lo) / 2;
    return 1;
}

double sciDerivative(cf_func f, double x) {
    double h = 1e-5 * fmax(1.0, fabs(x));
    return (f(x + h) - f(x - h)) / (2 * h);
}

int sciNewton(cf_func f, double x, double *root) {
    for (int i = 0; i < 100; i++) {
        double v = f(x), d = sciDerivative(f, x);
        if (v == 0) { *root = x; return 1; }
        if (d == 0 || !isfinite(d)) return 0;
        double next = x - v / d;
        if (!isfinite(next)) return 0;
        if (fabs(next - x) <= 1e-12 * fmax(1.0, fabs(next))) { *root = next; return 1; }
        x = next;
    }
    return 0;
}

double sciIntegrate(cf_func f, double a, double b, int steps) {
    if (steps < 2) steps = 2;
    if (steps % 2) steps++;
    double h = (b - a) / steps, sum = f(a) + f(b);
    for (int i = 1; i < steps; i++) sum += (i % 2 ? 4 : 2) * f(a + i * h);
    return sum * h / 3;
}

double sciMinimize(cf_func f, double lo, double hi) {
    const double r = 0.6180339887498949;   /* golden section */
    for (int i = 0; i < 200; i++) {
        double a = hi - r * (hi - lo), b = lo + r * (hi - lo);
        if (f(a) < f(b)) hi = b; else lo = a;
    }
    return lo + (hi - lo) / 2;
}

/* x must be increasing */
int sciInterpolate(const double *x, const double *y, size_t n, double at, double *out) {
    for (size_t i = 1; i < n; i++)
        if (at >= x[i - 1] && at <= x[i] && x[i] > x[i - 1]) {
            *out = y[i - 1] + (y[i] - y[i - 1]) * (at - x[i - 1]) / (x[i] - x[i - 1]);
            return 1;
        }
    return 0;
}

int sciSolve(double *a, double *b, size_t n) {
    double largest = 0;
    for (size_t i = 0; i < n * n; i++) largest = fmax(largest, fabs(a[i]));
    for (size_t c = 0; c < n; c++) {
        size_t p = c;
        for (size_t r = c + 1; r < n; r++) if (fabs(a[r * n + c]) > fabs(a[p * n + c])) p = r;
        if (fabs(a[p * n + c]) <= largest * DBL_EPSILON * n) return 0;
        for (size_t j = 0; j < n; j++) {
            double t = a[c * n + j]; a[c * n + j] = a[p * n + j]; a[p * n + j] = t;
        }
        double t = b[c]; b[c] = b[p]; b[p] = t;
        for (size_t r = c + 1; r < n; r++) {
            double m = a[r * n + c] / a[c * n + c];
            for (size_t j = c; j < n; j++) a[r * n + j] -= m * a[c * n + j];
            b[r] -= m * b[c];
        }
    }
    for (size_t r = n; r-- > 0;) {
        for (size_t j = r + 1; j < n; j++) b[r] -= a[r * n + j] * b[j];
        b[r] /= a[r * n + r];
    }
    return 1;
}
