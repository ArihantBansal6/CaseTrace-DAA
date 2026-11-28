#ifndef BELLMAN_FORD_H
#define BELLMAN_FORD_H
#include "citation_graph.h"
/* Returns 1 if a path exists, 0 if unreachable, -1 if a reachable negative cycle exists. */
int bellmanFordShortestPath(const CitationGraph *graph, const char *sourceId,
    const char *targetId, int path[], int *pathLength, int *totalCost);
#endif
