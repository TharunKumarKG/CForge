#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "cforge.h"

static int highScore(const cf_frame *f, size_t r) { return frameNumbers(f, "score")[r] > 70; }

int main(void) {
    cf_matrixd a = numArange(0, 6, 1), m = numReshape(&a, 2, 3);
    cf_matrixd col = numReduce(&m, CF_SUM, 0), row = numReduce(&m, CF_MEAN, 1);
    cf_matrixd sd = numReduce(&m, CF_STD, -1), lin = numLinspace(0, 1, 5);
    assert(col.arr[0][2] == 7 && row.arr[1][0] == 4 && lin.arr[0][1] == 0.25);
    assert(fabs(sd.arr[0][0] - 1.707825127659933) < 1e-12);
    assert(!numReshape(&a, 4, 2).arr);
    matrixDFree(&a); matrixDFree(&m); matrixDFree(&col);
    matrixDFree(&row); matrixDFree(&sd); matrixDFree(&lin);

    FILE *out = fopen("build/test.csv", "w");
    fputs("name,team,score\r\n\"Kumar, A\",red,80\nBala,blue,65\nChitra,red,90\nDevi,blue,\n", out);
    fclose(out);

    cf_frame f, g;
    assert(frameReadCsv(&f, "build/test.csv") && f.rows == 4 && f.ncols == 3);
    assert(!strcmp(f.cols[0].text[0], "Kumar, A") && isnan(frameNumbers(&f, "score")[3]));

    assert(frameSortBy(&f, "score", 0, &g));
    assert(frameNumbers(&g, "score")[0] == 90 && isnan(frameNumbers(&g, "score")[3]));
    frameFree(&g);

    assert(frameFilter(&f, highScore, &g) && g.rows == 2);
    frameFree(&g);
    assert(frameDropNa(&f, &g) && g.rows == 3);
    frameFree(&g);

    assert(frameGroupBy(&f, "team", "score", CF_MEAN, &g) && g.rows == 2);
    assert(frameNumbers(&g, "score")[0] == 65 && frameNumbers(&g, "score")[1] == 85);
    frameFree(&g);

    assert(frameWriteCsv(&f, "build/copy.csv") && frameReadCsv(&g, "build/copy.csv"));
    assert(g.rows == 4 && !strcmp(g.cols[0].text[0], "Kumar, A"));
    frameFree(&g); frameFree(&f);
    assert(!frameReadCsv(&f, "build/missing.csv"));

    puts("All data tests passed");
    return 0;
}
