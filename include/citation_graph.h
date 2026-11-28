
#ifndef CITATION_GRAPH_H
#define CITATION_GRAPH_H

#define MAX_NODES 100
#define GRAPH_ID_SIZE 50

typedef struct {
    char caseIds[MAX_NODES][GRAPH_ID_SIZE];
    int adjacency[MAX_NODES][MAX_NODES];
    int nodeCount;
    int edgeCount;
} CitationGraph;

void initCitationGraph(CitationGraph *graph);

int addCaseNode(CitationGraph *graph,
                const char *caseId);

int addCitationEdge(CitationGraph *graph,
                    const char *sourceId,
                    const char *targetId);

int findCaseNode(const CitationGraph *graph,
                 const char *caseId);

int loadCitationGraph(CitationGraph *graph,
                      const char *filename);

#endif
