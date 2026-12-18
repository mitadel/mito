# Building and testing

- **Build directory**: `build/`, configured with `MITO_BUILD_TESTING=ON`, `MITO_BUILD_BENCHMARKS=ON` and every `WITH_*` option on. `build-local/` and other `build*/` directories may hold caches configured on another machine; check `CMAKE_HOME_DIRECTORY` in their `CMakeCache.txt` before using one.
- **Register a test**: add `mito_test_driver(<path to .cc>)` to `.cmake/mito_tests_mito_lib.cmake` (C++ library) or `.cmake/mito_tests_mito_ext.cmake` (extensions), next to the tests of the same module. Use `mito_test_driver_pytest_check` when a pytest script (same name, `.py`) checks the driver's output. A new registration needs `cmake .` in `build/` before the target exists.
- **Target and test names**: the source path with `/` replaced by `.` and the extension dropped, so `tests/mito.lib/mesh/tetra_conforming.cc` is the target `tests.mito.lib.mesh.tetra_conforming`.
- **Run one test**: `make <target> && ctest -R <target> --output-on-failure`, both run in `build/`.
- **Run the suite**: `make -j8 && ctest`, both run in `build/`. Run `ctest` serially: under `-j`, the writer tests and their pytest checkers in `tests/input/` clash and fail ([#130](https://github.com/mitadel/mito/issues/130)).
- **Working directory**: tests run in `tests/input/`, so input files are opened by bare name (`"rectangle.summit"`) and output files are written there.
