# Building and testing

- **Build directory**: `build/`, configured with `MITO_BUILD_TESTING=ON`, `MITO_BUILD_BENCHMARKS=ON` and every `WITH_*` option on.
- **Register a test**: add `mito_test_driver(<path to .cc>)` to `.cmake/mito_tests_mito_lib.cmake` (C++ library) or `.cmake/mito_tests_mito_ext.cmake` (extensions), next to the tests of the same module. Use `mito_test_driver_pytest_check` when a pytest script (same name, `.py`) checks the driver's output. A new registration needs `cmake .` in `build/` before the target exists.
- **Target and test names**: the source path with `/` replaced by `.` and the extension dropped, so `tests/mito.lib/mesh/tetra_conforming.cc` is the target `tests.mito.lib.mesh.tetra_conforming`.
- **Run one test**: `make <target> && ctest -R <target> --output-on-failure`, both run in `build/`.
- **Run the suite**: `make -j8 && ctest`, both run in `build/`. `ctest -j8` works too: give each new test its own output file names in `tests/input/`, so tests running in parallel do not overwrite each other's files.
- **Working directory**: tests run in `tests/input/`, so input files are opened by bare name (`"rectangle.summit"`) and output files are written there.
