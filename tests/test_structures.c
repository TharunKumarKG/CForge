#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "cforge.h"

int main(void) {
    int out[512], x;

    cf_tree t; treeInit(&t);
    for (int i = 1; i <= 5; i++) assert(treeInsert(&t, i));
    assert(treeHeight(&t) == 3 && treeInorder(&t, out, 512) == 5 && out[0] == 4 && out[4] == 3);
    assert(treePreorder(&t, out, 2) == 2 && out[1] == 2);
    treeFree(&t);

    /* random inserts and removes checked against a reference set */
    cf_bst b; bstInit(&b);
    cf_avl a; avlInit(&a);
    char ref[256] = {0};
    size_t n = 0;
    srand(1);
    for (int i = 0; i < 20000; i++) {
        int v = rand() % 256;
        if (rand() % 2) {
            int added = !ref[v];
            assert(bstInsert(&b, v) == added);
            assert(avlInsert(&a, v) == added);
            n += added; ref[v] = 1;
        } else {
            int had = ref[v];
            assert(bstRemove(&b, v) == had);
            assert(avlRemove(&a, v) == had);
            n -= had; ref[v] = 0;
        }
        assert(a.size == n && b.size == n && avlHeight(&a) <= 12);
    }
    assert(bstInorder(&b, out, 512) == n);
    for (size_t i = 1; i < n; i++) assert(out[i - 1] < out[i]);
    assert(avlInorder(&a, out, 512) == n);
    for (size_t i = 0; i < n; i++) assert(ref[out[i]] && bstContains(&b, out[i]));
    bstFree(&b); avlFree(&a);

    cf_heap h; heapInit(&h, 0);
    for (int i = 0; i < 500; i++) assert(heapPush(&h, rand() % 100));
    for (int prev = -1; heapPop(&h, &x); prev = x) assert(x >= prev);
    heapFree(&h);

    cf_pqueue q; pqueueInit(&q);
    assert(pqueuePush(&q, 10, 1) && pqueuePush(&q, 20, 5) && pqueuePush(&q, 30, 5));
    assert(pqueuePop(&q, &x) && x == 20);
    assert(pqueuePop(&q, &x) && x == 30);
    assert(pqueuePop(&q, &x) && x == 10 && !pqueuePop(&q, &x));
    pqueueFree(&q);

    cf_graph g;
    long long d[5];
    assert(graphInit(&g, 5, 0));
    assert(graphAddEdge(&g, 0, 1, 4) && graphAddEdge(&g, 0, 2, 1));
    assert(graphAddEdge(&g, 2, 1, 2) && graphAddEdge(&g, 1, 3, 5));
    assert(graphBfs(&g, 0, out) == 4 && graphDfs(&g, 0, out) == 4);
    assert(graphShortestPaths(&g, 0, d) && d[1] == 3 && d[3] == 8 && d[4] == -1);
    graphFree(&g);

    puts("All structure tests passed");
    return 0;
}
