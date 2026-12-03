# About 30 minutes with Professor Bar-Noy

| Time | Show | Explain briefly | Find in `main.cpp` | Likely question |
|---|---|---|---|---|
| 0–3 min | Menu and `sample_input.txt` | Goal, two input modes, and C = A×B | `printMenu`, `readInteractive`, `readFromFile` | What is the input format? |
| 3–7 min | n = 4 sample and Direct code | Row-column dot product and the first-product counting rule | `directMultiply` | Why n²(n−1) additions? |
| 7–12 min | Strassen blocks and a 2×2 case | Seven products, 18 block additions/subtractions, base case | `strassenMultiply`, `getBlock`, `setBlock` | Why seven instead of eight? |
| 12–16 min | Count CSV and three operation plots | Exact counters, formulas, and 512–1024 crossover in total counts | `runOperationCountExperiment` | Where do counters increase? |
| 16–20 min | Runtime CSV and chart | Counter-free timing, repetitions, and why pure Strassen loses here | `measureRuntimeBatch`, `runRuntimeExperiment` | What is inside the timed interval? |
| 20–24 min | Cutoff CSV and Hybrid comparison | Cutoff 64 was measured; Hybrid stops recursion at Direct | `hybridMultiply`, `runHybridExtension` | Is cutoff 64 the pure-algorithm crossover? |
| 24–27 min | n = 3 Extension II example and family plots | Whole padding versus odd recursive padding | `strassenWholePadding`, `strassenOddPadding` | Why do padded zeros count? |
| 27–30 min | Questions or another input | Discuss assumptions and AI assistance plainly | `runCorrectnessTests` | How did you verify correctness? |

Before the meeting, open the PDFs and keep the n = 4 sample ready. Use the saved CSVs for the large-size discussion; avoid launching the n = 1024 runtime experiment during the meeting.
