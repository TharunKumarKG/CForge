#ifndef CFORGE_STATISTICS_H
#define CFORGE_STATISTICS_H

#include "cforge/arraylist.h"

/* All return 0 for an empty list, except prod (1) and min/max/rank as noted. */
double cfStatSum(const cf_list *l);
double cfStatProd(const cf_list *l);
double cfStatMin(const cf_list *l);      /* NAN if empty */
double cfStatMax(const cf_list *l);      /* NAN if empty */
double cfStatRange(const cf_list *l);
double cfStatMean(const cf_list *l);
double cfStatSquaresum(const cf_list *l);
double cfStatVariance(const cf_list *l); /* population variance */
double cfStatStddev(const cf_list *l);
double cfStatPercentile(const cf_list *l, double value); /* % of items <= value */
long   cfStatRank(const cf_list *l, double value);       /* 1-based, -1 if absent */

#endif
