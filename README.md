> **Updated build:** See [CHANGES_AND_TESTING.md](CHANGES_AND_TESTING.md) for the two added algorithms, reproducible comparisons, and Windows build instructions. The updated project contains 10 algorithm implementations/variants (including BFS and both binary-search variants).

# CaseTrace
## Legal Document Evidence Search and Case Linkage Tool

**Course:** CSEG3053 – Design and Analysis of Algorithms  
**Programming Language:** C11  
**Project Type:** Individual Project-Based Evaluation  
**Interface:** Menu-driven Command-Line Application

### 1. Project Overview

CaseTrace is an offline legal document search and case-linkage application developed using modular C11 programming.

The system allows users to search Indian court judgments, retrieve case information, examine citation candidates, identify legal provisions and evidence references, and explore connections between cases using graph algorithms.

The project applies eight algorithms from searching, sorting, string matching and graph traversal.

### 2. Objectives

- Search judgment text using Naive Search, KMP and Rabin-Karp.
- Sort legal cases using Merge Sort and Quick Sort.
- Find cases by ID using Binary Search.
- Retrieve legal metadata, citations, provisions and evidence references.
- Find shortest citation paths using BFS.
- Find minimum-cost weighted paths using Dijkstra.
- Compare algorithm complexity and performance.
- Test algorithm correctness using real and synthetic datasets.

### 3. Algorithms Implemented

| Algorithm | Application | Time Complexity |
|---|---|---|
| Naive Search | Exact keyword matching | O(nm) worst |
| KMP | Efficient string matching | O(n + m) |
| Rabin-Karp | Rolling-hash string matching | O(n + m) expected; O(nm) worst |
| Merge Sort | Sorting case records | O(n log n) |
| Quick Sort | Alternative case sorting | O(n log n) average; O(n²) worst |
| Binary Search | Finding sorted case IDs | O(log n) |
| BFS | Shortest unweighted citation path | O(V²) |
| Dijkstra | Minimum-cost weighted path | O(V²) |

BFS and Dijkstra use an adjacency-matrix representation.

### 4. Application Features

CaseTrace provides seven main menu options:

1. Search a Judgment
2. Display Sorted Cases
3. Search Case by ID
4. Explore Legal Case Records
5. Explore Case Linkage (BFS)
6. Weighted Case Linkage (Dijkstra)
7. Exit

The judgment-search feature supports Naive Search, KMP, Rabin-Karp and a Naive-versus-KMP benchmark.

The sorting feature supports Merge Sort and Quick Sort.

### 5. Dataset

**Real dataset**

The application uses 20 Indian judgment files, numbered `101.txt` through `120.txt`.

The structured legal dataset contains:

| Dataset | Records |
|---|---:|
| Cases | 20 |
| Citation candidates | 253 |
| Legal provisions | 218 |
| Evidence references | 36 |

The spreadsheet records are stored in local pipe-separated files.

**Synthetic dataset**

Synthetic data is used for controlled string-matching benchmarks and graph testing.

Benchmark sizes include 10 KB, 100 KB, 1 MB and 5 MB.

The BFS demonstration uses a synthetic graph with 16 nodes and 15 directed edges.

Dijkstra uses a separate synthetic weighted network with five nodes and five directed edges.

The graph relationships and weights are demonstration data, not verified citations or legal relevance scores.

### 6. Project Structure

```text
CaseTrace/
├── algorithm/
│   ├── string_matching/
│   │   ├── naive.c
│   │   ├── kmp.c
│   │   └── rabin_karp.c
│   ├── sorting/
│   │   ├── merge_sort.c
│   │   └── quick_sort.c
│   ├── searching/
│   │   └── binary_search.c
│   └── graphs/
│       ├── bfs.c
│       └── dijkstra.c
├── include/
│   ├── case.h
│   ├── loader.h
│   ├── benchmark.h
│   ├── case_manager.h
│   ├── legal_data.h
│   └── citation_graph.h
├── src/
│   ├── main.c
│   ├── loader.c
│   ├── benchmark.c
│   ├── case_manager.c
│   ├── legal_data.c
│   └── citation_graph.c
├── data/
│   ├── real_cases/
│   ├── legal_csv/
│   └── synthetic_cases/
├── tools/
├── reports/
├── README.md
└── ALGORITHM_ANALYSIS.md
```

Algorithm header files are stored alongside their corresponding algorithm implementations.

### 7. Compilation

Requirements: GCC with C11 support.

Run the following command from the CaseTrace root directory:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Ialgorithm/string_matching -Ialgorithm/sorting -Ialgorithm/searching -Ialgorithm/graphs src/main.c src/loader.c src/benchmark.c src/case_manager.c src/legal_data.c src/citation_graph.c algorithm/string_matching/naive.c algorithm/string_matching/kmp.c algorithm/string_matching/rabin_karp.c algorithm/sorting/merge_sort.c algorithm/sorting/quick_sort.c algorithm/searching/binary_search.c algorithm/graphs/bfs.c algorithm/graphs/dijkstra.c -o casetrace.exe
```

Execute:

```powershell
.\casetrace.exe
```

The program operates offline and should be run from the project root directory.

### 8. Testing

The application has been tested using:

- Exact and overlapping pattern matches.
- Patterns longer than the text.
- Missing files and invalid inputs.
- Merge Sort and Quick Sort.
- Binary Search on existing and missing IDs.
- Legal metadata and evidence retrieval.
- BFS connected, unreachable and same-node paths.
- Dijkstra with equal and different edge weights.

### 9. Limitations

- Real citation candidates have not been verified as case-to-case graph edges.
- BFS and Dijkstra demonstrations use synthetic relationships.
- The adjacency matrix supports at most 100 nodes.
- Exact string matching does not provide semantic legal search.
- Binary Search requires sorted records.
- Runtime memory-sanitizer testing remains incomplete.

### 10. Conclusion

CaseTrace demonstrates eight DAA algorithms in a modular C11 application.

The system combines legal document searching, case organization, evidence retrieval and graph-based linkage demonstrations.

Real judgment data supports legal-record exploration, while synthetic graph datasets provide controlled BFS and Dijkstra testing.