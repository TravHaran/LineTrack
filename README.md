# LineTrack

A C++20 research project for tracking source lines across file revisions. Given an old line, where did it go after edits, moves, or consolidation?

**Status** · The evaluation harness works. The [LHDiff reproduction](src/algorithms/lhdiff.cpp) and [experimental tracker](src/algorithms/candidate.cpp) are open implementation tasks. The included controls test the runner and make no claims about research accuracy.

## Run the sample

Use CMake 3.20+ and a C++20 compiler. Run these commands from the repository root. The sample build and tests work offline without third-party libraries.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/linetrack example position
```

The sample includes a moved line, an edit, a deletion and a merge. The exact-text control should score 9/12 and the same-position control 3/12. Inspect [the labels](data/sample/labels.tsv) alongside the predictions in `runs/latest/lines.csv`.

## Implement a tracker

Start with [the interface](include/linetrack/tracker.hpp) and [a working example](src/algorithms/example.cpp). Both research trackers get read-only spans of original and revised lines, without the labels. Replace the exception in the relevant file, add cases to [the tests](tests/tests.cpp), then rebuild. Register any extra source files in the linetrack_core target.

```cpp
Mapping lhdiff(Lines before, Lines after);
Mapping candidate(Lines before, Lines after);
```

Return one integer per original line. For old line 1 read `result[0]`. Positive destinations are one-based, `deleted` is −1 and `abstain` is 0. For example, `Mapping{4, deleted, 4, abstain}` maps two source lines to line 4, deletes line 2 and leaves line 4 unresolved. Source text preserves spaces and blank lines but excludes LF or CRLF terminators.

## Evaluate on Eclipse

The optional target downloads the [pinned course archive](https://github.com/adriang76/Comp-3110-Project/tree/596829146c00ab549dc40e1fdb38c2944d8283b9/eval_dataset/eclipseTest), verifies its checksum and prepares a local dataset. Run it once. Files under data/eclipse stay out of Git.

```sh
cmake --build build --target eclipse
./build/linetrack example position --data data/eclipse --out runs/controls
```

Expect 27 checked pairs with 286 labels. Use `--all` to include DoubleCache for 28 pairs and 298 labels. Once the corresponding trackers are implemented, run a single example or a paired experiment.

```sh
./build/linetrack lhdiff --data data/eclipse --pair GC2_1-2 --out runs/gc2
./build/linetrack lhdiff candidate --data data/eclipse --out runs/trial01
```

The first method is the reference. Each run writes summary.csv, lines.csv and times.csv. Use a fresh output folder for every experiment. Read the [evaluation protocol](docs/evaluation.md) before interpreting results.

This repository is public. Keep unpublished ideas, raw results and private datasets in separate private storage. The ignored folders research/private, runs and data/local are local conveniences only.
