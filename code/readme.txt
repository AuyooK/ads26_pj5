ADS Project 5: Shopping With Coupons

Recommended reading order
1. shopping.cpp: single-case input/output entry point.
2. shopping.h: threshold algorithm, shared result, and heap comparison.
3. selftest.cpp: independent enumerating reference and correctness cases.
4. benchmark.cpp: input families and median-of-five performance comparison.

Build and run from this folder with a C++11 compiler:
g++ -O2 -std=c++11 -Wall -Wextra -Wpedantic shopping.cpp -o shopping
./shopping < ../data/sample.in

For Windows Command Prompt:
g++ -O2 -std=c++11 -Wall -Wextra -Wpedantic shopping.cpp -o shopping.exe
shopping.exe < ..\data\sample.in

Expected sample output: 8 2

Build only shopping.cpp for the answer program. Do not link selftest.cpp or
benchmark.cpp into the same executable, because each has its own main function.
Keep shopping.h next to the source files.

To compile the comparison programs separately:
g++ -O2 -std=c++11 -Wall -Wextra -Wpedantic selftest.cpp -o selftest
g++ -O2 -std=c++11 -Wall -Wextra -Wpedantic benchmark.cpp -o benchmark

Alternatively, run python tools/run_tests.py from the project root to rebuild
all programs and reproduce the saved test and benchmark results.
