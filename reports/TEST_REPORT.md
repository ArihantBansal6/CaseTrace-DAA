# CaseTrace – Test Report

**Course:** CSEG3053 – Design and Analysis of Algorithms  
**Programming Language:** C11  
**Project:** Legal Document Evidence Search and Case Linkage Tool

## 1. Testing Objective

The purpose of testing is to verify the correctness, reliability and input handling of CaseTrace.

The application was tested using real judgment records, synthetic benchmark files and a synthetic citation graph.

Testing covered normal inputs, boundary conditions, invalid inputs and adversarial cases.

## 2. String Matching Tests

| Test ID | Test condition | Expected output | Observed result | Status |
|---|---|---|---|---|
| T01 | Text `justice`, pattern `justice` | 1 match | 1 match | PASS |
| T02 | Text `aaaaa`, pattern `aaa` | 3 matches | 3 matches | PASS |
| T03 | Text `law`, pattern `legal` | 0 matches | 0 matches | PASS |
| T04 | Repeated `a`, pattern `aaaaaaaaaab` | 0 matches | 0 matches | PASS |
| T05 | Empty search pattern | Input rejected | Rejected | PASS |
| T06 | Missing judgment file | Error message | Error displayed | PASS |

Naive Search and KMP returned equal match counts for the tested inputs.

The overlapping-pattern test verifies that matches starting at positions 0, 1 and 2 are not skipped.

## 3. Sorting and Searching Tests

| Test ID | Test condition | Expected output | Observed result | Status |
|---|---|---|---|---|
| T07 | Merge Sort on shuffled IDs | Ascending order | Correct order | PASS |
| T08 | Load 20 real judgments | 20 records | 20 loaded | PASS |
| T09 | Binary Search for `101` | Index 0 | Index 0 | PASS |
| T10 | Binary Search for `103` in five-case test | Index 2 | Index 2 | PASS |
| T11 | Binary Search for `105` in five-case test | Index 4 | Index 4 | PASS |
| T12 | Binary Search for `999` | Not found | Not found | PASS |
| T13 | Integrated search for `115` | Index 14 | Found at index 14 | PASS |

Merge Sort uses lexicographic case-ID comparison through `strcmp()`.

Binary Search is executed only after sorting the case records.

## 4. Legal Data Integration Tests

| Test ID | Test condition | Expected output | Observed result | Status |
|---|---|---|---|---|
| T14 | Explore `CASE_0001` | Case metadata | Displayed | PASS |
| T15 | Retrieve citation candidates | Citation details | Displayed | PASS |
| T16 | Retrieve legal provisions | Acts and sections | Displayed | PASS |
| T17 | Retrieve evidence references | Evidence descriptions | Displayed | PASS |
| T18 | Display verification status | Unverified/partial labels | Displayed | PASS |

The legal data module reads records from local PSV files prepared from the real-case spreadsheet.

The system does not treat unverified citation candidates as confirmed legal relationships.

## 5. BFS Case-Linkage Tests

**Dataset:** Synthetic citation graph  
**Nodes:** 16  
**Directed edges:** 15

| Test ID | Source | Target | Expected output | Status |
|---|---|---|---|---|
| T19 | `CASE_0001` | `CASE_0010` | Path with 3 links | PASS |
| T20 | `CASE_0001` | `CASE_0001` | Path with 0 links | PASS |
| T21 | `CASE_0001` | `CASE_0002` | No directed path | PASS |

### Observed shortest path

```text
CASE_0001
    |
    v
CASE_0003
    |
    v
CASE_0007
    |
    v
CASE_0010
```

**Path length:** 3 directed edges.

BFS uses an adjacency matrix and queue to find a shortest path by number of edges.

The graph relationships are synthetic test data, not verified citations between the real judgments.

## 6. Input Validation Tests

| Test ID | Input | Expected behaviour | Status |
|---|---|---|---|
| T22 | `abc` at main menu | Reject and redisplay menu | PASS |
| T23 | `9` at main menu | Invalid choice message | PASS |
| T24 | Empty keyword | Reject search | PASS |
| T25 | Missing judgment file | Display error | PASS |
| T26 | Nonexistent case ID | Report not found | PASS |

The program continued running after invalid menu inputs without terminating unexpectedly.

## 7. Compilation Testing

The project was compiled using GCC with the C11 standard.

The final strict compilation included:

```text
-std=c11
-Wall
-Wextra
-Wpedantic
-Wshadow
-Wconversion
-Wformat=2
```

Two initial type-conversion warnings in `naive.c` were addressed by using `size_t` for string lengths and loop indices.

The updated program subsequently passed the reported functional regression tests.

## 8. Memory Testing Limitation

AddressSanitizer testing was attempted but could not be completed.

The installed MinGW GCC 6.3.0 toolchain reported:

```text
ld.exe: cannot find -lasan
```

Therefore, memory-safety verification using AddressSanitizer remains incomplete.

Successful functional testing does not guarantee the absence of memory errors.

## 9. Final Test Summary

The recorded tests covered:

- Exact and overlapping string matching.
- Boundary and adversarial inputs.
- Sorting correctness.
- Binary Search correctness.
- Real legal-record retrieval.
- Synthetic BFS shortest paths.
- Invalid user inputs.
- Integrated application operation.

The application passed the functional tests reported above.

## 10. Conclusion

CaseTrace successfully demonstrated its implemented searching, sorting, metadata retrieval and synthetic case-linkage features during testing.

The results support the correctness of the tested operations. Further testing would be required for larger graphs, malformed datasets, memory safety and verified real-case citation relationships.

## 11. Additional Algorithm Tests

### Quick Sort

| Test ID | Input | Expected result | Observed result | Status |
|---|---|---|---|---|
| T27 | Five shuffled case IDs | Ascending order | Correct order | PASS |
| T28 | 20 real case records | IDs 101–120 in order | Correct order | PASS |

Quick Sort was tested independently and integrated into the CaseTrace sorting menu.

### Rabin-Karp

| Test ID | Text | Pattern | Expected matches | Status |
|---|---|---|---:|---|
| T29 | `justice` | `justice` | 1 | PASS |
| T30 | `aaaaa` | `aaa` | 3 | PASS |
| T31 | `law` | `legal` | 0 | PASS |
| T32 | `abcabcabc` | `abc` | 3 | PASS |
| T33 | `hello world` | `xyz` | 0 | PASS |
| T34 | `abc` | Empty pattern | 0 | PASS |

All six independent Rabin-Karp tests passed.

### Rabin-Karp Integration

**Test ID:** T35

Input file: `overlap.txt`  
Text: `aaaaa`  
Pattern: `aaa`

Observed positions:

```text
0
1
2
```

Observed matches: 3

**Status:** PASS

### Dijkstra

| Test ID | Condition | Expected result | Status |
|---|---|---|---|
| T36 | Unweighted citation graph | Minimum path cost 3 | PASS |
| T37 | Weighted synthetic graph | Minimum path cost 6 | PASS |
| T38 | Integrated weighted case linkage | Case titles and cost displayed | PASS |

The weighted graph contains five nodes and five directed edges.

The tested minimum-cost path was:

```text
CASE_0001
   |
   v (2)
CASE_0003
   |
   v (2)
CASE_0005
   |
   v (2)
CASE_0004
```

Total cost: 6  
Number of links: 3

The alternative two-edge route has a total cost of 18.

Dijkstra correctly selected the lower-cost route.

### Updated Testing Summary

CaseTrace now includes eight implemented algorithms:

1. Naive Search
2. KMP
3. Rabin-Karp
4. Merge Sort
5. Quick Sort
6. Binary Search
7. BFS
8. Dijkstra

The new algorithms passed the reported independent tests and integration checks.

The synthetic graph edges and weights are demonstration data. They do not establish verified legal citations or legal relevance.

Runtime memory-sanitizer testing remains incomplete because the installed MinGW toolchain lacks the AddressSanitizer library.