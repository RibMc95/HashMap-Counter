# HashMap Word Counter

This program counts word frequencies from `input.txt` using two implementations:

- `HashMap` (custom chained hash map in `ProtoHashMap.h`)
- `UMHashMap` (C++ `std::unordered_map` in `HashMap.h`)

It writes the top-K words to `output.txt` and `output2.txt` and prints average timings for each implementation.

## Prerequisites

- WSL (Ubuntu or similar) with:
  - GNU Make (`make --version`)
  - g++ (`g++ --version`)
- Place this folder anywhere you like. Examples:
  - Windows: `C:\\path\\to\\HashMap Word Counter`
  - WSL/Linux: `/home/you/projects/hashmap-word-counter` (or any path; quote paths with spaces)
- Ensure `input.txt` exists in this folder.

The Makefile targets C++17 by default for wide compiler compatibility.

## Build

```bash
cd "/path/to/HashMap Word Counter"   # quote if the path has spaces
make
```What Micah and I learned from this project: Hash maps shine when you need fast counting.
Collisions matter more than people expect. Normalization drastically affects output. Custom
maps teach you what built-ins hide. Chaining is simple but can get slow without resizing. We
also noticed some common issues that anyone building their own hash map could run into. For
example, it’s easy to underestimate how quickly buckets fill up when the table size is fixed,
which leads to long chains and slower performance. Debugging collisions were also confusing at
first, especially when everything seems correct but the issue is really just two different keys
hashing to the same bucket. Also Overall, this project helped us really get how hash maps work
in practice and why the little design choices actually matter. Even small things like how you
clean the text or what hashing method you pick can make the program run way faster or way
slower

This compiles `HMText.cpp` into the `word_counter` binary.

Clean build artifacts:

```bash
make clean
```

## Run

You can run the program directly or via the `run` target.

- Direct:

```bash
./word_counter            # uses full top-K (all tokens), 1 run
./word_counter 10         # top-10, 1 run
./word_counter 10 5       # top-10, averaged over 5 runs
```

- With `make run` and optional variables:

```bash
make run                  # same as ./word_counter
make run K=10             # pass K only
make run K=10 RUNS=5      # pass K and RUNS
```

Outputs:

- `output.txt`  — results from the custom `HashMap`
- `output2.txt` — results from `UMHashMap`

The program also prints average timings (in ms) to stdout.

## Debug

Build with debug symbols (no optimization) and run under `gdb`:

```bash
make clean
make CXXFLAGS="-std=c++17 -Wall -Wextra -O0 -g"

gdb ./word_counter
(gdb) run 10 1
(gdb) break HMText.cpp:20      # example breakpoint by file:line
(gdb) bt                       # backtrace on crash
(gdb) layout src               # optional TUI source view
```

Tips:

- Set breakpoints by function name (e.g., `(gdb) break main`).
- Use `next`, `step`, `continue`, `print var`, `info locals` during debugging.
- To exit TUI: `Ctrl+X` then `A`.

## Troubleshooting

- Compiler error for C++20 flag:
  - The Makefile uses `-std=c++17`. If you switch to C++20 and see `unrecognized command line option '-std=c++20'`, either use `-std=c++2a` or install a newer compiler (e.g., `sudo apt update && sudo apt install g++-12` then `make CXX=g++-12`).
- `rm` not found on Windows CMD/PowerShell:
  - Use WSL as shown above. The `clean` target relies on GNU tools.
- No output files:
  - Ensure `input.txt` is present in the same directory. The program reads `input.txt` by default and overwrites `output.txt`/`output2.txt` each run.

## Notes

- `K` larger than the number of unique words will just output all words.
- `RUNS` repeats the measurement loop to produce averaged timings (useful for noisy environments).
- Header changes in `HashMap.h` or `ProtoHashMap.h` trigger recompilation of `HMText.o` via the Makefile dependencies.
