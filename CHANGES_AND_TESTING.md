# CaseTrace — updated project package

This package is an enhanced copy of the uploaded CaseTrace project. The original legal judgments, PSV records, synthetic data, Phase_1 materials and existing reports are retained.

## What's new

- **Recursive Binary Search** (`algorithm/searching/recursive_binary_search.c/.h`). Option 3 now compares iterative and recursive results and accepts either `101` or `CASE_0001` for the same judgment. Judgment filenames remain `101.txt` etc.
- **Bellman–Ford** (`algorithm/graphs/bellman_ford.c/.h`). Option 6 checks Dijkstra's minimum-cost result against Bellman–Ford on the same synthetic weighted graph.
- **BFS compatibility fix**: traversal recognizes any nonzero adjacency weight, allowing BFS to count edges in a weighted graph as well as an unweighted graph.
- **Algorithm comparison runner** (`tools/compare_algorithms.c`). Tests Merge Sort vs Quick Sort (sorted/reverse/shuffled arrays), Naive vs KMP vs Rabin-Karp (controlled repeated-character texts), iterative vs recursive Binary Search, and BFS vs Dijkstra vs Bellman–Ford (synthetic weighted graph). It prints measured timings for the first two comparisons and PASS/FAIL correctness results.
- **Windows build script** (`BUILD_AND_TEST.bat`) builds the main application and comparison runner with GCC C11 and executes comparison checks. This rebuilds executables on the user's own system.

## How to run on Windows (PowerShell)

From the CaseTrace root:

```powershell
.\BUILD_AND_TEST.bat
.\casetrace.exe
```

For just the comparisons:

```powershell
.\compare_algorithms.exe
```

## Suggested live demonstration

1. Menu 3: enter `CASE_0001`; iterative and recursive searches should agree.
2. Menu 4: enter `CASE_0001`; display real legal metadata and unverified citation candidates.
3. Menu 5: enter `CASE_0001` and `CASE_0010`; show synthetic BFS linkage.
4. Menu 6: display synthetic weighted Dijkstra path (cost 6), confirmed by Bellman–Ford.
5. Run `compare_algorithms.exe` for comparisons and correctness checks.

## Important limitations

- Real citation candidates have not been verified into a real-case citation graph. The BFS/Dijkstra/Bellman–Ford demonstrations use **synthetic edges and costs**. Real case titles displayed alongside those paths do not make the edges real citations.
- Bellman–Ford supports negative edges but zero still means “no edge” in this adjacency matrix; Dijkstra must only be used with nonnegative weights.
- Sorting benchmark uses generated case IDs, not full real judgments. Timings vary with compiler, optimization, hardware and system load; do not copy a run's times into reports without recording the environment.
- This is an evaluation-ready prototype, not full implementation of the original 10-line/8-week algorithm specification.
- Memory-sanitizer verification is not completed.

## Existing documentation

`README.md`, `ALGORITHM_ANALYSIS.md`, and the reports are retained from the uploaded project. Review them before submission: older passages may describe the previous eight-algorithm build. This addendum documents the two new algorithms and comparison runner; do not claim those measurements until you run the comparisons locally.
