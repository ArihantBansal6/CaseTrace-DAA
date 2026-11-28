# CaseTrace – Algorithm Analysis Report

**Course:** CSEG3053 – Design and Analysis of Algorithms  
**Programming Language:** C11  
**Project:** Legal Document Evidence Search and Case Linkage Tool

## 1. Introduction

CaseTrace is an offline application that uses algorithms to search legal judgments, organize case records and identify connections between cases.

Five algorithms have been implemented:

1. Naive String Matching
2. Knuth-Morris-Pratt (KMP)
3. Merge Sort
4. Binary Search
5. Breadth-First Search (BFS)

The algorithms are implemented in separate C11 modules.

## 2. Naive String Matching

**Purpose:** Find occurrences of a keyword or phrase within a judgment.

### Working

Naive Search compares the pattern with the text at every possible starting position.

If the characters match, the comparison continues. If a mismatch occurs, the algorithm moves to the next starting position.

### Pseudocode

```text
NAIVE_SEARCH(text, pattern)
    n = length(text)
    m = length(pattern)

    if m = 0 or m > n
        return 0

    count = 0

    for i = 0 to n - m
        j = 0

        while j < m AND text[i+j] = pattern[j]
            j = j + 1

        if j = m
            count = count + 1

    return count
```

### Complexity

| Case | Time |
|---|---|
| Best | O(n) |
| Average | O(nm) upper bound |
| Worst | O(nm) |
| Auxiliary space | O(1) |

Here, `n` is the text length and `m` is the pattern length.

The implementation does not allocate additional arrays proportional to the input size.

### Correctness

Every valid starting position is checked. A match is counted only when all pattern characters match the corresponding text characters.

Therefore, all exact occurrences, including overlapping occurrences, are found.

## 3. Knuth-Morris-Pratt (KMP)

**Purpose:** Search judgment text while avoiding unnecessary repeated comparisons.

### Working

KMP preprocesses the pattern using the Longest Proper Prefix which is also a Suffix (LPS) array.

When a mismatch occurs, the LPS array determines how much of the previous match can be reused.

### Pseudocode

```text
KMP_SEARCH(text, pattern)
    n = length(text)
    m = length(pattern)

    if m = 0 or m > n
        return 0

    lps = COMPUTE_LPS(pattern)

    i = 0
    j = 0
    count = 0

    while i < n
        if text[i] = pattern[j]
            i = i + 1
            j = j + 1

        if j = m
            count = count + 1
            j = lps[j-1]

        else if i < n AND text[i] != pattern[j]
            if j != 0
                j = lps[j-1]
            else
                i = i + 1

    return count
```

### Complexity

| Operation | Complexity |
|---|---|
| LPS construction | O(m) |
| Text searching | O(n) |
| Total time | O(n + m) |
| Auxiliary space | O(m) |

### Correctness

The LPS array identifies the longest prefix that can still match after a mismatch.

KMP does not discard valid possible matches. After a complete match, it uses the LPS value to continue searching, including for overlapping occurrences.

## 4. Merge Sort

**Purpose:** Sort legal case records by case ID.

### Working

Merge Sort follows the divide-and-conquer approach.

It divides the case array into two halves, recursively sorts each half and merges the sorted halves.

Case IDs are compared using `strcmp()`.

### Pseudocode

```text
MERGE_SORT(cases, left, right)
    if left >= right
        return

    mid = left + (right-left)/2

    MERGE_SORT(cases, left, mid)
    MERGE_SORT(cases, mid+1, right)

    MERGE(cases, left, mid, right)
```

### Recurrence Relation

For an array of size n:

T(n) = 2T(n/2) + Θ(n)

Using the Master Theorem:

T(n) = Θ(n log n)

### Complexity

| Case | Time |
|---|---|
| Best | Θ(n log n) |
| Average | Θ(n log n) |
| Worst | Θ(n log n) |
| Auxiliary space | O(n) |

### Correctness

A single-element array is sorted.

Assuming the two recursive halves are correctly sorted, the merge operation repeatedly selects the smaller remaining case ID.

Therefore, the merged array is sorted. By induction, Merge Sort correctly sorts the entire array.

The complete `Case` structures are copied, preserving the relationship between each case's metadata and judgment pointer.

## 5. Binary Search

**Purpose:** Locate a case ID in the sorted case array.

### Working

Binary Search checks the middle case ID.

If it matches the target, the index is returned. Otherwise, the algorithm continues searching the appropriate half.

### Pseudocode

```text
BINARY_SEARCH(cases, count, target)
    left = 0
    right = count - 1

    while left <= right
        mid = left + (right-left)/2

        if cases[mid].id = target
            return mid

        if cases[mid].id < target
            left = mid + 1
        else
            right = mid - 1

    return -1
```

The actual C11 implementation uses `strcmp()` for case-ID comparison.

### Complexity

| Case | Time |
|---|---|
| Best | O(1) |
| Average | O(log n) |
| Worst | O(log n) |
| Auxiliary space | O(1) |

### Correctness

The algorithm maintains a search interval that contains the target if it exists.

Each comparison eliminates the half that cannot contain the target.

When a match is found, its index is returned. If the interval becomes empty, the target is absent.

**Precondition:** Case records must already be sorted using the same comparison order.

## 6. Breadth-First Search (BFS)

**Purpose:** Find the shortest directed citation path between two case nodes.

### Working

The citation network is represented as a directed graph.

Cases are vertices and citation relationships are edges.

BFS uses a queue to explore vertices in increasing order of distance from the source.

The implementation records parent vertices to reconstruct the path.

### Pseudocode

```text
BFS_SHORTEST_PATH(graph, source, target)
    mark all vertices unvisited
    parent[v] = -1 for every vertex

    mark source visited
    enqueue(source)

    while queue is not empty
        current = dequeue()

        if current = target
            break

        for each vertex v
            if edge(current, v) exists AND v unvisited
                mark v visited
                parent[v] = current
                enqueue(v)

    if target is unvisited
        return NO_PATH

    reconstruct path using parent[]
    return path
```

### Complexity

The current implementation uses an adjacency matrix.

| Metric | Complexity |
|---|---|
| Time | O(V²) |
| Auxiliary space | O(V) |
| Graph storage | O(V²) |

Here, `V` is the number of vertices.

### Correctness

BFS explores vertices in nondecreasing order of their distance from the source.

The first discovered path to a vertex therefore uses the minimum number of edges in an unweighted graph.

The parent array reconstructs that shortest path.

**Limitation:** The shortest path means the fewest citation edges. It does not establish the strongest legal relationship.

## 7. Empirical Algorithm Comparison

### Worst-Case String Matching

**Text:** Repeated `a` characters  
**Pattern:** `aaaaaaaaaab`  
**Expected matches:** 0  
**Repetitions:** 1,000 per algorithm

| Input size | Naive (ms) | KMP (ms) | KMP speedup |
|---|---:|---:|---:|
| 10 KB | 0.133 | 0.018 | 7.39× |
| 100 KB | 1.302 | 0.255 | 5.11× |
| 1 MB | 13.159 | 2.425 | 5.43× |
| 5 MB | 74.040 | 15.148 | 4.89× |

### Observations

KMP was faster than Naive Search for every tested input size.

The repeated-character dataset causes Naive Search to repeat many character comparisons.

KMP avoids much of this repeated work using its LPS array.

Both algorithms returned zero matches for every worst-case benchmark, confirming agreement on these inputs.

These results apply to the tested inputs and environment. They do not prove that KMP is faster for every possible input.

## 8. Testing and Correctness Evidence

| Test | Expected result | Observed result |
|---|---|---|
| Pattern equals text | 1 match | 1 match |
| Overlapping matches | 3 matches | 3 matches |
| Pattern longer than text | 0 matches | 0 matches |
| Worst-case search | 0 matches | 0 matches |
| Missing judgment file | Error message | Handled |
| Empty pattern | Rejected | Rejected |
| Invalid menu input | Menu recovers | Passed |
| Merge Sort | Ascending case IDs | Passed |
| Binary Search | Correct index or -1 | Passed |
| BFS connected path | Shortest path found | Passed |
| BFS unreachable target | No path | Passed |
| BFS source equals target | Zero links | Passed |

## 9. Algorithm Selection

Naive Search is useful as a simple baseline for comparing string-matching performance.

KMP is suitable for repeated searches involving long judgment text, particularly where patterns cause repeated partial matches.

Merge Sort provides predictable O(n log n) sorting performance.

Binary Search efficiently locates a case ID once the records have been sorted.

BFS is suitable for finding the minimum number of directed edges connecting two cases in an unweighted citation graph.

## 10. Limitations

The current application has several limitations:

- Real citation candidates are not verified case-to-case links.
- BFS currently operates on synthetic citation relationships.
- The graph uses a fixed-size adjacency matrix supporting up to 100 vertices.
- The search algorithms perform exact text matching.
- Binary Search requires sorted case records.
- The application does not provide semantic legal reasoning.
- Runtime results depend on hardware and compiler settings.
- AddressSanitizer testing was unavailable with the installed MinGW toolchain.

## 11. Conclusion

CaseTrace applies five DAA algorithms to legal document searching, case organization and citation-path exploration.

The implemented algorithms have been tested using normal, boundary, invalid and adversarial inputs.

The project demonstrates algorithm correctness, time and space analysis, empirical performance comparison and modular implementation in C11.
## 6. Quick Sort

**Purpose:** Sort legal case records using an alternative divide-and-conquer algorithm.

### Working

Quick Sort selects a pivot and partitions the array into elements smaller than or equal to the pivot and elements greater than the pivot.

The process continues recursively on both partitions.

The CaseTrace implementation uses the Lomuto partition scheme, selecting the last element as the pivot. Case IDs are compared using `strcmp()`.

### Pseudocode

```text
QUICK_SORT(cases, low, high)
    if low >= high
        return

    pivotIndex = PARTITION(cases, low, high)

    QUICK_SORT(cases, low, pivotIndex - 1)
    QUICK_SORT(cases, pivotIndex + 1, high)
```

### Complexity

| Case | Time |
|---|---|
| Best | O(n log n) |
| Average | O(n log n) |
| Worst | O(n²) |
| Auxiliary space | O(log n) average; O(n) worst |

### Correctness

Partitioning places the pivot in its final sorted position. All elements before the pivot are less than or equal to it, and all elements after it are greater.

Recursively sorting both partitions produces a sorted array.

The implementation swaps complete `Case` structures so that metadata and judgment pointers remain associated with the correct cases.

### Limitations

The last-element pivot can produce highly unbalanced partitions on already sorted or reverse-sorted inputs. Quick Sort is not stable in general.

---

## 7. Rabin-Karp String Matching

**Purpose:** Find exact keywords or phrases in legal judgments using rolling hashes.

### Working

Rabin-Karp calculates a hash for the search pattern and the first text window.

As the search window moves, the rolling hash is updated without recalculating it from scratch.

If the pattern hash and window hash match, the actual characters are compared to confirm the match.

The CaseTrace implementation uses a polynomial rolling hash with base 256 and modulus 1,000,000,007.

### Pseudocode

```text
RABIN_KARP(text, pattern)
    calculate pattern hash
    calculate first window hash

    for each possible window
        if window hash = pattern hash
            compare actual characters
            if equal
                record match

        update rolling hash

    return match count
```

### Complexity

| Case | Time |
|---|---|
| Expected | O(n + m) |
| Worst | O(nm) |
| Auxiliary space | O(1) |

Here, `n` is text length and `m` is pattern length.

### Correctness

The rolling hash identifies candidate matching windows. Every hash match is verified through direct character comparison.

Therefore, hash collisions cannot produce false matches. The rolling-hash update preserves the hash value corresponding to the current text window.

### Limitations

Frequent hash collisions can increase execution time. The algorithm performs exact matching and does not understand the meaning of legal text.

---

## 8. Dijkstra's Algorithm

**Purpose:** Find a minimum-cost directed path in a weighted case-linkage graph.

### Working

Dijkstra initializes the source distance to zero and all other distances to infinity.

At each step, the unvisited node with the smallest tentative distance is selected.

The algorithm relaxes outgoing edges and records parent nodes to reconstruct the minimum-cost path.

The CaseTrace implementation uses an adjacency matrix and nonnegative integer edge weights.

### Pseudocode

```text
DIJKSTRA(graph, source, target)
    distance[source] = 0
    all other distances = infinity

    while an accessible unvisited node exists
        u = unvisited node with minimum distance
        mark u visited

        for each outgoing edge (u, v)
            if distance[u] + weight(u, v) < distance[v]
                update distance[v]
                parent[v] = u

    reconstruct path using parent[]
    return path and total cost
```

### Complexity

| Metric | Complexity |
|---|---|
| Time | O(V²) |
| Auxiliary space | O(V) |
| Graph storage | O(V²) |

### Correctness

With nonnegative edge weights, once Dijkstra selects the unvisited vertex with the smallest tentative distance, that distance is final.

Relaxation updates shorter paths as they are discovered. The parent array reconstructs a minimum-cost route.

### Weighted Test

The synthetic graph contains two possible routes:

- `CASE_0001 → CASE_0002 → CASE_0004`: total cost 18.
- `CASE_0001 → CASE_0003 → CASE_0005 → CASE_0004`: total cost 6.

Dijkstra correctly selected the second route.

### Limitations

Dijkstra requires nonnegative weights. The current weights are synthetic demonstration costs and must not be interpreted as verified legal relevance scores.

---

## Updated Algorithm Comparison

| Algorithm | Average/expected time | Worst time | Auxiliary space |
|---|---|---|---|
| Naive Search | Input-dependent | O(nm) | O(1) |
| KMP | O(n + m) | O(n + m) | O(m) |
| Rabin-Karp | O(n + m) | O(nm) | O(1) |
| Merge Sort | O(n log n) | O(n log n) | O(n) |
| Quick Sort | O(n log n) | O(n²) | O(log n) average |
| Binary Search | O(log n) | O(log n) | O(1) |
| BFS (adjacency matrix) | O(V²) | O(V²) | O(V) |
| Dijkstra (adjacency matrix) | O(V²) | O(V²) | O(V) |

The graph-storage cost for BFS and Dijkstra is O(V²), separate from their auxiliary working memory.

## Updated Conclusion

CaseTrace implements eight algorithms across string matching, sorting, searching and graph processing.

The project demonstrates modular implementation in C11, correctness testing, complexity analysis and empirical benchmarking.

Real legal records support judgment search and evidence retrieval. Synthetic graph relationships support controlled demonstrations of BFS and Dijkstra.