
#include <stdio.h>
#include <string.h>
#include "citation_graph.h"

void initCitationGraph(CitationGraph *graph) {
    if (graph == NULL)
        return;

    memset(graph, 0, sizeof(*graph));
}

int findCaseNode(const CitationGraph *graph,
                 const char *caseId) {
    if (graph == NULL || caseId == NULL)
        return -1;

    for (int i = 0; i < graph->nodeCount; i++) {
        if (strcmp(graph->caseIds[i], caseId) == 0)
            return i;
    }

    return -1;
}

int addCaseNode(CitationGraph *graph,
                const char *caseId) {
    if (graph == NULL || caseId == NULL ||
        caseId[0] == '\0')
        return -1;

    int existing = findCaseNode(graph, caseId);

    if (existing != -1)
        return existing;

    if (graph->nodeCount >= MAX_NODES ||
        strlen(caseId) >= GRAPH_ID_SIZE)
        return -1;

    int index = graph->nodeCount;

    strcpy(graph->caseIds[index], caseId);
    graph->nodeCount++;

    return index;
}

int addCitationEdge(CitationGraph *graph,
                    const char *sourceId,
                    const char *targetId) {
    if (graph == NULL)
        return 0;

    int source = addCaseNode(graph, sourceId);
    int target = addCaseNode(graph, targetId);

    if (source == -1 || target == -1)
        return 0;

    if (graph->adjacency[source][target] == 0) {
        graph->adjacency[source][target] = 1;
        graph->edgeCount++;
    }

    return 1;
}

int loadCitationGraph(CitationGraph *graph,
                      const char *filename) {
    if (graph == NULL || filename == NULL)
        return 0;

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Cannot open graph file: %s\n", filename);
        return 0;
    }

    initCitationGraph(graph);

    char line[256];
    char source[GRAPH_ID_SIZE];
    char target[GRAPH_ID_SIZE];

    int loaded = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '#' || line[0] == '\n')
            continue;

        if (sscanf(line, " %49[^,],%49[^\r\n]",
                   source, target) != 2) {
            printf("Invalid graph record skipped.\n");
            continue;
        }

        if (addCitationEdge(graph, source, target))
            loaded++;
        else
            printf("Invalid graph edge skipped.\n");
    }

    fclose(file);

    return loaded;
}
