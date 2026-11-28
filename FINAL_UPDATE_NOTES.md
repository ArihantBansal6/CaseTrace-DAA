# CaseTrace final integration update

## What changed
- BFS and weighted Dijkstra path displays now show real legal provisions and evidence references for each visited case ID, with a maximum of three records of each type per case.
- Case titles and evidence come from the existing local PSV files; graph edges and weighted costs are still synthetic. **Do not interpret the path as a verified legal citation.**
- The existing eight distinct algorithms plus iterative/recursive binary-search variants and Bellman-Ford are preserved.
- The menu now identifies the weighted comparison as Dijkstra / Bellman-Ford.
- Added `tools/test_legal_path.c` and `RUN_FINAL_CHECKS.bat`.

## How to run (Windows PowerShell, from CaseTrace directory)
1. Run `./RUN_FINAL_CHECKS.bat` (or `.\RUN_FINAL_CHECKS.bat`).
2. Run `.\casetrace.exe`.
3. Choose 4, enter `CASE_0001` for detailed real records.
4. Choose 5, enter `CASE_0001`, then `CASE_0010`. Check that the BFS path and legal context appear, labelled synthetic.
5. Choose 6. Check weighted path cost 6 and Bellman-Ford agreement.
6. Choose 7 to exit.

## Notes
- No new verified citation edges were created; this is a synthetic linkage demonstration enriched with real case metadata.
- The source files, spreadsheet, synthetic benchmark files, and existing reports were retained.
- Runtime comparison measurements depend on the machine; use `compare_algorithms.exe` to collect your own.
- The prior report and slide deck may not reflect this final feature; this note is the source of truth for the integration change.
