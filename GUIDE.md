# Quick Start

Use a C++11 compiler. Run commands from the project root.

## Run the answer program

```sh
g++ -O2 -std=c++11 -Wall -Wextra -Wpedantic code/shopping.cpp -o shopping
./shopping < data/sample.in
```

Expected output:

```text
8 2
```

On Windows, use `-o shopping.exe` and `shopping.exe < data/sample.in` in
Command Prompt. The program reads N, D, N prices, and N coupon values from
standard input. It prints the maximum number of purchases and the largest
remaining balance on one line.

## Run all tests and benchmarks

```sh
python tools/run_tests.py
```

Python 3 and `g++` must be available on the command path. No Python third-party
package is needed. Executables are written under `tmp/build/`; logs and CSV
files are written under `results/`.

The English report is in `documents/report.md`. See `README.md` for the full
file structure and `code/readme.txt` for the recommended source-reading order.
