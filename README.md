# ADS Project 5: Shopping With Coupons

For the shortest build and reproduction instructions, see [GUIDE.md](GUIDE.md).

This project finds the maximum number of purchases within a budget and, among
those solutions, the largest remaining balance. Each item-coupon pair can be
used once. Repeated prices and coupon values still represent different pairs.

The implementation uses C++11 and the standard library. `shopping.cpp` runs
the threshold algorithm; the test and benchmark programs also compare a
min-heap algorithm with the same result.

## Files

```text
code/
  shopping.h          Two algorithms and their common result type
  shopping.cpp        Standard-input / standard-output entry point
  selftest.cpp        Independent reference and correctness tests
  benchmark.cpp       Reproducible performance comparison
data/
  sample.in
  sample.out
  cases/              Small regression inputs and expected outputs
documents/
  report.md           English report
results/
  regression.csv      Expected and actual outputs
  selftest.txt        Correctness-test output
  benchmark.csv       Measured running times
  environment.json    Compiler, machine, and source fingerprints
  comment_coverage.csv Commented-line proportions for all C++ source files
tools/
  run_tests.py        Build and reproduce tests using Python 3
```

The directory names and four report chapters follow the existing Project 2.
Build products are kept out of version control.

## Compile and run

Run these commands from the project root:

```sh
g++ -O2 -std=c++11 -Wall -Wextra -Wpedantic code/shopping.cpp -o shopping
./shopping < data/sample.in
```

On Windows, compile to `shopping.exe` and run `shopping.exe` from Command Prompt
with the same input redirection. Expected output:

```text
8 2
```

There are no interactive prompts or extra lines in the program output.

## Reproduce the experiments

```sh
python tools/run_tests.py
```

This compiles the three programs, checks the fixed input/output files, runs
the independent correctness checks, and records median times from five runs
of each benchmark. It updates the CSV and environment files in `results/`.
The report records the measurements supplied with this version; different
hardware and compilers will produce different times.

## Source

The problem statement and grading policy are provided in
[ADS2026 - Project 5 on Pintia](https://pintia.cn/problem-sets/2099540548214190080/exam/problems/type/8?problemSetProblemId=2099540548226772992).
