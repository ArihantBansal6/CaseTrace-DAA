@echo off
cd /d "%~dp0"
set INCLUDES=-Iinclude -Ialgorithm/string_matching -Ialgorithm/sorting -Ialgorithm/searching -Ialgorithm/graphs
set CORE=src/main.c src/loader.c src/benchmark.c src/case_manager.c src/legal_data.c src/citation_graph.c
set ALGORITHMS=algorithm/string_matching/naive.c algorithm/string_matching/kmp.c algorithm/string_matching/rabin_karp.c algorithm/sorting/merge_sort.c algorithm/sorting/quick_sort.c algorithm/searching/binary_search.c algorithm/searching/recursive_binary_search.c algorithm/graphs/bfs.c algorithm/graphs/dijkstra.c algorithm/graphs/bellman_ford.c
echo Building CaseTrace (C11)...
gcc -std=c11 -Wall -Wextra -Wpedantic %INCLUDES% %CORE% %ALGORITHMS% -o casetrace.exe
if errorlevel 1 goto failed
echo Building algorithm comparisons...
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic %INCLUDES% tools/compare_algorithms.c %ALGORITHMS% src/citation_graph.c -o compare_algorithms.exe
if errorlevel 1 goto failed
echo.
echo Running comparison and correctness checks...
compare_algorithms.exe
if errorlevel 1 goto failed
echo.
echo Build complete. Run casetrace.exe from this folder.
exit /b 0
:failed
echo BUILD OR TEST FAILED.
exit /b 1
