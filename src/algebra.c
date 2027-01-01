#include <math.h>
#include "cforge/algebra.h"

static const double PI = 3.14159265358979323846;

int cfSolveQuadratic(double a, double b, double c, cf_root out[2]) {
    if (a == 0) return 0;
    double d = b * b - 4 * a * c;
    if (d < 0) {
        double re = -b / (2 * a), im = sqrt(-d) / fabs(2 * a);
        out[0] = (cf_root){re, im};
        out[1] = (cf_root){re, -im};
    } else {
        /* avoids cancellation when b*b >> 4ac */
        double q = -0.5 * (b + copysign(sqrt(d), b));
        double x = q / a, y = q != 0 ? c / q : x;
        out[0] = (cf_root){fmax(x, y), 0};
        out[1] = (cf_root){fmin(x, y), 0};
    }
    return 2;
}

int cfSolveCubic(double a, double b, double c, double d, cf_root out[3]) {
    if (a == 0) return 0;
    b /= a; c /= a; d /= a;
    double q = (3 * c - b * b) / 9;
    double r = (9 * b * c - 27 * d - 2 * b * b * b) / 54;
    double q3 = q * q * q, disc = q3 + r * r, shift = -b / 3;

    if (fabs(disc) <= 1e-12 * (fabs(q3) + r * r)) {        /* repeated root */
        double s = cbrt(r);
        out[0] = (cf_root){shift + 2 * s, 0};
        out[1] = out[2] = (cf_root){shift - s, 0};
    } else if (disc > 0) {                                  /* one real, two complex */
        double s = cbrt(r + sqrt(disc)), t = cbrt(r - sqrt(disc));
        double re = shift - (s + t) / 2, im = sqrt(3.0) / 2 * fabs(s - t);
        out[0] = (cf_root){shift + s + t, 0};
        out[1] = (cf_root){re, im};
        out[2] = (cf_root){re, -im};
    } else {                                                /* three real */
        double ratio = fmax(-1.0, fmin(1.0, r / sqrt(-q3)));
        double theta = acos(ratio);
        for (int k = 0; k < 3; k++)
            out[k] = (cf_root){2 * sqrt(-q) * cos((theta + 2 * PI * k) / 3) + shift, 0};
    }
    return 3;
}
