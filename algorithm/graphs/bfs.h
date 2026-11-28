
#ifndef BFS_H
#define BFS_H

#include "citation_graph.h"

int bfsShortestPath(const CitationGraph *graph,
                    const char *sourceId,
                    const char *targetId,
                    int path[],
                    int *pathLength);

#endif
