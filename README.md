# Bowling Score Calculator

Small exercise given by Bakul from ChemAI. Takes a sequence of bowling rolls as input and displays the full scorecard. (See the [problem statement](problem_statement.md))

## Build

```bash
mkdir -p build && cd build
cmake ..
make
```

This builds both the calculator and the test binary in `build/bin/`.

## Usage

```bash
./bin/bowling_calculator "8,/,5,4,9,0,X,X,5,/,5,3,6,3,9,/,9,/,X"
```

Output:
```
Frame |         1 |         2 |         3 |         4 |         5 |         6 |         7 |         8 |         9 |        10
------------------------------------------------------------------------------------------------------------------------------
      |   | 8 | / |   | 5 | 4 |   | 9 | 0 |   | X |   |   | X |   |   | 5 | / |   | 5 | 3 |   | 6 | 3 |   | 9 | / | 9 | / | X
------------------------------------------------------------------------------------------------------------------------------
Score |        15 |        24 |        33 |        58 |        78 |        93 |       101 |       110 |       129 |       149
```

## Tests

```bash
./build/bin/tests
```

Tests use [Catch2](https://github.com/catchorg/Catch2) test lib (fetched automatically by **CMake**)
