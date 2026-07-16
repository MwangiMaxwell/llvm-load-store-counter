# LoadStoreCounter — LLVM Pass

A small LLVM pass written for the LFX Mentorship coding challenge
("Implementation of Tightly-Coupled Data-Flow Integrity in RISC-V").
It iterates over every function in a module, counts memory load and
store instructions, and prints a per-function and module-wide summary.

## Why this exercise matters for DFI

Tightly-Coupled Data-Flow Integrity works by tagging every memory
access with metadata and checking that tag on every load/store to
detect illegitimate data-flow. Before you can insert those checks, you
need a reliable way to enumerate every load and store in a program at
the IR level. This pass is that first building block: it walks
`instructions(F)` for each function, classifies each instruction with
`isa<LoadInst>` / `isa<StoreInst>`, and reports the counts. A real DFI
instrumentation pass would extend this same traversal to insert
metadata-check calls around each of these instructions instead of just
counting them.

## Files

- `LoadStoreCounter.cpp` — the pass itself, registered as a new-PM
  plugin (`-passes=load-store-counter`).
- `test.c` — a tiny C program with a hand-countable mix of loads and
  stores across three functions, used to sanity-check the pass.
- `run.sh` — builds the pass into a shared object and runs it against
  `test.c`'s LLVM IR via `opt`.

## Usage

```bash
./run.sh
```

This will:
1. Compile `LoadStoreCounter.cpp` into `LoadStoreCounter.so`.
2. Compile `test.c` to LLVM IR (`test.ll`) at `-O0` with optimizations
   disabled but not stripped of the `optnone` marker's effects, so the
   IR still reflects straightforward, unoptimized load/store patterns.
3. Run the pass over `test.ll` with `opt -load-pass-plugin`.

### Verified output

```
=== Load/Store Counter: module 'test.ll' ===
  function 'add': 4 load(s), 4 store(s), 8 total memory instruction(s)
  function 'sum_array': 8 load(s), 6 store(s), 14 total memory instruction(s)
  function 'main': 4 load(s), 3 store(s), 7 total memory instruction(s)
=== Module totals: 16 load(s), 13 store(s), 29 total ===
```

Tested against LLVM/Clang 18.1.3 on Ubuntu 24.04.

## Design notes

- Uses the **new pass manager** (`PassInfoMixin`, `PassPluginLibraryInfo`)
  since the legacy pass manager is deprecated upstream.
- Runs at **module** granularity so it can report both per-function
  and module-wide totals in one pass over the IR, rather than requiring
  a separate reduction step.
- Declarations (e.g. externally linked functions with no body) are
  skipped since they contain no instructions to inspect.
- The pass is read-only and returns `PreservedAnalyses::all()`, since it
  never mutates the IR.