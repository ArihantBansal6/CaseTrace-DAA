#include <limits.h>
#include "bellman_ford.h"
int bellmanFordShortestPath(const CitationGraph *g, const char *sourceId,
    const char *targetId, int path[], int *pathLength, int *totalCost) {
    if (!g || !sourceId || !targetId || !path || !pathLength || !totalCost ||
        g->nodeCount < 1 || g->nodeCount > MAX_NODES) return 0;
    *pathLength = 0; *totalCost = 0;
    int src = findCaseNode(g, sourceId), dst = findCaseNode(g, targetId);
    if (src < 0 || dst < 0) return 0;
    long long dist[MAX_NODES]; int parent[MAX_NODES];
    const long long INF = LLONG_MAX / 4;
    for (int i=0;i<g->nodeCount;i++) { dist[i]=INF; parent[i]=-1; }
    dist[src]=0;
    for (int pass=1;pass<g->nodeCount;pass++) {
        int changed=0;
        for (int u=0;u<g->nodeCount;u++) {
            if (dist[u]==INF) continue;
            for (int v=0;v<g->nodeCount;v++) {
                int w=g->adjacency[u][v]; /* zero means no edge */
                if (w && dist[u]+w<dist[v]) {
                    dist[v]=dist[u]+w; parent[v]=u; changed=1;
                }
            }
        }
        if (!changed) break;
    }
    for (int u=0;u<g->nodeCount;u++) {
        if (dist[u]==INF) continue;
        for (int v=0;v<g->nodeCount;v++) {
            int w=g->adjacency[u][v];
            if (w && dist[u]+w<dist[v]) return -1;
        }
    }
    if (dist[dst]==INF || dist[dst]>INT_MAX || dist[dst]<INT_MIN) return 0;
    int rev[MAX_NODES], len=0;
    for (int v=dst;v!=-1 && len<g->nodeCount;v=parent[v]) rev[len++]=v;
    if (!len || rev[len-1]!=src) return 0;
    for (int i=0;i<len;i++) path[i]=rev[len-1-i];
    *pathLength=len; *totalCost=(int)dist[dst]; return 1;
}
