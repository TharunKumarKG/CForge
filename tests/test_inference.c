#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "cforge.h"

/* expected values were computed with SciPy */
#define NEAR(got, want) assert(fabs((got) - (double)(want)) <= 1e-9 * fabs((double)(want)) + 1e-15)

static const double a[] = {5.1, 4.9, 6.0, 5.5, 5.8, 6.2};
static const double b[] = {4.1, 4.8, 5.0, 4.4, 5.2, 4.6};
static const double c[] = {6.5, 6.1, 7.0, 6.8, 5.9, 6.4};
static const double x[] = {1, 2, 3, 4, 5, 5};
static const double y[] = {2, 4, 5, 4, 8, 7};
static const double obs[] = {18, 22, 30, 30};
static const double exp_[] = {25, 25, 25, 25};
static const double table[] = {10, 20, 30, 25, 15, 5};
static const double two[] = {5.1, 4.9, 6.0, 5.5, 5.8, 6.2, 4.1, 4.8, 5.0, 4.4, 5.2, 4.6, 6.5, 6.1, 7.0, 6.8, 5.9, 6.4};

int main(void) {
    const double *groups[] = {a, b, c};
    size_t sizes[] = {6, 6, 6};
    double v;
    cf_line l;
    cf_test r;
    cf_effect e;
    cf_anova2 w;

    NEAR(distNormalPdf(1.5,1,2), 0.193334058401425);
    NEAR(distNormalCdf(1.5,1,2), 0.598706325682924);
    NEAR(distBinomialPmf(3,10,.3), 0.266827932);
    NEAR(distBinomialCdf(3,10,.3), 0.6496107184);
    NEAR(distPoissonPmf(2,3.5), 0.184958973461701);
    NEAR(distPoissonCdf(2,3.5), 0.320847198862134);
    NEAR(distChiSquareCdf(3,4), 0.442174599628925);
    NEAR(distChiSquareSf(40,3), 1.06550903342558e-08);
    NEAR(distTCdf(-2.1,7), 0.0369355981064613);
    NEAR(distTCdf(1.3,2.5), 0.849756605364646);
    NEAR(distFCdf(2.5,3,12), 0.890845287604994);
    NEAR(distFSf(30,4,20), 3.38841318144251e-08);
    assert(statCovariance(x, y, 6, &v));
    NEAR(v, 3.2);
    assert(statPearson(x, y, 6, &v));
    NEAR(v, 0.894427190999916);
    assert(statSpearman(x, y, 6, &v));
    NEAR(v, 0.882352941176471);
    assert(statLinearRegression(x, y, 6, &l));
    NEAR(l.slope, 1.2);
    NEAR(l.intercept, 1);
    NEAR(l.r2, 0.8);
    assert(testZ(a, 6, 5, 0.5, &r));
    NEAR(r.statistic, 2.85773803324704);
    NEAR(r.p, 0.00426672482217615);
    assert(testTOneSample(a, 6, 5, &r));
    NEAR(r.statistic, 2.79330409563668);
    NEAR(r.p, 0.0382951268372601);
    assert(testTTwoSample(a, 6, b, 6, &r));
    NEAR(r.statistic, 3.38826134774606);
    NEAR(r.p, 0.00745612584084852);
    assert(testTPaired(a, b, 6, &r));
    NEAR(r.statistic, 4.35710626448334);
    NEAR(r.p, 0.00731013299364607);
    assert(testChiSquareFit(obs, exp_, 4, &r));
    NEAR(r.statistic, 4.32);
    NEAR(r.p, 0.228918864336105);
    assert(testChiSquareIndependence(table, 2, 3, &r));
    NEAR(r.statistic, 23.3333333333333);
    NEAR(r.p, 8.57493910267228e-06);
    assert(testFVariance(a, 6, b, 6, &e));
    NEAR(e.f, 1.61855670103093);
    NEAR(e.p, 0.610073880209421);
    assert(anovaOneWay(groups, sizes, 3, &e));
    NEAR(e.f, 23.6343241727426);
    NEAR(e.p, 2.31027486355733e-05);
    assert(anovaTwoWay(two, 3, 6, &w));
    NEAR(w.rows.f, 27.3992197659299);
    NEAR(w.rows.p, 8.75340984554653e-05);
    NEAR(w.cols.f, 1.47789336801041);
    NEAR(w.cols.p, 0.279699794828648);
    puts("All inference tests passed");
    return 0;
}
