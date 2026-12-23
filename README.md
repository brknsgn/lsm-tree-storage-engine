# LSM Tree Storage Engine

An embedded key-value storage engine in C++20.
## Build

    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure

## Limitations

Data is kept in memory only and is lost when the process exits.
