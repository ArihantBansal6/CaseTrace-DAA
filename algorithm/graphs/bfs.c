
#include <stdio.h>
#include "bfs.h"

int bfsShortestPath(const CitationGraph *graph,
                    const char *sourceId,
                    const char *targetId,
                    int path[],
                    int *pathLength) {

    if (graph == NULL || sourceId == NULL ||
        targetId == NULL || path == NULL ||
        pathLength == NULL)
        return 0;

    *pathLength = 0;

    int source = findCaseNode(graph, sourceId);
    int target = findCaseNode(graph, targetId);

    if (source == -1 || target == -1)
        return 0;

    int visited[MAX_NODES] = {0};
    int parent[MAX_NODES];
    int queue[MAX_NODES];

    int front = 0;
    int rear = 0;

    for (int i = 0; i < MAX_NODES; i++)
        parent[i] = -1;

    // Start BFS from source
    visited[source] = 1;
    queue[rear++] = source;

    while (front < rear) {
        int current = queue[front++];

        if (current == target)
            break;

        // Explore outgoing citation edges
        for (int i = 0; i < graph->nodeCount; i++) {

            if (graph->adjacency[current][i] != 0 &&
                !visited[i]) {

                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    // No path exists
    if (!visited[target])
        return 0;

    // Reconstruct path in reverse order
    int reversePath[MAX_NODES];
    int length = 0;
    int current = target;

    while (current != -1) {
        reversePath[length++] = current;
        current = parent[current];
    }

    // Reverse to get source-to-target path
    for (int i = 0; i < length; i++) {
        path[i] = reversePath[length - 1 - i];
    }

    *pathLength = length;

    return 1;
}
