#include <stdio.h>
#include <math.h>

void Quadratic(double a, double b, double c) {
    double discriminant = b*b - 4*a*c;

    if (discriminant > 0) {
        double r1 = (-b + sqrt(discriminant)) / (2*a);
        double r2 = (-b - sqrt(discriminant)) / (2*a);
        printf("Two real roots: %.2f and %.2f\n", r1, r2);
    } else if (discriminant == 0) {
        double r = -b / (2*a);
        printf("One real root: %.2f\n", r);
    } else {
        double real = -b / (2*a);
        double image = sqrt(-discriminant) / (2*a);
        printf("Complex roots: %.2f + %.2fi and %.2f - %.2fi\n", real, image, real, image);
    }
}


void Cubic(double a, double b, double c, double d) {
    if (a == 0) {
        printf("Not a cubic equation.\n");
        return;
    }

    b /= a; c /= a; d /= a;

    double q = (3*c - b*b) / 9;
    double r = (9*b*c - 27*d - 2*b*b*b) / 54;
    double discriminant = q*q*q + r*r;

    if (discriminant > 0) {
        double s = cbrt(r + sqrt(discriminant));
        double t = cbrt(r - sqrt(discriminant));
        double root = -b/3 + (s + t);
        printf("One real root: %.4f\n", root);
    } else if (discriminant == 0) {
        double s = cbrt(r);
        double root1 = -b/3 + 2*s;
        double root2 = -b/3 - s;
        printf("Multiple real roots: %.4f and %.4f\n", root1, root2);
    } else {
        double theta = acos(r / sqrt(-q*q*q));
        double root1 = 2*sqrt(-q)*cos(theta/3) - b/3;
        double root2 = 2*sqrt(-q)*cos((theta+2*M_PI)/3) - b/3;
        double root3 = 2*sqrt(-q)*cos((theta+4*M_PI)/3) - b/3;
        printf("Three real roots: %.4f, %.4f, %.4f\n", root1, root2, root3);
    }
}

int main(){
    Quadratic(1 ,2 , 1);
    Cubic(1,3,3,1);
}