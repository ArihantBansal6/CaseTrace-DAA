
#include <stdio.h>
#include "citation_graph.h"
#include "dijkstra.h"

int main(void) {
    CitationGraph graph = {0};

    initCitationGraph(&graph);

    addCitationEdge(&graph, "CASE_0001", "CASE_0002");
    addCitationEdge(&graph, "CASE_0002", "CASE_0004");

    addCitationEdge(&graph, "CASE_0001", "CASE_0003");
    addCitationEdge(&graph, "CASE_0003", "CASE_0005");
    addCitationEdge(&graph, "CASE_0005", "CASE_0004");

    int a = findCaseNode(&graph, "CASE_0001");
    int b = findCaseNode(&graph, "CASE_0002");
    int c = findCaseNode(&graph, "CASE_0003");
    int d = findCaseNode(&graph, "CASE_0004");
    int e = findCaseNode(&graph, "CASE_0005");

    // Synthetic demonstration weights
    graph.adjacency[a][b] = 9;
    graph.adjacency[b][d] = 9;

    graph.adjacency[a][c] = 2;
    graph.adjacency[c][e] = 2;
    graph.adjacency[e][d] = 2;

    int path[MAX_NODES];
    int pathLength = 0;
    int totalCost = 0;

    int found = dijkstraShortestPath(
        &graph,
        "CASE_0001",
        "CASE_0004",
        path,
        &pathLength,
        &totalCost
    );

    if (!found) {
        printf("TEST FAILED: No path found.\n");
        return 1;
    }

    printf("\nDijkstra Shortest Path:\n");

    for (int i = 0; i < pathLength; i++) {
        if (i > 0)
            printf(" -> ");

        printf("%s", graph.caseIds[path[i]]);
    }

    printf("\nTotal cost: %d\n", totalCost);

    if (pathLength == 4 && totalCost == 6) {
        printf("\nTEST PASSED!\n");
        return 0;
    }

    printf("\nTEST FAILED!\n");
    return 1;
}
