#include <math.h>
#include "cforge/statistics.h"

double statSum(const cf_list *l) {
    double s = 0;
    for (size_t i = 0; i < l->size; i++) s += l->data[i];
    return s;
}

double statProd(const cf_list *l) {
    double p = 1;
    for (size_t i = 0; i < l->size; i++) p *= l->data[i];
    return p;
}

double statMin(const cf_list *l) {
    if (!l->size) return NAN;
    double m = l->data[0];
    for (size_t i = 1; i < l->size; i++) if (l->data[i] < m) m = l->data[i];
    return m;
}

double statMax(const cf_list *l) {
    if (!l->size) return NAN;
    double m = l->data[0];
    for (size_t i = 1; i < l->size; i++) if (l->data[i] > m) m = l->data[i];
    return m;
}

double statRange(const cf_list *l) {
    return l->size ? statMax(l) - statMin(l) : 0;
}

double statMean(const cf_list *l) {
    return l->size ? statSum(l) / (double)l->size : 0;
}

double statSquaresum(const cf_list *l) {
    double s = 0;
    for (size_t i = 0; i < l->size; i++) s += l->data[i] * l->data[i];
    return s;
}

double statVariance(const cf_list *l) {
    if (!l->size) return 0;
    double m = statMean(l), s = 0;
    for (size_t i = 0; i < l->size; i++) s += (l->data[i] - m) * (l->data[i] - m);
    return s / (double)l->size;
}

double statStddev(const cf_list *l) { return sqrt(statVariance(l)); }

double statPercentile(const cf_list *l, double value) {
    if (!l->size) return 0;
    size_t c = 0;
    for (size_t i = 0; i < l->size; i++) c += l->data[i] <= value;
    return 100.0 * (double)c / (double)l->size;
}

long statRank(const cf_list *l, double value) {
    long smaller = 0;
    int found = 0;
    for (size_t i = 0; i < l->size; i++) {
        if (l->data[i] < value) smaller++;
        else if (l->data[i] == value) found = 1;
    }
    return found ? smaller + 1 : -1;
}
