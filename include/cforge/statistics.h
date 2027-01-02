#ifndef CFORGE_STATISTICS_H
#define CFORGE_STATISTICS_H

#include "cforge/arraylist.h"

/* All return 0 for an empty list, except prod (1) and min/max/rank as noted. */
double statSum(const cf_list *l);
double statProd(const cf_list *l);
double statMin(const cf_list *l);      /* NAN if empty */
double statMax(const cf_list *l);      /* NAN if empty */
double statRange(const cf_list *l);
double statMean(const cf_list *l);
double statSquaresum(const cf_list *l);
double statVariance(const cf_list *l); /* population variance */
double statStddev(const cf_list *l);
double statPercentile(const cf_list *l, double value); /* % of items <= value */
long   statRank(const cf_list *l, double value);       /* 1-based, -1 if absent */

#endif
