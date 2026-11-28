# CaseTrace – Benchmark Results

**Course:** CSEG3053 – Design and Analysis of Algorithms  
**Language:** C11  
**Algorithms Compared:** Naive String Matching and Knuth-Morris-Pratt (KMP)

## 1. Objective

The purpose of this benchmark is to compare the execution time of Naive Search and KMP when searching text files of increasing sizes.

The experiment focuses on worst-case behaviour for Naive Search, using repeated characters that cause many partial matches.

## 2. Experimental Setup

**Input text:** Repeated `a` characters  
**Search pattern:** `aaaaaaaaaab`  
**Expected matches:** 0  
**Repetitions:** 1,000 per algorithm

The datasets were generated using `worst_case_generator.c`.

The benchmark uses the C11 `clock()` function to measure CPU execution time. Average time is calculated by dividing the total measured time by the number of repetitions.

The original V5 measurements were collected using the CaseTrace benchmark runner. Exact compiler optimization settings and hardware specifications were not recorded with these results.

## 3. Benchmark Results

| Dataset | Size (bytes) | Naive (ms) | KMP (ms) | KMP speedup |
|---|---:|---:|---:|---:|
| 10 KB | 10,240 | 0.133 | 0.018 | 7.39× |
| 100 KB | 102,400 | 1.302 | 0.255 | 5.11× |
| 1 MB | 1,048,576 | 13.159 | 2.425 | 5.43× |
| 5 MB | 5,242,880 | 74.040 | 15.148 | 4.89× |

Both algorithms returned zero matches on every dataset.

## 4. Complexity Comparison

| Algorithm | Worst-case time | Auxiliary space |
|---|---|---|
| Naive Search | O(nm) | O(1) |
| KMP | O(n + m) | O(m) |

Here, `n` represents text length and `m` represents pattern length.

Naive Search checks each possible starting position and may compare almost the entire pattern before detecting a mismatch.

KMP uses its LPS array to avoid repeating comparisons after partial matches.

## 5. Observations

The benchmark shows that KMP performed faster than Naive Search on all four worst-case datasets.

On the 5 MB dataset, Naive Search required approximately 74.04 milliseconds per search, while KMP required approximately 15.15 milliseconds.

KMP was approximately 4.89 times faster for that input.

Both algorithms produced identical match counts.

The measured execution time increased as the input size increased.

## 6. Correctness Verification

The benchmark was also tested using:

| Input | Pattern | Expected matches | Result |
|---|---|---:|---|
| `justice` | `justice` | 1 | Passed |
| `aaaaa` | `aaa` | 3 | Passed |
| `law` | `legal` | 0 | Passed |
| Repeated `a` characters | `aaaaaaaaaab` | 0 | Passed |

The benchmark module compares the matching positions produced by both algorithms when the match count is within its verification capacity.

## 7. Limitations

- Execution times depend on the computer, compiler and system load.
- Very small inputs may produce zero recorded time because of timer resolution.
- The benchmark measures CPU time, not peak memory usage.
- The test uses a fixed search pattern.
- Results do not establish that KMP is faster on every possible input.
- The initial V5 benchmark records do not include hardware and compiler optimization details.

## 8. Conclusion

The experiment demonstrates the advantage of KMP over Naive Search for the tested repeated-character inputs.

KMP reduces unnecessary repeated comparisons through preprocessing, while Naive Search repeatedly checks possible starting positions.

The empirical results are consistent with the expected complexity difference between the two algorithms for this workload.

## Additional Algorithm Testing

The original benchmark compares Naive Search and KMP using repeated-character inputs.

Three additional algorithms were implemented and tested: Quick Sort, Rabin-Karp and Dijkstra.

### 1. Quick Sort Testing

| Test | Expected Result | Actual Result |
|---|---|---|
| Five shuffled case IDs | Ascending order | Passed |
| 20 real case records | IDs 101–120 in ascending order | Passed |

Quick Sort was successfully tested independently and integrated into CaseTrace.

### 2. Rabin-Karp Testing

| Test | Expected Matches | Actual Matches |
|---|---:|---:|
| `justice` in `justice` | 1 | 1 |
| `aaa` in `aaaaa` | 3 | 3 |
| `legal` in `law` | 0 | 0 |
| `abc` in `abcabcabc` | 3 | 3 |
| `xyz` in `hello world` | 0 | 0 |
| Empty pattern in `abc` | 0 | 0 |

**Result:** All 6 tests passed.

### 3. Dijkstra Testing

Dijkstra was tested using both unweighted and weighted synthetic citation graphs.

| Test | Expected Result | Actual Result |
|---|---|---|
| Unweighted graph | Minimum cost 3 | Passed |
| Weighted graph | Minimum cost 6 | Passed |
| Main application integration | Display path and case titles | Passed |

**Weighted shortest path:**

`CASE_0001 → CASE_0003 → CASE_0005 → CASE_0004`

Total cost: 6

Number of links: 3

The alternative route through `CASE_0002` has a total cost of 18.

Dijkstra correctly selected the lower-cost route.

### 4. Current Benchmark Limitations

Only Naive Search and KMP have recorded execution-time comparisons across multiple dataset sizes.

Quick Sort, Rabin-Karp and Dijkstra have passed correctness tests, but their execution times have not yet been benchmarked against alternative algorithms.

The graph connections and edge weights used for BFS and Dijkstra are synthetic demonstration data.

### 5. Updated Conclusion

CaseTrace now implements eight algorithms covering string matching, sorting, searching and graph processing.

The benchmark results demonstrate the performance advantage of KMP over Naive Search on the tested worst-case inputs.

The additional correctness tests confirm that Quick Sort, Rabin-Karp and Dijkstra produce the expected results for the