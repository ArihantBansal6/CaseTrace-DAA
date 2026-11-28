
#include <stdio.h>
#include "citation_graph.h"
#include "bfs.h"

int main(void) {
    CitationGraph graph = {0};

    int loaded = loadCitationGraph(
        &graph,
        "data/synthetic_cases/graph_edges.csv"
    );

    if (loaded == 0) {
        printf("TEST FAILED: Graph not loaded.\n");
        return 1;
    }

    printf("Nodes: %d\n", graph.nodeCount);
    printf("Edges: %d\n", graph.edgeCount);

    int path[MAX_NODES];
    int pathLength = 0;

    int found = bfsShortestPath(
        &graph,
        "CASE_0001",
        "CASE_0010",
        path,
        &pathLength
    );

    if (!found) {
        printf("TEST FAILED: Path not found.\n");
        return 1;
    }

    printf("\nPath: ");

    for (int i = 0; i < pathLength; i++) {
        if (i > 0)
            printf(" -> ");

        printf("%s", graph.caseIds[path[i]]);
    }

    printf("\nNumber of links: %d\n",
           pathLength - 1);

    if (pathLength != 4) {
        printf("TEST FAILED: Incorrect path length.\n");
        return 1;
    }

    printf("\nTEST PASSED!\n");
    return 0;
}