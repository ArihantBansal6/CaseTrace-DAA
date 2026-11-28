
#include <limits.h>
#include "dijkstra.h"

int dijkstraShortestPath(
    const CitationGraph *graph,
    const char *sourceId,
    const char *targetId,
    int path[],
    int *pathLength,
    int *totalCost
) {
    if (!graph || !sourceId || !targetId ||
        !path || !pathLength || !totalCost)
        return 0;

    *pathLength = 0;
    *totalCost = 0;

    int source = findCaseNode(graph, sourceId);
    int target = findCaseNode(graph, targetId);

    if (source < 0 || target < 0)
        return 0;

    int dist[MAX_NODES];
    int visited[MAX_NODES] = {0};
    int parent[MAX_NODES];

    for (int i = 0; i < graph->nodeCount; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }

    dist[source] = 0;

    for (int step = 0; step < graph->nodeCount; step++) {
        int u = -1;

        for (int i = 0; i < graph->nodeCount; i++) {
            if (!visited[i] &&
                (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        if (u == -1 || dist[u] == INT_MAX)
            break;

        visited[u] = 1;

        if (u == target)
            break;

        for (int v = 0; v < graph->nodeCount; v++) {
            int weight = graph->adjacency[u][v];

            if (weight > 0 && !visited[v] &&
                dist[u] <= INT_MAX - weight &&
                dist[u] + weight < dist[v]) {

                dist[v] = dist[u] + weight;
                parent[v] = u;
            }
        }
    }

    if (dist[target] == INT_MAX)
        return 0;

    int reverse[MAX_NODES];
    int length = 0;

    for (int v = target; v != -1; v = parent[v])
        reverse[length++] = v;

    for (int i = 0; i < length; i++)
        path[i] = reverse[length - 1 - i];

    *pathLength = length;
    *totalCost = dist[target];

    return 1;
}
