# NovaCompute

NovaCompute is a modular C++17 computational library containing
numerical linear algebra, graph algorithms, spatial indexing,
cryptographic primitives, memory utilities, and optimization
routines.

## Modules

- Core memory and container utilities
- Linear algebra
- Graph algorithms
- Spatial data structures
- Cryptographic utilities
- Numerical optimization

## Build

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

## Design Goals

- RAII-based resource management
- deterministic algorithms
- reusable components
- explicit error handling
- unit and integration testing
- benchmarkable computational kernels
- C++17 compatibility
