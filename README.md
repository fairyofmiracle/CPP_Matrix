# Matrix OOP Library (C++17)

 Object-oriented matrix library in modern C++.

## About

This repository contains a custom `Matrix` class with:
- dynamic memory management for matrix storage,
- overloaded arithmetic operators,
- common linear algebra operations,
- unit tests using GoogleTest.

The project demonstrates OOP design, operator overloading, exception safety basics, and test-driven validation.

## Features

- Constructors and assignment:
  - default, parameterized, copy, move, destructor
  - copy and move assignment
- Matrix operations:
  - `EqMatrix`, `SumMatrix`, `SubMatrix`
  - `MulNumber`, `MulMatrix`
  - `Transpose`, `Determinant`
  - `CalcComplements`, `InverseMatrix`
- Operators:
  - `+`, `-`, `*` (matrix and scalar)
  - `==`, `=`, `+=`, `-=`, `*=`
  - element access `operator()(row, col)`
- Resizing API:
  - `SetRows`, `SetCols` with data preservation for overlapping area

## Tech Stack

- Language: `C++17`
- Build: `Makefile`
- Tests: `GoogleTest`
- Style target: Google-style formatting conventions

## Project Structure

`src/` contains the implementation and tests:
- `matrix_oop.h` - public class interface
- `matrix_oop.cpp` - method implementations
- `tests.cpp` - unit tests
- `Makefile` - build/test targets

## Build and Run

From the `src` directory:

```bash
make
make test
make clean
```

Main targets:
- `all` - build static library `matrix_oop.a`
- `test` - build and run tests
- `clean` - remove build artifacts

## Notes

- The class throws C++ exceptions on invalid operations (for example, incompatible dimensions).
- Floating-point comparisons use epsilon-based checks.

## What I Learned

- How to design a reusable C++ class with clear API boundaries.
- Practical memory management with dynamic 2D arrays, copy/move semantics, and destructors.
- Operator overloading patterns for readable mathematical code.
- Writing unit tests for edge cases and exception scenarios.

## Challenges

- Keeping copy/move assignment safe while avoiding leaks and double-free issues.
- Handling matrix resizing and preserving existing data correctly.
- Implementing determinant/complements/inverse logic with clear error handling.
- Balancing code readability with low-level memory control.

## Future Improvements

- Replace raw pointers with `std::vector<double>` (or smart pointers) for stronger RAII guarantees.
- Add const overload for element access: `double operator()(int i, int j) const`.
- Improve numerical stability checks (near-zero determinant threshold instead of strict `det == 0`).
- Add CI pipeline (build + tests + style checks) for automated validation.
- Add micro-benchmarks and compare performance of different storage layouts.

## Pinned Repo Description

Custom C++17 matrix library with OOP design, operator overloading, and GoogleTest coverage.  
Implements core linear algebra operations with exception handling and clean project structure.

## License

MIT. See `LICENSE`.
