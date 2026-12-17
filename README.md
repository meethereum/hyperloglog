## HyperLogLog in brief

HyperLogLog (HLL) estimates the number of distinct values in a stream using a compact array of registers instead of retaining every value. Each input is hashed; some hash bits select a register, and the remaining bits contribute a leading-zero observation. The largest observation in each register is combined into a cardinality estimate. The memory usage is approximately proportional to the number of registers, while the relative standard error is approximately $1.04 / \sqrt{m}$ for $m$ registers.



## Build and test

Requires CMake 3.16 or newer and a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build --target check
```

The `check` target builds the test executable and runs all registered tests in parallel. To build without running tests, use `cmake --build build`.

Run the full test suite directly with `build/hyperloglog_test`, or run one test case by name, for example:

```sh
build/hyperloglog_test concurrent-insertions
```

CTest test cases can also be selected by name or run in parallel:

```sh
ctest --test-dir build -R hyperloglog_concurrent-insertions --output-on-failure
ctest --test-dir build --output-on-failure --parallel
```

The concurrent-insertions test compares parallel insertion of distinct keys with a sequential reference result.

## Research paper


[Open the paper PDF](https://algo.inria.fr/flajolet/Publications/FlFuGaMe07.pdf)
