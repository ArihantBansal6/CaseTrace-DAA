
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "loader.h"
#include "naive.h"
#include "kmp.h"
#include "../include/benchmark.h"
#include "benchmark.h"
#include "case_manager.h"
#include "merge_sort.h"
#include "binary_search.h"
#include "legal_data.h"
#include "citation_graph.h"
#include "bfs.h"
#include "quick_sort.h"
#include "rabin_karp.h"
#include "dijkstra.h"
#include "bellman_ford.h"
#include "recursive_binary_search.h"

#define MAX_CASES 20
#define MAX_MATCHES 10000

// Remove remaining characters from the input line
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// Option 1: Search judgment text
void searchJudgment(void) {
    Case c1 = {0};
    char filename[500];
    char pattern[100];
    int choice;

    int naivePositions[MAX_MATCHES];
    int kmpPositions[MAX_MATCHES];
    int rkPositions[MAX_MATCHES];

    printf("\nEnter judgment file path: ");

    if (fgets(filename, sizeof(filename), stdin) == NULL)
        return;

    filename[strcspn(filename, "\n")] = '\0';

    if (!loadJudgment(filename, &c1)) {
        printf("Error: Unable to load judgment.\n");
        return;
    }

    printf("\nJudgment loaded successfully!\n");

    size_t textSize = strlen(c1.judgment);

    printf("Judgment Size: %zu bytes\n", textSize);
    printf("Judgment Size: %.2f KB\n",
           (double)textSize / 1024.0);

    printf("\nEnter keyword to search: ");

    if (fgets(pattern, sizeof(pattern), stdin) == NULL) {
        freeJudgment(&c1);
        return;
    }

    pattern[strcspn(pattern, "\n")] = '\0';

    if (pattern[0] == '\0') {
        printf("Error: Empty search pattern.\n");
        freeJudgment(&c1);
        return;
    }

    printf("\nSelect Search Algorithm:\n");
    printf("1. Naive String Matching\n");
    printf("2. KMP String Matching\n");
    printf("3. Compare Naive and KMP\n");
    printf("4. Rabin-Karp String Matching\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        freeJudgment(&c1);
        return;
    }

    clearInputBuffer();

    clock_t start, end;
    int count;

    switch (choice) {
        case 1:
            start = clock();

            count = naiveSearch(
                c1.judgment, pattern, 1,
                naivePositions, MAX_MATCHES
            );

            end = clock();

            printf("\nNaive Matches: %d\n", count);
            printf("Execution Time: %.6f seconds\n",
                   (double)(end - start) / CLOCKS_PER_SEC);
            break;

        case 2:
            start = clock();

            count = kmpSearch(
                c1.judgment, pattern, 1,
                kmpPositions, MAX_MATCHES
            );

            end = clock();

            printf("\nKMP Matches: %d\n", count);
            printf("Execution Time: %.6f seconds\n",
                   (double)(end - start) / CLOCKS_PER_SEC);
            break;

        case 3: {
            int repetitions = 1000;

            BenchmarkResult result = runBenchmark(
                c1.judgment, pattern, repetitions
            );

            printBenchmarkResult(result, repetitions);
            break;
        }

        
        case 4:
            start = clock();

            count = rabinKarpSearch(
            c1.judgment,
            pattern,
            1,
            rkPositions,
            MAX_MATCHES
            );

    end = clock();

    printf("\nRabin-Karp Matches: %d\n", count);

    printf("Execution Time: %.6f seconds\n",
           (double)(end - start) / CLOCKS_PER_SEC);

    break;


        default:
            printf("Invalid choice.\n");
    }

    freeJudgment(&c1);
}

// Option 2: Display sorted cases

void showSortedCases(void) {
    Case cases[MAX_CASES] = {0};

    int count = loadCases(
        cases, MAX_CASES,
        "data/real_cases/judgements"
    );

    if (count == 0) {
        printf("No cases could be loaded.\n");
        return;
    }

    printf("\nCases Before Sorting:\n");
    displayCases(cases, count);

    int choice;

    printf("\nSelect Sorting Algorithm:\n");
    printf("1. Merge Sort\n");
    printf("2. Quick Sort\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        freeCases(cases, count);
        return;
    }

    clearInputBuffer();

    switch (choice) {
        case 1:
            mergeSort(cases, 0, count - 1);
            printf("\nSorted using Merge Sort:\n");
            break;

        case 2:
            quickSort(cases, 0, count - 1);
            printf("\nSorted using Quick Sort:\n");
            break;

        default:
            printf("Invalid sorting choice.\n");
            freeCases(cases, count);
            return;
    }

    displayCases(cases, count);

    freeCases(cases, count);
}

// Option 3: Search case by ID
void searchCaseById(void) {
    Case cases[MAX_CASES] = {0};
    char targetId[MAX_ID];

    int count = loadCases(
        cases, MAX_CASES,
        "data/real_cases/judgements"
    );

    if (count == 0) {
        printf("No cases could be loaded.\n");
        return;
    }

    mergeSort(cases, 0, count - 1);

    printf("\nEnter Case ID to search: ");

    if (fgets(targetId, sizeof(targetId), stdin) == NULL) {
        freeCases(cases, count);
        return;
    }

    targetId[strcspn(targetId, "\n")] = '\0';

    if (targetId[0] == '\0') {
        printf("Error: Empty Case ID.\n");
        freeCases(cases, count);
        return;
    }

    /* Accept either legacy 101..120 or spreadsheet CASE_0001..CASE_0020. */
    if (strncmp(targetId, "CASE_", 5) == 0) {
        int sheetId = 0;
        char extra = 0;
        if (sscanf(targetId, "CASE_%d%c", &sheetId, &extra) == 1 &&
            sheetId >= 1 && sheetId <= 20)
            snprintf(targetId, sizeof(targetId), "%d", sheetId + 100);
    }
    int index = binarySearch(cases, count, targetId);
    int recursiveIndex = recursiveBinarySearch(cases, count, targetId);
    if (index != recursiveIndex)
        printf("WARNING: iterative and recursive search disagree.\n");

    if (index == -1) {
        printf("Case ID %s not found.\n", targetId);
    } else {
        printf("\nCase Found!\n");
        printf("Case ID: %s\n", cases[index].case_id);
        printf("Sorted Array Index: %d\n", index);
        printf("Recursive Binary Search Index: %d\n", recursiveIndex);
        printf("Judgment Size: %zu bytes\n",
               strlen(cases[index].judgment));
    }

    freeCases(cases, count);
}


void exploreCaseLinkage(void) {
    CitationGraph graph = {0};

    int loaded = loadCitationGraph(
        &graph,
        "data/synthetic_cases/graph_edges.csv"
    );

    if (loaded == 0) {
        printf("Error loading citation graph.\n");
        return;
    }

    char sourceId[GRAPH_ID_SIZE];
    char targetId[GRAPH_ID_SIZE];

    printf("\n========== CASE LINKAGE ==========\n");
    printf("Dataset: SYNTHETIC\n");
    printf("Nodes: %d | Edges: %d\n",
           graph.nodeCount, graph.edgeCount);

    printf("\nEnter source case ID: ");
    if (fgets(sourceId, sizeof(sourceId), stdin) == NULL)
        return;

    sourceId[strcspn(sourceId, "\n")] = '\0';

    printf("Enter target case ID: ");
    if (fgets(targetId, sizeof(targetId), stdin) == NULL)
        return;

    targetId[strcspn(targetId, "\n")] = '\0';

    int path[MAX_NODES];
    int pathLength = 0;

    int found = bfsShortestPath(
        &graph, sourceId, targetId,
        path, &pathLength
    );

    if (!found) {
        printf("\nNo directed path found.\n");
        return;
    }

    printf("\nShortest Citation Path:\n");

    for (int i = 0; i < pathLength; i++) {
        if (i > 0)
            printf(" -> ");

        
const char *caseId = graph.caseIds[path[i]];
char title[200];

printf("%s", caseId);

        if (getCaseTitle(caseId, title, sizeof(title))) {
            printf(" [%s]", title);
        }
    }

    printf("\nNumber of links: %d\n",
           pathLength - 1);
    puts("\n--- Real legal context for path nodes ---");
    for (int i = 0; i < pathLength; ++i)
        printCasePathEvidence(graph.caseIds[path[i]]);

    printf("Note: These are synthetic test links, "
           "not verified legal citations.\n");
}


void exploreWeightedLinkage(void) {
    CitationGraph graph = {0};
    initCitationGraph(&graph);

    // Synthetic weighted citation network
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

    // Synthetic costs, not legal relevance scores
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

    printf("\n===== WEIGHTED CASE LINKAGE =====\n");
    printf("Dataset: SYNTHETIC\n");

    if (!found) {
        printf("No path found.\n");
        return;
    }

    printf("Minimum-cost path:\n");

    for (int i = 0; i < pathLength; i++) {
        char title[200];

        if (i > 0)
            printf(" -> ");

        const char *id = graph.caseIds[path[i]];
        printf("%s", id);

        if (getCaseTitle(id, title, sizeof(title)))
            printf(" [%s]", title);
    }

    printf("\nTotal cost: %d\n", totalCost);
    printf("Number of links: %d\n", pathLength - 1);
    puts("\n--- Real legal context for path nodes ---");
    for (int i = 0; i < pathLength; ++i)
        printCasePathEvidence(graph.caseIds[path[i]]);
    int bfPath[MAX_NODES], bfLength = 0, bfCost = 0;
    int bfFound = bellmanFordShortestPath(&graph, "CASE_0001", "CASE_0004",
                                          bfPath, &bfLength, &bfCost);
    if (bfFound == 1) {
        printf("Bellman-Ford minimum cost: %d\n", bfCost);
        printf("Dijkstra/Bellman-Ford agreement: %s\n",
               bfCost == totalCost ? "PASS" : "FAIL");
    } else {
        printf("Bellman-Ford: no valid path (status %d)\n", bfFound);
    }
    printf("Note: Edge weights and links are synthetic.\n");
}

// Main menu
int main(void) {
    int menuChoice;

    while (1) {
        printf("\n==========================================================");
        printf("\n                        CASETRACE");
        printf("\n       LEGAL DOCUMENT EVIDENCE SEARCH & CASE LINKAGE");
        printf("\n==========================================================");
        printf("\n           Design and Analysis of Algorithms");
        printf("\n                  CSEG3053 | UPES");
        printf("\n----------------------------------------------------------");
        printf("\n                       MAIN MENU");
        printf("\n----------------------------------------------------------\n");
        printf("1. Search a Judgment\n");
        printf("2. Display Sorted Cases\n");
        printf("3. Search Case by ID\n");
        printf("4. Explore Legal Case Records\n");
        printf("5. Explore Case Linkage (BFS)\n");
        printf("6. Weighted Case Linkage (Dijkstra / Bellman-Ford)\n");
        printf("7. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &menuChoice) != 1) {
            if (feof(stdin))
                break;

            printf("Invalid input. Enter a number.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        switch (menuChoice) {
            case 1:
                searchJudgment();
                break;

            case 2:
                showSortedCases();
                break;

            case 3:
                searchCaseById();
                break;

            case 4:
                exploreLegalCase();
                break;
            case 5:
                exploreCaseLinkage();
                break;

            case 6:
                exploreWeightedLinkage();
                break;  

            case 7:
                printf("\nExiting CaseTrace.\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
