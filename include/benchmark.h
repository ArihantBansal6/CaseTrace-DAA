#ifndef BENCHMARK_H
#define BENCHMARK_H

typedef struct {
    int naiveMatches;
    int kmpMatches;
    double naiveTime;
    double kmpTime;
    int positionsMatch;
} BenchmarkResult;

BenchmarkResult runBenchmark(const char *text,
                             const char *pattern,
                             int repetitions);

void printBenchmarkResult(BenchmarkResult result,
                          int repetitions);

#endif