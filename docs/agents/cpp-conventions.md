# C++ module conventions

Each module under `lib/mito/<module>/` follows the same layout. Match it when adding code, and check it when reviewing.

- **Dependencies**: a module's `externals.h` includes every header the module uses directly, even when another module's `externals.h` already pulls it in. Standard headers (`<map>` for a `std::map`) and third-party headers (`<pyre/tensor.h>`, `<mpi.h>`) go under `// externals`; other MiTo modules go under `// support`, through their top-level header (`"../mesh.h"`).
- **Classes**: one class per `ClassName.h` (with a `ClassName.icc` for out-of-line definitions), declared in `forward.h` with a snake-case `*_t` alias when callers name the type (`Mesh` / `mesh_t`). `public.h` includes the header. Callers construct classes through `factories.h` or the free functions in `api.h`, not through the constructor. The exception is a helper class that is an implementation detail of a single header and used only there (`EdgeMidnodes` in `mesh/tetra.h`): define it in that header, with no `forward.h` entry and no `public.h` include.
- **Class members**: publish type information under full names (`dim`, `node_type`), and keep the one-letter shorthands for the dimension and order (`D`, `N`) private.
- **Constructors**: the initializer list names only the members that need a value other than their default.
- **Comments**: each declaration and each block of statements gets a one-line lowercase comment saying what it is or does, and a function ends with `// all done` before its final `return`.
- **Formatting**: the repo's `.clang-format`, applied with whichever clang-format the system provides (`clang-format`, or a versioned `clang-format-<version>` when that is all that is installed).
