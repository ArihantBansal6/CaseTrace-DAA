LexLegal synthetic benchmark v1
1000 entirely fictional legal case records, 2000 evidence entries, and explicit directed citation links.
All synthetic citations and court names are invented. None are authoritative.
Files SYN_00001.txt through SYN_01000.txt mirror the metadata-plus-judgment-text format of the real_cases archive.
Cases have deterministic, topic-aligned references to earlier synthetic cases.
Use cases.csv for metadata, case_links.csv for citation graphs, and evidence.csv for evidence nodes.
Case ID namespace SYN_ is intentionally distinct from real case IDs.
Lengths vary for benchmarks, but prose is templated and not legally realistic.
For search experiments, compare naive, KMP and Rabin-Karp on the same text.
For stress testing, use the complete 1000 cases; for smoke tests use first 10 or 100.
Generation seed: 305336.
Generated dataset is for practice and evaluation only; check course restrictions on AI-generated materials before using it in any submission.
