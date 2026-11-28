
#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "citation_graph.h"

int dijkstraShortestPath(
    const CitationGraph *graph,
    const char *sourceId,
    const char *targetId,
    int path[],
    int *pathLength,
    int *totalCost
);

#endif
