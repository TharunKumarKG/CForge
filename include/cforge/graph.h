#ifndef CFORGE_GRAPH_H
#define CFORGE_GRAPH_H

#include <stddef.h>

/* Weighted graph, vertices 0..n-1. int results: 1 ok, 0 fail. */
typedef struct cf_edge { int to, weight; struct cf_edge *next; } cf_edge;
typedef struct { cf_edge **adj; int n, directed; } cf_graph;

int  graphInit(cf_graph *g, int n, int directed);
void graphFree(cf_graph *g);
int  graphAddEdge(cf_graph *g, int from, int to, int weight);
/* order must hold n ints; returns the number of vertices visited. */
int  graphBfs(const cf_graph *g, int start, int *order);
int  graphDfs(const cf_graph *g, int start, int *order);
/* Dijkstra; dist must hold n values, -1 = unreachable. Fails on negative weights. */
int  graphShortestPaths(const cf_graph *g, int start, long long *dist);

#endif
