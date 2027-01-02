#include <stdlib.h>
#include "cforge/graph.h"

int graphInit(cf_graph *g, int n, int directed) {
    *g = (cf_graph){NULL, 0, directed};
    if (n <= 0 || !(g->adj = calloc((size_t)n, sizeof *g->adj))) return 0;
    g->n = n;
    return 1;
}

void graphFree(cf_graph *g) {
    for (int i = 0; i < g->n; i++)
        for (cf_edge *e = g->adj[i], *next; e; e = next) { next = e->next; free(e); }
    free(g->adj);
    g->adj = NULL;
    g->n = 0;
}

static int valid(const cf_graph *g, int v) { return v >= 0 && v < g->n; }

int graphAddEdge(cf_graph *g, int from, int to, int weight) {
    if (!valid(g, from) || !valid(g, to)) return 0;
    cf_edge *a = malloc(sizeof *a), *b = g->directed ? NULL : malloc(sizeof *b);
    if (!a || (!g->directed && !b)) { free(a); free(b); return 0; }
    *a = (cf_edge){to, weight, g->adj[from]};
    g->adj[from] = a;
    if (b) { *b = (cf_edge){from, weight, g->adj[to]}; g->adj[to] = b; }
    return 1;
}

int graphBfs(const cf_graph *g, int start, int *order) {
    if (!valid(g, start)) return 0;
    char *seen = calloc((size_t)g->n, 1);
    if (!seen) return 0;
    int head = 0, tail = 0;
    order[tail++] = start;
    seen[start] = 1;
    while (head < tail)
        for (cf_edge *e = g->adj[order[head++]]; e; e = e->next)
            if (!seen[e->to]) { seen[e->to] = 1; order[tail++] = e->to; }
    free(seen);
    return tail;
}

int graphDfs(const cf_graph *g, int start, int *order) {
    if (!valid(g, start)) return 0;
    char *seen = calloc((size_t)g->n, 1);
    int *path = malloc((size_t)g->n * sizeof *path);
    cf_edge **next = malloc((size_t)g->n * sizeof *next);
    int count = 0, top = 0;
    if (seen && path && next) {
        seen[start] = 1;
        order[count++] = path[0] = start;
        next[0] = g->adj[start];
        while (top >= 0) {
            cf_edge *e = next[top];
            if (!e) { top--; continue; }
            next[top] = e->next;
            if (seen[e->to]) continue;
            seen[e->to] = 1;
            order[count++] = path[++top] = e->to;
            next[top] = g->adj[e->to];
        }
    }
    free(seen); free(path); free(next);
    return count;
}

/* O(V^2 + E), fine for small and medium graphs */
int graphShortestPaths(const cf_graph *g, int start, long long *dist) {
    if (!valid(g, start)) return 0;
    for (int i = 0; i < g->n; i++)
        for (cf_edge *e = g->adj[i]; e; e = e->next)
            if (e->weight < 0) return 0;
    char *done = calloc((size_t)g->n, 1);
    if (!done) return 0;
    for (int i = 0; i < g->n; i++) dist[i] = -1;
    dist[start] = 0;
    for (;;) {
        int u = -1;
        for (int i = 0; i < g->n; i++)
            if (!done[i] && dist[i] >= 0 && (u < 0 || dist[i] < dist[u])) u = i;
        if (u < 0) break;
        done[u] = 1;
        for (cf_edge *e = g->adj[u]; e; e = e->next) {
            long long d = dist[u] + e->weight;
            if (dist[e->to] < 0 || d < dist[e->to]) dist[e->to] = d;
        }
    }
    free(done);
    return 1;
}
